"""Content rules of the game-data guard: game text, media and archives inside text files.

check_game_data.py calls check_content() for every file that is about to enter the repository.
The rules look inside source files, docs and tables, where the file type says nothing:

  copy   the file repeats a passage of a real message. Needs the extracted disc on this machine
         (orig/RFEE01/files/Mess/*.m), so it does not run in CI.
  text   the file has the shape of game text: whole sentences in string literals, message dumps,
         rendered dialogue tags. Works without the disc, but can only guess.
  table  large byte tables that look like images, fonts, sound or archives, and long base64 or
         hex blobs.

Strings written as escapes or as number arrays are decoded first.
No game text and nothing derived from it is stored in this file.
"""
import collections
import glob
import math
import os
import re
import struct

SOURCE_EXT = {".c", ".cc", ".cpp", ".h", ".hpp", ".inc", ".inl", ".pch", ".s"}

# ---------------------------------------------------------------- thresholds

SHINGLE_EN = 5              # words per fingerprint of the real messages
MATCH_EN = 8                # this many consecutive words of one message are a copy
SHINGLE_JP = 12             # consecutive Japanese characters
LONG_LITERAL_WORDS = 14     # one string literal that reads like a sentence
FILE_LITERAL_WORDS = 60     # or many shorter ones in one file
LONG_LITERAL_JP = 40
FILE_LITERAL_JP = 300
TABLE_BYTES = 2048          # u8 tables below this are not judged
TABLE_ENTROPY = 1.5         # bits per byte; mostly empty tables are fine, fonts are around 2
WIDE_BYTES = 8192           # the same for u16/u32 tables, which are usually real program data
WIDE_ENTROPY = 6.0
BLOB_CHARS = 1024           # one base64 or hex blob

# ---------------------------------------------------------------- text helpers

WORD = re.compile(r"[a-z0-9]+(?:'[a-z]+)*")
JP_CHAR = "\u3041-\u3096\u30a1-\u30fc\u4e00-\u9fff\u3005"
JP_RUN = re.compile("[%s]+" % JP_CHAR)
JP_GAP = re.compile("(?<=[%s])[\\s*/\u3000-\u3002\uff01\uff1f\u2026\u30fb]+(?=[%s])" % (JP_CHAR, JP_CHAR))
TAG = re.compile(r"\[[^\[\]\n]{0,60}\]|#[A-Za-z]\d*")
ARG_BYTES = {1: 1, 2: 2, 3: 3, 7: 2, 8: 2, 11: 2, 12: 2, 13: 2, 14: 2}   # docs/formats/text.md
# Words that sentences have and identifiers, labels and format strings do not.
COMMON = frozenset("""a about after all am an and any are as at back be because been but by can come could
did do does don't down even ever for from get give go good had has have he her here him his how i i'll i'm
i've if in into is it it's just know let let's like look make me more must my never no not now of oh on one
only or our out over see she should so some such take tell than that that's the their them then there these
they thing think this those time to too up us very want was way we we'll we're well were what when where
which who why will with would yes yet you you'll you're your""".split())


def strip_controls(raw):
    """Message bytes without control codes (0x01..0x12 plus their arguments)."""
    out = bytearray()
    i, n = 0, len(raw)
    while i < n:
        c = raw[i]
        if (0x81 <= c <= 0x9F or 0xE0 <= c <= 0xFC) and i + 1 < n:
            out += raw[i:i + 2]
            i += 2
            continue
        i += 1
        if c >= 0x20:
            out.append(c)
        elif c == 0x0A:
            out.append(0x20)
        elif c in (4, 5):
            end = raw.find(b"|" if c == 4 else b"||", i)
            i = n if end < 0 else end + (1 if c == 4 else 2)
            out.append(0x20)
        else:
            i += ARG_BYTES.get(c, 0)
    return bytes(out)


def words(text):
    return WORD.findall(TAG.sub(" ", text.replace("\u2019", "'")).lower())


def japanese(text):
    return JP_RUN.findall(JP_GAP.sub("", TAG.sub("", text)))


def is_prose(ws):
    """True for a list of words that reads like a sentence."""
    return len(ws) >= 4 and sum(w in COMMON for w in ws) * 10 >= len(ws) * 4


# ---------------------------------------------------------------- C literals and tables

