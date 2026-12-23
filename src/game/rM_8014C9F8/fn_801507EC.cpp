/* fn_801507EC: ends the current line of the message log and writes a title line with the name of the current
 * record (fn_8006074C of lbl_803CAB38). MsgPutc, MsgEol and MsgPuts are fn_8014EE28, fn_8014EE88 and the ring
 * writer of fn_8014EFBC, inlined.
 * The flag word is tested through a member function, as in win.h. That is why the original loads it twice in a
 * row (once for the two tests outside the loop, once for the test inside it): reads of a plain u32 are merged
 * into one load. */
#include "game/rM_8014C9F8/types.h"

struct Msg {
    char names[0x10][0x20]; /* 0x0000 */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;        /* 0x4200 */
    int last;       /* 0x4204 */
    char cur[0x18]; /* 0x4208 */
    u8 pad4220[0xC];
    int cnt;        /* 0x422C */
    int line;       /* 0x4230 */
    int col;        /* 0x4234 */
    u8 fresh;       /* 0x4238 */
    u8 pad4239;
    s16 h423A;      /* 0x423A */
    s16 scroll;     /* 0x423C */
    s8 dir;         /* 0x423E */
    s8 speed;       /* 0x423F */
    s16 alpha;      /* 0x4240 */
    s16 dalpha;     /* 0x4242 */
    void* obj;      /* 0x4244 */
    u8 b4248;       /* 0x4248 */
};

struct Flags {
    u32 w;
    u32 has(u32 m) const { return w & m; }
};

extern "C" {

extern Msg lbl_80413F10;
extern Flags lbl_804CB700; /* 0x800: message log off */
extern u8 lbl_803CAB38[];
extern char lbl_80369FE8[]; /* string pool; +0x27: title line with a %s */

extern int fn_80290DDC(char*, const char*, ...); /* sprintf */
extern void* fn_8006074C(void*);
extern char* fn_8009283C(void*);

}

#define LINE(m, n) ((m)->lines[((n) + 0x100) & 0xFF])

static inline void MsgPutc(Msg* m, u8 c) {
    if (!lbl_804CB700.has(0x800)) {
        m->fresh = 0;
        if (m->col <= 0x3E) {
            LINE(m, m->line)[m->col] = c;
            m->col++;
            LINE(m, m->line)[m->col] = 0;
        }
    }
}

static inline void MsgEol(Msg* m) {
    if (m->fresh == 0) {
        LINE(m, m->line)[m->col] = 0;
        m->col = 0;
        m->line++;
        LINE(m, m->line)[0] = 0;
        m->fresh = 1;
        m->cnt++;
    }
}

static inline void MsgPuts(Msg* m, const char* s) {
    if (!lbl_804CB700.has(0x800)) {
        while (*s != 0) {
            MsgPutc(m, *s++);
        }
    }
}

extern "C" {

void fn_801507EC(void) {
    char buf[0x50];
    fn_80290DDC(buf, lbl_80369FE8 + 0x27, fn_8009283C(fn_8006074C(lbl_803CAB38)));
    MsgPutc(&lbl_80413F10, ' ');
    MsgEol(&lbl_80413F10);
    MsgPuts(&lbl_80413F10, buf);
}

}
