/* Message log: load a script into the text ring, fn_8014F288. */
#include "game/rM_8014C9F8/u_8014EE28.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369FE8) */

/* Scaffolding, not game code: the strings that fn_8014EFBC (fn_8014EABC.cpp) puts in the pool before " ". */
#pragma push
#pragma force_active off
void StringPool_8014EFBC(const char** p) {
    p[0] = "-F*\x81\x40";
    p[1] = "-F*";
}
#pragma pop

extern "C" {
extern u32 lbl_804CB700;
extern YellFaces lbl_80369E70; /* .rodata; not declared const, see u_8014EE28.h */
#if TARGET_PC
FE10_PROTO u8* fn_800D0864(p32arg);
#else
u8* fn_800D0864(int);
#endif
int fn_8014FA18(Msg*, u8**);
int fn_80291188(const char*, const char*);

#define LINE(m, n) ((m)->lines[((n) + 0x100) & 0xFF])

static inline void MsgPutc(Msg* m, u8 c) {
    if (!(lbl_804CB700 & 0x800)) {
        m->fresh = 0;
        if (m->col <= 0x3E) {
            LINE(m, m->line)[m->col] = c;
            m->col++;
            LINE(m, m->line)[m->col] = 0;
        }
    }
}

static inline void PutS(Msg* m, s8 c) {
    if (!(lbl_804CB700 & 0x800)) {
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
    if (!(lbl_804CB700 & 0x800)) {
        while (*s != 0) {
            MsgPutc(m, *s++);
        }
    }
}

static inline BOOL IsSjis(u8* s) {
    u8 c = s[0];
    if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        c = s[1];
        if ((c >= 0x40 && c <= 0x7E) || (c >= 0x80 && c <= 0xFC)) {
            return 1;
        }
    }
    return 0;
}

static inline void Pad(Msg* m) {
    int i;
    for (i = 0; i < 3 - m->cnt; i++) {
        MsgPuts(m, " ");
        MsgEol(m);
        m->cnt--;
    }
}

#pragma use_lmw_stmw on
void fn_8014F288(
#if TARGET_PC
Msg* m, const char* key
#else
Msg* m, int key
#endif
) {
    u8* s = fn_800D0864(key);
    int i;
    int col;
    m->cnt = 2;
    m->b4248 = 1;
    for (i = 0; i < 0x10; i++) {
        m->names[i][0] = 0;
    }
    m->line = 0;
    m->col = 0;
    for (i = 0; i < 0x100; i++) {
        LINE(m, i)[0] = 0;
        LINE(m, i)[1] = 0;
    }
    m->last = -1;
    for (;;) {
        switch (fn_8014FA18(m, &s)) {
        case 0:
            goto end;
        case 1:
            continue;
        case 4:
            break;
        }
        if (m->who != m->last) {
            Pad(m);
            MsgPuts(m, "-F*");
            MsgPuts(m, m->names[m->who]);
            {
                char* name = m->names[m->who];
                YellFaces t = lbl_80369E70;
                col = 7;
                if (name) {
                    YellFace* e;
                    for (e = t.e; e->key; e++) {
                        if (fn_80291188(name, e->key) == 0) {
                            col = e->col;
                            break;
                        }
                    }
                }
            }
            MsgEol(m);
            m->cnt = 0;
            m->last = m->who;
        }
        if (m->col == 0) {
            {s8 ch = col + 0x30; PutS(m, ch);}
        }
        if (!IsSjis(s)) {
            MsgPutc(m, *s++);
        } else {
            MsgPutc(m, *s++);
            MsgPutc(m, *s++);
        }
    }
end:
    { const char* s; int c; for (i = 0; i < 3 - m->cnt; i++) { s = " "; if (!(lbl_804CB700 & 0x800)) { while (*s != 0) { c = *(u8*)s; s++; MsgPutc(m, c); } } MsgEol(m); m->cnt--; } }
}
}
