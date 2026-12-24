/* fn_801EA17C: up/down selection in the 7-slot inventory panel (skips slots that cannot be picked, wraps on a
   fresh press). Levers: `int n` and `int cur` both copied from one `s16 c0`, like fn_80223580 (keeps the
   `extsh` of the old index at the final compare); the search helpers work on ints and step the byte offset
   beside the index, with the flag as their own local. */
#include "game/rI_801DD7D4/types.h"
#pragma readonly_strings on /* the sound name is .rodata (lbl_8036EF08) */
extern "C" {
void fn_80253EE4(const char*, f32);
}
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual int v3C(); virtual void v40(); virtual void v44(); virtual int v48(); };
extern "C" Pad* lbl_804CB5B8;
struct Row { int x0; u8 p[0x24]; };
struct D { u8 p[0x1bc]; Row rows[7]; };
struct O { u8 p[0x50]; s16 cur; u8 p2[0xa]; D* d; int mode; };
static inline int flg(int e, u32 m) { return e & m; }
static inline void en(O* o, int i, int off, BOOL& t) {
    t = 0;
    u8* r = (u8*)o->d->rows;
    if (*(int*)(r + off) == 0) {
        if (o->mode == 1 && ((s16)i == 0 || *(int*)((u8*)o->d->rows + ((s16)i - 1) * 0x28) != 0)) t = 1;
    } else {
        t = 1;
    }
}
static inline int prv(O* o, s16 s) {
    int off;
    BOOL t;
    int i = s;
    int res = -1;
    for (off = i * 0x28; i >= 0; i--, off -= 0x28) {
        en(o, i, off, t);
        if (t) { res = i; break; }
    }
    return res;
}
static inline int nxt(O* o, s16 s) {
    int off;
    BOOL t;
    int i = s;
    int res = -1;
    if (i < 0) i = 0;
    for (off = i * 0x28; i < 7; i++, off += 0x28) {
        en(o, i, off, t);
        if (t) { res = i; break; }
    }
    return res;
}
extern "C" void fn_801EA17C(O* o) {
    if (inputBlocked()) return;
    int e = lbl_804CB5B8->v3C();
    int r = lbl_804CB5B8->v48();
    s16 c0 = o->cur;
    int n = c0;
    int cur = c0;
    if (flg(e, 0x800008)) {
        n = prv(o, cur - 1);
        if ((s16)n < 0) {
            if (flg(r, 0x800008)) {
                n = prv(o, 6);
            } else {
                n = cur;
            }
        }
    } else if (flg(e, 0x400004)) {
        n = nxt(o, cur + 1);
        if ((s16)n < 0) {
            if (flg(r, 0x400004)) {
                n = nxt(o, 0);
            } else {
                n = cur;
            }
        }
    }
    if ((s16)cur != (s16)n) {
        o->cur = n;
        fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f);
    }
}