COMMENT_OR_LITERAL = re.compile(
    rb"/\*.*?\*/|//[^\n]*|\"(?:[^\"\\\n]|\\.)*\"|'(?:[^'\\\n]|\\.)*'", re.S)
ESCAPE = re.compile(rb"\\(x[0-9a-fA-F]+|[0-7]{1,3}|.)", re.S)
SIMPLE = {b"n": b"\n", b"t": b"\t", b"r": b"\r", b"a": b"\a", b"b": b"\b", b"f": b"\f",
          b"v": b"\v", b"\n": b""}
NUMBER = rb"[-+]?(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*"
TABLE = re.compile(rb"(?:%s[\s,{}]+){15,}(?:%s)?" % (NUMBER, NUMBER))
NUM = re.compile(rb"([-+]?)(0[xX][0-9a-fA-F]+|\d+)")


def _unescape(m):
    g = m.group(1)
    if g[:1] == b"x" and len(g) > 1:
        return bytes([int(g[1:], 16) & 255])
    if g[:1] in b"01234567":
        return bytes([int(g, 8) & 255])
    return SIMPLE.get(g, g)


def split_source(data):
    """(string literals as bytes, code with comments and literals blanked).

    Adjacent literals are joined, also over line breaks and comments."""
    literals, code = [], []
    last = 0
    glue = False
    for m in COMMENT_OR_LITERAL.finditer(data):
        gap = data[last:m.start()]
        code.append(gap)
        last = m.end()
        tok = m.group()
        if gap.strip():
            glue = False
        if tok[:1] == b"/":
            continue
        if tok[:1] == b"'":
            body = ESCAPE.sub(_unescape, tok[1:-1])
            code.append(b"%d" % body[0] if len(body) == 1 else b" ")
            glue = False
            continue
        code.append(b'""')
        body = ESCAPE.sub(_unescape, tok[1:-1])
        if glue:
            literals[-1] += body
        else:
            literals.append(body)
        glue = True
    code.append(data[last:])
    return literals, b"".join(code)


def tables(code):
    """Every run of 16 or more numbers as bytes; the width comes from the largest value."""
    for m in TABLE.finditer(code):
        vals = [-int(v, 0) if s == b"-" else int(v, 0) if v[:2].lower() == b"0x" else int(v)
                for s, v in NUM.findall(m.group())
                if s != b"-" or v]
        top = max(max(vals), -min(vals) * 2 - 1)
        size = 1 if top < 0x100 else 2 if top < 0x10000 else 4 if top < 1 << 32 else 8
        mask = (1 << 8 * size) - 1
        yield size, b"".join((v & mask).to_bytes(size, "big") for v in vals)


def entropy(raw):
    n = len(raw)
    return -sum(c / n * math.log2(c / n) for c in collections.Counter(raw).values())


# ---------------------------------------------------------------- the real messages

class GameText:
    """Fingerprints of the messages on this machine's extracted disc (kept in memory only)."""

    def __init__(self, folders):
        self.en, self.jp = set(), set()
        self.files = 0
        for folder in folders:
            for path in glob.glob(os.path.join(folder, "*.m")):
                with open(path, "rb") as f:
                    raw = f.read()
                if len(raw) < 0x20:
                    continue
                size = struct.unpack_from(">I", raw, 4)[0]
                self.files += 1
                for msg in set(raw[0x20:0x20 + size].split(b"\0")):
                    text = strip_controls(msg).decode("cp932", "replace")
                    ws = words(text)
                    self.en.update(hash(tuple(ws[i:i + SHINGLE_EN]))
                                   for i in range(len(ws) - SHINGLE_EN + 1))
                    for run in japanese(text):
                        self.jp.update(hash(run[i:i + SHINGLE_JP])
                                       for i in range(len(run) - SHINGLE_JP + 1))

    def find(self, text):
        """Length of the longest copied passage as (words, Japanese characters)."""
        best = run = 0
        ws = words(text)
        for i in range(len(ws) - SHINGLE_EN + 1):
            run = run + 1 if hash(tuple(ws[i:i + SHINGLE_EN])) in self.en else 0
            best = max(best, run)
        best_jp = 0
        for chars in japanese(text):
            run = 0
            for i in range(len(chars) - SHINGLE_JP + 1):
                run = run + 1 if hash(chars[i:i + SHINGLE_JP]) in self.jp else 0
                best_jp = max(best_jp, run)
        return (best + SHINGLE_EN - 1 if best else 0,
                best_jp + SHINGLE_JP - 1 if best_jp else 0)


