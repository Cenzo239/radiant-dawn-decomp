/* fn_801507EC: ends the current line of the message log and writes a title line with the name of the current
 * record (fn_8006074C of lbl_803CAB38). MsgPutc, MsgEol and MsgPuts are fn_8014EE28, fn_8014EE88 and the ring
 * writer of fn_8014EFBC, inlined.
 * The flag word is tested through a member function, as in win.h. That is why the original loads it twice in a
 * row (once for the two tests outside the loop, once for the test inside it): reads of a plain u32 are merged
 * into one load. */
#include "game/rM_8014C9F8/u_8014EE28.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369FE8) */

/* Scaffolding, not game code: the strings that the functions before this one put in the pool. */
#pragma push
#pragma force_active off
void StringPool_8015055C(const char** p) {
    p[0] = "-F*\x81\x40";
    p[1] = "-F*";
    p[2] = " ";
    p[3] = "FID_";
    p[4] = "%s";
    p[5] = "window/FE8Yell.tpl";
}
#pragma pop

struct Flags {
    u32 w;
    u32 has(u32 m) const { return w & m; }
};

extern "C" {

extern Msg lbl_80413F10;
extern Flags lbl_804CB700; /* 0x800: message log off */
extern u8 lbl_803CAB38[];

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
    /* full-width waves and spaces around the title */
    fn_80290DDC(buf, "-F*\x81\x60\x81\x60\x81\x40%s\x81\x40\x81\x60\x81\x60", fn_8009283C(fn_8006074C(lbl_803CAB38)));
    MsgPutc(&lbl_80413F10, ' ');
    MsgEol(&lbl_80413F10);
    MsgPuts(&lbl_80413F10, buf);
}

}
