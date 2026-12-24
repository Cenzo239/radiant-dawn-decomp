#!/usr/bin/env python3
"""Self-test of content_rules.py. All texts here are invented."""
import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import content_rules as rules  # noqa: E402

SENTENCE = ("I told you that the old bridge would never hold, but you just had to "
            "walk over it with all of your sheep!")


def found(name, text, game=None):
    data = text if isinstance(text, bytes) else text.encode("utf-8")
    return {rule for rule, _ in rules.check_content(name, data, game)}


def array(raw):
    return "const unsigned char t[] = {%s};" % ", ".join("0x%02X" % b for b in raw)


class Shape(unittest.TestCase):
    def test_sentences(self):
        half = len(SENTENCE) // 2
        self.assertEqual(found("a.c", 'char* s = "%s";' % SENTENCE), {"text"})
        self.assertEqual(found("a.c", 'char* s = "%s"\n  "%s";' % (SENTENCE[:half], SENTENCE[half:])), {"text"})
        self.assertEqual(found("a.c", 'char* s = "%s";' % "".join("\\x%02x\"\"" % ord(c) for c in SENTENCE)), {"text"})
        self.assertEqual(found("a.c", array(SENTENCE.encode())), {"text"})

    def test_dumps(self):
        rows = "".join("MS_9999_OP_%02d\tYou should not go there with me.\n" % i for i in range(4))
        self.assertEqual(found("a.tsv", rows), {"text"})
        self.assertEqual(found("a.md", "[Speaker:01][Say:1D]You should not go there."), {"text"})

    def test_media(self):
        noise = bytes((i * i * 7 + i // 3) & 255 for i in range(4096))
        self.assertEqual(found("a.c", array(noise)), {"table"})
        self.assertEqual(found("a.txt", "QUJDREVGR0hJSktMTU5PUFFSU1RVVldYWVo3ODk4NzY1/+ab" * 30), {"table"})

    def test_source_is_fine(self):
        self.assertEqual(found("a.c", '// %s\nchar* s = "MS_0101_OP_01"; f("%%s: not found\\n");' % SENTENCE), set())
        self.assertEqual(found("a.c", array(bytes(4096))), set())
        self.assertEqual(found("a.c", "int t[] = {%s};" % ", ".join(str(i * 3) for i in range(500))), set())


class Copy(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        japanese = "\u3053\u306e\u6a4b\u306f\u53e4\u3044\u306e\u3067\u6e21\u3063\u3066\u306f\u3044\u3051\u307e\u305b\u3093"
        self.japanese = japanese
        msg = b"\x08" + b"1D" + SENTENCE.replace(" but", "\nbut").encode() + b"\x11\0" + japanese.encode("cp932") + b"\0"
        with open(os.path.join(self.dir.name, "e_test.m"), "wb") as f:
            f.write(struct.pack(">8I", 0x20 + len(msg), len(msg), 0, 0, 0, 0, 0, 0) + msg)
        self.game = rules.GameText([self.dir.name])

    def tearDown(self):
        self.dir.cleanup()

    def test_copy(self):
        part = " ".join(SENTENCE.split()[3:12])
        self.assertIn("copy", found("a.md", "He said: %s." % part, self.game))
        self.assertIn("copy", found("a.c", array(part.encode()), self.game))
        self.assertIn("copy", found("a.md", self.japanese, self.game))
        sjis = "".join("\\%03o" % b for b in self.japanese.encode("cp932"))
        self.assertIn("copy", found("a.c", 'char* s = "%s";' % sjis, self.game))
        self.assertEqual(found("a.md", "The old bridge of this test is another one.", self.game), set())


if __name__ == "__main__":
    unittest.main()
