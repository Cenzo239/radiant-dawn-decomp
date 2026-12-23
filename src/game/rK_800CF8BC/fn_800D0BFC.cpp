/* fn_800D0BFC: exact. Expands a message into the text ring buffer: "@{N}" is replaced by message variable N,
 * "@[c]" by the string of fn_800D0B90, "@@" by '@'; two-byte SJIS characters are copied whole.
 * Lever: the working pointer `s` is a separate local copied from the parameter after the buffer check. The
 * copy is coalesced away, but it sits in the loop's entry block while that block is scheduled and puts the
 * hoisted `li '@'` before the `addi` of lbl_803E8D28. */
#include "game/rK_800CF8BC/types.h"

struct MsgVar {
    int len;
    char str[0x40];
};
extern MsgVar lbl_803E8D28[];
extern char lbl_803E8528[0x800];
extern char* lbl_804CA480;

extern "C" {
int strlen(const char*);
char* strcpy(char*, const char*);
int fn_800D0998(const char* s);
const char* fn_800D0B90(int c);
char* fn_800D0BFC(const char* src);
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

#pragma use_lmw_stmw on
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
