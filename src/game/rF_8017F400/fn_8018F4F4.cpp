/* Config menu input handler. */
#include "game/rF_8017F400/u_80186F8C.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036C0A8) */
extern "C" {

typedef struct Cfg { u8 pad[0x36]; s16 x36; u8 pad38[4]; f32 x3c; s16 x40, x42, x44, x46; u8 x48; u8 x49; s16 x4a, x4c, x4e, x50, x52, x54; u8 pad56[0x64-0x56];
  u16 x64; u8 x66, x67, x68; s8 x69; s8 x6a; u8 x6b, x6c, x6d, x6e, x6f, x70; s8 x71, x72, x73, x74, x75; u8 pad76[6]; u8 x7c; u8 x7D[1]; } Cfg;
class Pad { public: virtual void v08(); virtual void v0C(); virtual int v10(); virtual int v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30();
 virtual u32 v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48();
 virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C(); virtual void vA0();
 virtual int vA4(); virtual void vA8(int); };
extern Pad* lbl_804CB5B8;
extern u8* fn_8024BC94(void);
extern void fn_80253EE4(const char*, f32);
extern void fn_80083DC4(void*, int);
extern double fn_80295CF0(double);
extern u8 fn_8018F3AC(int v, const u8* tbl, int n);
extern void fn_8024DDF8(int);
extern void fn_80250AB4(f32, f32);
extern void fn_80250C0C(f32, f32);
extern void fn_80250B60(f32, f32);
extern void fn_80250CB8(f32, f32);
extern void fn_8007A83C(int);
extern void fn_8007A84C(int);
extern u8 fn_80109A10(void);
extern u8 fn_801099A0(void);
extern int fn_801D09F0(void);
static inline ConfigItem* EntAt(int k) { ConfigItem* p; if (k < 0) return 0; p = &lbl_803881E8[k]; if (k >= 0x1D) p = 0; return p; }
static inline int Flg(void) {
    u32 f;
    int t;
    f = *(u32*)(fn_8024BC94() + 0x20); /* bits 0..3: the difficulties on which the game was cleared */
    t = f & 1;
    if (t == 0) t = (f >> 1) & 1;
    if (t == 0) t = (f >> 2) & 1;
    if (t == 0) t = (f >> 3) & 1;
    return t;
}
static inline int Vis(ConfigItem* e) {
    if (e == 0) return 0;
    if (Flg()) return e->showCleared;
    return e->show;
}
#define MOVE2 fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f)
#define MOVED { c->x49 = 4; c->x4e = c->x4a; c->x50 = c->x4c; c->x52 = 0x10; c->x54 = (c->x48 - c->x42) * 0x20 + 0x5c; }
#define L 0x100001
#define R 0x200002
/* flag toggles; f1=left-repeat op, f2=right-repeat op */
#define TG(op1, op2, bit) { int o = c->x64; if (trig & L) c->x64 = o ^ bit; else if (rep & L) c->x64 = op1; \
    if (trig & R) c->x64 ^= bit; else if (rep & R) c->x64 = op2; if (c->x64 != o) MOVE2; break; }
#define TGON(bit) TG(o | bit, c->x64 & ~bit, bit)
#define TGOFF(bit) TG(o & ~bit, c->x64 | bit, bit)
#define CY(f, n) { int o = c->f; \
    if (trig & L) { int t = o - 1; c->f = t < 0 ? n : t; } else if (rep & L) { int t = o - 1; c->f = t < 0 ? 0 : t; } \
    if (trig & R) { int t = c->f + 1; c->f = t > n ? 0 : t; } else if (rep & R) { int t = c->f + 1; c->f = t > n ? n : t; } \
    if (c->f != o) MOVE2; }
#define VOL(f, fn0) { int o = c->f; if (press & L) c->f -= step; if (press & R) c->f += step; if (c->f < 0) c->f = 0; if (c->f > 100) c->f = 100; \
    { v = (s8)*(u8*)&c->f; if (v != o) { if (press & 0x1000) { c->x71 = *(s8*)&c->f; c->x72 = v; c->x73 = v; c->x74 = v; \
      fn_80250AB4(0.01f * v, 0.0f); fn_80250C0C(0.01f * v, 0.0f); fn_80250B60(0.01f * v, 0.0f); fn_80250CB8(0.01f * v, 0.0f); } \
      else { fn0(0.01f * v, 0.0f); } } } break; }
#define STEP(f) { if (press & L) c->f -= step; if (press & R) c->f += step; if (c->f < 0) c->f = 0; if (c->f > 100) c->f = 100; break; }


