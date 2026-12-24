/* Messages, one original file (0x800D0864-0x800D0E6C): looks a message up by its id and expands the codes in it into a
 * text buffer. "@{N}" is replaced by message variable N, "@[c]" by the button name of fn_800D0B90, "@@" by '@'.
 *
 * fn_800D0BFC: the working pointer `s` is a separate local copied from the parameter after the buffer check. The copy is
 * coalesced away, but it sits in the loop's entry block while that block is scheduled and puts the hoisted `li '@'`
 * before the `addi` of lbl_803E8D28. */
#include "game/rK_800CF8BC/types.h"

#pragma use_lmw_stmw on

/* The strings of the functions are one pool in .rodata (lbl_80366438), in the order of their first use. */
#pragma pool_strings on
#pragma readonly_strings on

struct MsgVar {
    int len;
    char str[0x40];
};

/* The variables of the file, .bss 0x803E8528-0x803E8E78 and .sdata 0x804CA480. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_803E8528[0x800];
extern MsgVar lbl_803E8D28[];
extern char lbl_803E8E38[];
extern char* lbl_804CA480;
#else
char lbl_803E8528[0x800];            /* the expanded messages, one behind the other; used round and round */
MsgVar lbl_803E8D28[4];              /* the message variables, set by fn_800D0AE4 and fn_800D0B38 */
char lbl_803E8E38[0x40];             /* the path that fn_800D0DBC returns */
char* lbl_804CA480 = lbl_803E8528;   /* the next free byte of the text buffer */
#endif

extern char lbl_804CA0C0[8];       /* "", for no language */
extern const char* lbl_8037AB10[]; /* prefix of the files of each language: "", "E_", "D_" .. */

extern "C" {
char* fn_80076F54(const char*); /* the message with this id, 0 = there is none */
int fn_80290D04(char*, int, const char*, ...);
int fn_80290DDC(char*, const char*, ...);
int strlen(const char*);
char* strcpy(char*, const char*);
void fn_80291CEC(int, char*, int);
int fn_8023F9F4(const char*); /* 0x40000 = no such file */
s8 fn_80244D88();
const char* fn_800CEB4C();
const char* fn_800CEC24();
const char* fn_800CECFC();
const char* fn_800CEDD4();
const char* fn_800CEEAC();
const char* fn_800CEF84();
const char* fn_800CF05C();
const char* fn_800CF134();
const char* fn_800CF20C();
const char* fn_800CF2D8();
const char* fn_800CF3A4();
const char* fn_800CF470();
const char* fn_800CF53C();
const char* fn_800CF608();
const char* fn_800CF6E0();
const char* fn_800CF7B8();
const char* fn_800D0B90(int c);
char* fn_800D0BFC(const char* src);

static inline const char* MsgGet(const char* s) {
    const char* p = fn_80076F54(s);
    if (p == 0) {
        p = s;
    } else if (*p == 0x40) {
        p = fn_800D0BFC(p + 1);
    }
    return p;
}

const char* fn_800D0864(const char* s) { return MsgGet(s); }

const char* fn_800D08B4(const char* s, int fm) {
    char buf[0x80];
    if (fm == 0) {
        return MsgGet(s);
    }
    fn_80290D04(buf, 0x80, "%s_FM", s);
    if (fn_80076F54(buf) == 0) {
        return MsgGet(s);
    }
    return MsgGet(buf);
}

static inline BOOL IsSjis(const u8* s) {
    u8 c = s[0];
    if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        c = s[1];
        if ((c >= 0x40 && c <= 0x7E) || (c >= 0x80 && c <= 0xFC)) {
            return 1;
        }
    }
    return 0;
}

/* length of a message once it is expanded */
int fn_800D0998(const char* s) {
    MsgVar* tbl = lbl_803E8D28;
    int n = 0;
    while (*s) {
        if (*s == '@') {
            s++;
            switch (*s) {
            case '@':
                s++;
                n++;
                continue;
            case '{': {
                int i = (s8)s[1] - '0';
                s += 3;
                n += tbl[i].len;
                continue;
            }
            case '[': {
                int i = s[1];
                s += 3;
                n += strlen(fn_800D0B90(i));
                continue;
            }
            default:
                n++;
                break;
            }
        }
        if (IsSjis((const u8*)s)) {
            n += 2;
            s += 2;
        } else {
            n++;
            s++;
        }
    }
    return n;
}

char* fn_800D0AE4(int i, int v) {
    MsgVar* e = &lbl_803E8D28[i];
    fn_80291CEC(v, e->str, 10);
    e->len = strlen(e->str);
    return e->str;
}

void fn_800D0B38(int i, const char* s) {
    MsgVar* e = &lbl_803E8D28[i];
    e->len = strlen(s);
    strcpy(e->str, s);
}

const char* fn_800D0B90(int c) {
    const char* r = 0;
    switch (c) {
    case 0x41: r = fn_800CEB4C(); break;
    case 0x42: return fn_800CEC24();
    case 0x58: return fn_800CECFC();
    case 0x59: return fn_800CEDD4();
    case 0x4C: return fn_800CEEAC();
    case 0x52: return fn_800CEF84();
    case 0x5A: return fn_800CF05C();
    case 0x50:
    case 0x53: return fn_800CF134();
    case 0x64: return fn_800CF20C();
    case 0x73: return fn_800CF2D8();
    case 0x7C: return fn_800CF3A4();
    case 0x2D: return fn_800CF470();
    case 0x2B: return fn_800CF53C();
    case 0x43: return fn_800CF608();
    case 0x6C: return fn_800CF6E0();
    case 0x5F: r = fn_800CF7B8(); break;
    }
    return r;
}

char* fn_800D0BFC(const char* src) {
    int len = fn_800D0998(src);
    char* p = lbl_804CA480;
    if ((u32)(0x800 - (p - lbl_803E8528)) <= len) {
        p = lbl_803E8528;
        lbl_804CA480 = p;
    }
    char* start = p;
    const char* s = src;
    while (*s) {
        if (*s == '@') {
            s++;
            switch (*s) {
            case '@':
                *p++ = '@';
                s++;
                continue;
            case '{': {
                int i = (s8)s[1] - '0';
                s += 3;
                MsgVar* e = &lbl_803E8D28[i];
                strcpy(p, e->str);
                p += e->len;
                continue;
            }
            case '[': {
                int i = s[1];
                s += 3;
                strcpy(p, fn_800D0B90(i));
                p += strlen(fn_800D0B90(i));
                continue;
            }
            default:
                *p++ = '@';
                break;
            }
        }
        if (IsSjis((const u8*)s)) {
            u8 a = s[0];
            u8 b = s[1];
            s += 2;
            p[0] = a;
            p[1] = b;
            p += 2;
        } else {
            *p++ = *s++;
        }
    }
    *p++ = 0;
    lbl_804CA480 = p;
    return start;
}

/* path of a message file: the one of the language if there is one */
char* fn_800D0DBC(const char* name) {
    s8 lang = fn_80244D88();
    fn_80290DDC(lbl_803E8E38, "mess/%s%s", lang >= 0 ? lbl_8037AB10[lang] : lbl_804CA0C0, name);
    if (fn_8023F9F4(lbl_803E8E38) == 0x40000) {
        fn_80290DDC(lbl_803E8E38, "mess/%s", name);
    }
    return lbl_803E8E38;
}
}