# ---------------------------------------------------------------- rules

DIALOGUE_TAG = re.compile(r"\[(?:Say|SayNoWait|Speaker):[0-9A-Fa-f]{2}\]")
MESSAGE_ROW = re.compile(
    r"\b(?:MS|MID|MMY|MYELL|MDIE|MESS|MH|FM|MT)_\w+[\"'`]?[ \t]*[\t:=,|][ \t]*[\"'`]?([^\n]*)")
BLOB = re.compile(rb"(?:[A-Za-z0-9+/]{40,}={0,2}[\s\"',\\]*(?:n[\s\"',]+)?){2,}|[A-Za-z0-9+/]{%d,}" % BLOB_CHARS)


def decode(data):
    try:
        return data.decode("utf-8")
    except UnicodeDecodeError:
        return data.decode("cp932", "replace")


def check_content(path, data, game=None):
    """Returns [(rule, reason)] for one text file."""
    found = {}
    is_source = os.path.splitext(path.lower())[1] in SOURCE_EXT
    text = decode(data)
    literals, code = split_source(data) if is_source else ([], data)
    lit_texts = [strip_controls(b).decode("cp932", "replace") for b in literals if len(b) > 7]
    utf8 = [decode(b) for b in literals if len(b) > 7 and max(b) > 0x7F]
    table_texts = []
    for size, raw in tables(code):
        limit, noise = (TABLE_BYTES, TABLE_ENTROPY) if size == 1 else (WIDE_BYTES, WIDE_ENTROPY)
        if len(raw) >= limit and entropy(raw) >= noise:
            found.setdefault("table", "number table of %d bytes that may be an image, font, sound "
                                      "or packed data" % len(raw))
        for part in raw.split(b"\0"):
            if len(part) > 15 and sum(b >= 0x20 or b == 10 for b in part) * 10 > len(part) * 8:
                table_texts.append(strip_controls(part).decode("cp932", "replace"))

    if game and game.files:
        views = [re.sub(r"\\[nrt]|\"\s*\"", " ", text)] + lit_texts + table_texts
        en = jp = 0
        for v in views:
            e, j = game.find(v)
            en, jp = max(en, e), max(jp, j)
        if en >= MATCH_EN:
            found["copy"] = "contains %d consecutive words of a game message" % en
        elif jp >= SHINGLE_JP:
            found["copy"] = "contains %d consecutive Japanese characters of a game message" % jp

    shape = _shape(text, lit_texts, utf8, table_texts)
    if shape:
        found["text"] = shape
    if "table" not in found:
        for m in BLOB.finditer(data):
            if len(m.group()) >= BLOB_CHARS and entropy(m.group()) > 3.5:
                found["table"] = "base64 or hex blob of %d characters" % len(m.group())
                break
    return sorted(found.items())


def _shape(text, lit_texts, utf8, table_texts):
    for t in table_texts:
        if is_prose(words(t)):
            return "number table that spells out text"
    total = total_jp = 0
    for t in lit_texts:
        ws = words(t)
        if is_prose(ws):
            total += len(ws)
            if len(ws) >= LONG_LITERAL_WORDS:
                return "string literal with a %d-word sentence" % len(ws)
    for t in lit_texts + utf8:
        n = sum(len(r) for r in japanese(t) if len(r) >= SHINGLE_JP)   # names and labels are shorter
        total_jp += n
        if n >= LONG_LITERAL_JP:
            return "string literal with %d Japanese characters" % n
    if total >= FILE_LITERAL_WORDS:
        return "string literals with %d words of sentences" % total
    if total_jp >= FILE_LITERAL_JP:
        return "string literals with %d Japanese characters" % total_jp
    if DIALOGUE_TAG.search(text):
        for part in DIALOGUE_TAG.split(text)[1:]:
            line = part.split("\n\n", 1)[0]
            if len(words(line)) >= 4 or sum(map(len, japanese(line))) >= 8:
                return "rendered dialogue ([Say:..] / [Speaker:..] tags)"
    rows = sum(1 for m in MESSAGE_ROW.finditer(text) if is_prose(words(m.group(1))))
    if rows >= 3:
        return "%d message IDs with their text" % rows
    return None