static inline BOOL IsW(void) { if (lbl_804CB5B8->v14() == 0 || lbl_804CB5B8->v14() == 1) return 1; return 0; }
static inline BOOL IsW2(void) { return lbl_804CB5B8->v14() == 0 || lbl_804CB5B8->v14() == 1; }
static inline BOOL IsW3(void) { int r; if (lbl_804CB5B8->v14() == 0 || lbl_804CB5B8->v14() == 1) r = 1; else r = 0; return r; }
static inline void Set71(Cfg* c, u8 x) { c->x71 = x; }
static inline void Set71b(Cfg* c, const u8& x) { c->x71 = x; }
void fn_8018F4F4(Cfg* c) {
    /*P*/
    u32 press;
    u32 rep;
    u32 trig;
    int old;
    int o70;
    s8 o1a;
    int step;
    int v;
/*E*/
    trig = lbl_804CB5B8->v48();
    rep = lbl_804CB5B8->v3C();
    press = lbl_804CB5B8->v34();
    old = c->x48;
    step = 1;
    if (press & 0x400) step = 4;
    if (c->x44 > 0 || c->x49 != 0) return;
    if (trig & 0x800) {
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_80083DC4(c, 3);
        return;
    }
    if ((trig & 0x800008) || (rep & 0x800008)) {
        if (old == 0 && (trig & 0x800008)) {
            int n = c->x7c;
            c->x48 = n - 1;
            c->x40 = (int)c->x3c;
            c->x42 = n - 9;
            { s16 v = (int)fn_80295CF0(n * 4); c->x46 = v; c->x44 = v; }
        } else {
            int j = old;
            do {
                if (j <= 0) break;
                j--;
            } while (!Vis(EntAt(c->x7D[j])));
            if (j >= 0) c->x48 = j;
            {
                if ((f32)c->x48 - c->x3c <= 1.0f && c->x3c > 0.0f) {
                    c->x46 = 4;
                    c->x44 = 4;
                    c->x40 = (int)c->x3c;
                    c->x42 = c->x40 - 1.0f;
                }
            }
        }
        MOVED;
    }
    if ((trig & 0x400004) || (rep & 0x400004)) {
        v = c->x48;
        if (v == c->x7c - 1 && (trig & 0x400004)) {
            c->x48 = 0;
            c->x40 = (int)c->x3c;
            c->x42 = 0;
            { s16 v = (int)fn_80295CF0(c->x7c * 4); c->x46 = v; c->x44 = v; }
        } else {
            do {
                if (v >= c->x7c - 1) break;
                v++;
            } while (!Vis(EntAt(c->x7D[v])));
            if (v <= c->x7c - 1) c->x48 = v;
            {
                f32 t = c->x3c;
                if ((f32)c->x48 - t >= 7.0f && t < c->x7c - 9) {
                    c->x46 = 4;
                    c->x44 = 4;
                    c->x40 = (int)t;
                    c->x42 = 1.0f + c->x40;
                }
            }
        }
        MOVED;
    }
    if (old != c->x48) fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f);
    if (EntAt(c->x48) == 0) return;
    switch (EntAt(c->x7D[c->x48])->id) {
    case CFG_ANIM:
        if ((trig & 0x400) && c->x66 == 3) {
            fn_80083DC4(c, 1);
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
        } else if (!Flg()) {
            u8 t[3] = {0, 1, 3};
            c->x66 = fn_8018F3AC(c->x66, t, 3);
        } else {
            u8 t[4] = {0, 1, 2, 3};
            c->x66 = fn_8018F3AC(c->x66, t, 4);
        }
        break;
    case CFG_BTLCAM: TGOFF(0x200)
    case CFG_GAMESPEED: CY(x67, 2) break;
    case CFG_MESSSPEED: CY(x68, 3) break;
    case CFG_GRID: STEP(x69)
    case CFG_TERWIN: TGON(1)
    case CFG_UNITWIN: {
        int o = c->x6a;
        if (trig & L) {
            if (o == 0) c->x6a = 6; else if (o == 1) c->x6a = 0; else c->x6a = c->x6a - 1;
        } else if (rep & L) {
            if (o == 0) c->x6a = 6; else if (o != 1) c->x6a = c->x6a - 1;
        }
        if (trig & R) {
            s8 v = c->x6a;
            if (v == 6) c->x6a = 0; else if (v == 0) c->x6a = 1; else c->x6a = c->x6a + 1;
        } else if (rep & R) {
            s8 v = c->x6a;
            if (v == 6) c->x6a = 0; else if (v != 0) c->x6a = c->x6a + 1;
        }
        if (c->x6a < 0) c->x6a = 6;
        if (c->x6a > 6) c->x6a = 0;
        if (c->x6a != o) MOVE2;
        break;
    }
    case CFG_BTLWIN: CY(x6b, 2) break;
    case CFG_CTRLINFO: {
        int o = c->x6c;
        if (trig & L) { int t = o - 1; c->x6c = t < 1 ? 2 : t; } else if (rep & L) { int t = o - 1; c->x6c = t < 1 ? 1 : t; }
        if (trig & R) { int t = c->x6c + 1; c->x6c = t > 2 ? 1 : t; } else if (rep & R) { int t = c->x6c + 1; c->x6c = t > 2 ? 2 : t; }
        if (c->x6c != o) MOVE2;
        break;
    }
    case CFG_HP_GAUGE: TGON(0x800)
    case CFG_UNITMASK: TGON(0x2000)
    case CFG_UNITCIRCLE: TGON(0x4000)
    case CFG_HELP: TGON(2)
    case CFG_REMOTE_DIR: {
        BOOL b; if (lbl_804CB5B8->v14() == 0 || lbl_804CB5B8->v14() == 1) b = 1; else b = 0;
        if (b) CY(x6d, 1)
        break;
    }
    case CFG_CAMUD: TGON(4)
    case CFG_CAMLR: TGON(8)
    case CFG_WIDE: TGOFF(0x400)
    case CFG_ADJUST:
        if (trig & 0x400) { fn_80083DC4(c, 2); fn_80253EE4("SFX_SYS_SELECT1", 0.0f); }
        break;
    case CFG_AUTOCUR: TGON(0x10)
    case CFG_AUTOTURNEND: TGON(0x20)
    case CFG_TALKSFX: TGON(0x100)
    case CFG_SND_OUTPUT: {
        o70 = c->x70;
        {
        if (trig & L) { int t = o70 - 1; c->x70 = t < 0 ? 2 : t; } else if (rep & L) { int t = o70 - 1; c->x70 = t < 0 ? 0 : t; }
        if (trig & R) { int t = c->x70 + 1; c->x70 = t > 2 ? 0 : t; } else if (rep & R) { int t = c->x70 + 1; c->x70 = t > 2 ? 2 : t; }
        if (c->x70 != o70) MOVE2; }
        if (c->x70 != o70) {
            switch (c->x70) { case 0: fn_8024DDF8(3); break; case 1: fn_8024DDF8(0); break; case 2: fn_8024DDF8(2); break; }
        }
        break;
    }
    case CFG_BGM: VOL(x71, fn_80250AB4)
    case CFG_SE: VOL(x72, fn_80250C0C)
    case CFG_ENV: VOL(x73, fn_80250B60)
    case CFG_VOICE: VOL(x74, fn_80250CB8)
    case CFG_RUMBLE: {
        int nz; nz = lbl_804CB5B8->vA4() != 0; if (nz) {
            o1a = (s8)(u8)c->x75;
            if (trig & L) { int t = o1a - 1; c->x75 = t < 0 ? 2 : t; } else if (rep & L) { int t = o1a - 1; c->x75 = t < 0 ? 0 : t; }
            if (trig & R) { int t = c->x75 + 1; c->x75 = t > 2 ? 0 : t; } else if (rep & R) { int t = c->x75 + 1; c->x75 = t > 2 ? 2 : t; }
            if (c->x75 != o1a) MOVE2;
            if (c->x75 != o1a) {
                switch (c->x75) { case 2: fn_8007A84C(6); break; case 0: fn_8007A84C(6); fn_8007A83C(2); break; case 1: fn_8007A83C(6); break; }
                int kk = *(u8*)&c->x75; if (kk != 2) lbl_804CB5B8->vA8(8);
            }
        }
        break; }
    case CFG_DEFAULT:
        if (trig & 0x400) {
            int z = 0;
            c->x66 = z; c->x67 = z; c->x68 = 1; c->x69 = 0x14; c->x6a = 1; c->x6b = z; c->x6c = 2; c->x6d = 1;
            c->x75 = fn_80109A10();
            c->x70 = fn_801099A0();
            c->x6e = z; c->x6f = z;
            if (fn_801D09F0()) c->x64 = 0x3d3f; else c->x64 = 0x393f;
            c->x71 = 100; c->x72 = 100; c->x73 = 100; c->x74 = 100;
            fn_80250AB4(1.0f, 0.0f); fn_80250C0C(1.0f, 0.0f); fn_80250B60(1.0f, 0.0f); fn_80250CB8(1.0f, 0.0f);
            switch (c->x70) { case 0: fn_8024DDF8(3); break; case 1: fn_8024DDF8(0); break; case 2: fn_8024DDF8(2); break; }
            switch (c->x75) { case 2: fn_8007A84C(6); break; case 0: fn_8007A84C(6); fn_8007A83C(2); break; case 1: fn_8007A83C(6); break; }
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
        }
        break;
    case CFG_ACHIEVE: TGON(0x80)
    }
}
}
