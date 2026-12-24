/* fn_801AC084: terrain panel (tile picture, defence line or siege-weapon details, terrain name).
   `#pragma opt_lifetimes off` keeps px one variable. In the siege-weapon case cx/cy are reused (unit pointer, twice the
   digit width), as the original keeps those values in the same registers; without the second definitions cx/cy are
   propagated away and coloured after s/ter/nob. */
#include "game/rF_8017F400/u_801ABC34.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D57C) */
extern "C" {
extern void fn_8007E154(void);
extern void fn_8007E164(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int);
extern FE10_PROTO void fn_8007E374(void*, p32arg, int);
#else
extern void fn_8007E174(int, int);
extern void fn_8007E374(void*, int, int);
#endif
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E720(f32);
extern void fn_8007E7DC(int);
extern void fn_8007E7F4(void);
extern void fn_800800D4(int);
extern void fn_80080308(void);
extern void fn_80080430(f32, f32, f32, f32, f32, f32);
extern void fn_80080578(int);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern int fn_800CA3DC(const char*, int, f32); /* width of a text */
extern const char* fn_800D0864(const char*);   /* text of a message */
extern int fn_80290DDC(char*, const char*, ...);
static inline void SetScale(f32 v) { fn_8007E154(); fn_8007E720(v); fn_8007E164(); }
static inline void FontReset(void) { fn_8007E154(); fn_8007E174(0, 0x13); fn_8007E164(); }

extern u8 lbl_803CAB38[]; /* the save */
extern u8 lbl_803EC898[]; /* the map */
extern u8 lbl_803CB770[]; /* the units */
typedef struct TUnit { u8 pad[4]; u8 x4; u8 x5; } TUnit;
typedef struct Terr { u8 pad[0xE]; u16 xE; } Terr;
extern void* fn_8010B240(u8);          /* record of a terrain */
extern Terr* fn_8010B228(const char*); /* record of an item */
extern int fn_80118098(void*, int, int);
extern int fn_8011D260(int);
extern const char* fn_8011D39C(void*); /* name of a terrain */
extern TUnit* fn_80066130(void*, int, int, int);
extern TUnit* fn_80066DA8(void*, int, int, int);
extern void* fn_80066D18(TUnit*);
extern u32 fn_80110DA8(void*);
extern int fn_800A0644(int, int);
static inline int TerAt(int cx, int cy) {
    int r = (u8)fn_80118098(lbl_803EC898, cx, cy);
    if ((&lbl_803EC898[cx + cy * 0x40])[0x200D] == 0) r = -1;
    return r;
}

#pragma opt_lifetimes off
void fn_801AC084(TerWin* d, void* tex, int a, f32 x, f32 y) {
    int cy;
    int cx;
    const char* s;
    void* ter;
    int nob;
    int t;
    char buf[0x100];
    s = 0;
    fn_8007E154();
    fn_8007E4E4(x, y, 105.0f, 1.0f);
    fn_8007E7DC((u8)a);
    fn_8007E164();
    { int tt;     switch (lbl_803CAB38[0x92]) {
    case 1: tt = 2; break;
    case 3: tt = 3; break;
    case 2: tt = 4; break;
    case 4: tt = 5; break;
    case 7: tt = 6; break;
    case 8: tt = 7; break;
    case 6: tt = 8; break;
    case 5: tt = 9; break;
    }
 fn_8007E154();
 fn_8007E374(tex, tt, 0x11); }
    fn_8007E164();
    fn_800800D4(1);
    fn_80080430(0.0f, 0.0f, 0.0f, 0.0f, 48.0f, 40.0f);
    fn_80080578(0);
    fn_80080308();
    SetScale(-1.0f);
    fn_8007E154();
    fn_8007E374(tex, 0, 0x11);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080430(0.0f, 0.0f, 0.0f, 0.0f, 184.0f, 72.0f);
    fn_80080578(0);
    fn_80080308();
    SetScale(-1.0f);
    s8 a0 = *(f32*)(lbl_803CAB38 + 0x934);
    s8 a1 = *(f32*)(lbl_803CAB38 + 0x938);
    cx = a0;
    cy = a1;
    t = TerAt(cx, cy);
    if (t < 0) {
        s = "????";
        fn_801ABC34(tex, 0, 0x30, 0x23);
    } else {
        ter = fn_8010B240(t);
        nob = 1;
        switch (fn_8011D260(t)) {
        case 0x71:
        case 0xB1:
        case 0xB6:
            {
            TUnit* q;
            s = fn_8011D39C(ter);
            q = fn_80066130(lbl_803CB770, cx, cy, 4);
            if (q != 0 && q->x4 != 0) {
                nob = 0;
                FontReset();
                fn_80290DDC(buf, "%s %d", fn_800D0864("MTERR_VIT"), q->x4);
                fn_800CB3A8(0.75f, 0.0f, 0x60 - fn_800CA3DC(buf, -1, 0.75f) / 2, 0x23, 6, 0, 0, buf);
            }
            }
            break;
        case 0x99:
        case 0x9A:
            {
            cx = (int)fn_80066DA8(lbl_803CB770, cx, cy, 7);
            if (cx != 0) {
                s16 w0;
                s16 w1;
               
                s16 px;
                s16 w2;
                int su;
                nob = 0;
                FontReset();
                w0 = fn_800CA3DC(fn_800D0864("MP_POW"), -1, 0.75f);
                w1 = fn_800CA3DC("0", -1, 0.75f);
                {
                int r0 = fn_800CA3DC(fn_800D0864("MTERR_REST"), -1, 0.75f);
                cy = w1 * 2;
                su = w1 + w0;
                su = cy + (int)(unsigned)su;
                w2 = r0;
                px = 0x60 - ((s16)(su + w2 + 0xC) >> 1);
                }
                fn_800CB3A8(0.75f, 0.0f, px, 0x23, 6, 0, 0, fn_800D0864("MP_POW"));
                px = px + w0 + 2;
                fn_80290DDC(buf, "%2d", (u8)fn_80110DA8(fn_80066D18((TUnit*)cx)));
                fn_800CB3A8(0.75f, 0.0f, px, 0x23, 6, 0, 0, buf);
                px = px + cy + 8;
                fn_800CB3A8(0.75f, 0.0f, px, 0x23, 6, 0, 0, fn_800D0864("MTERR_REST"));
                px = px + w2 + 2;
                fn_80290DDC(buf, "%d", ((TUnit*)cx)->x5);
                fn_800CB3A8(0.75f, 0.0f, px, 0x23, 6, 0, 0, buf);
                if (d->weapon[0] == 0) {
                    d->weapon[0] = fn_8010B228("IID_LONGARCH")->xE;
                    d->weapon[1] = fn_8010B228("IID_IRONARCH")->xE;
                    d->weapon[2] = fn_8010B228("IID_KILLERARCH")->xE;
                    d->weapon[3] = fn_8010B228("IID_ONAGER")->xE;
                    d->weaponName[0] = fn_800D0864("MT_\x83\x41\x81\x5B\x83\x60\x82\xEB");
                    d->weaponName[1] = fn_800D0864("MT_\x83\x41\x81\x5B\x83\x60\x82\xA0");
                    d->weaponName[2] = fn_800D0864("MT_\x83\x41\x81\x5B\x83\x60\x82\xAB");
                    d->weaponName[3] = fn_800D0864("MT_\x93\x8A\x90\xCE\x8A\xED");
                }
                {
                int i;
                for (i = 0; i < 4; i++) {
                    { u16 idv = d->weapon[i]; if (idv == ((TUnit*)cx)->x4) {
                        s = d->weaponName[i];
                        break;
                    } }
                }
                }
            } else {
                s = "\x83\x56\x83\x85\x81\x5B\x83\x5E\x81\x5B\x96\xA2\x94\x7A\x92\x75!";
            }
            }
            break;
        default:
            switch (fn_800A0644(cx, cy)) {
            case 9:
                s = fn_8011D39C(fn_8010B240(0x6B));
                break;
            case 0xD:
                s = fn_8011D39C(fn_8010B240(0x6C));
                break;
            case 0xE:
                s = fn_8011D39C(fn_8010B240(0x6E));
                break;
            case 0x2A:
                s = fn_8011D39C(fn_8010B240(0x6D));
                break;
            default:
                s = fn_8011D39C(ter);
                break;
            }
            {
            TUnit* q2 = fn_80066130(lbl_803CB770, cx, cy, 0x10);
            if (q2 != 0) s = fn_8011D39C(fn_8010B240(q2->x4));
            }
            break;
        }
        if (nob != 0) fn_801ABC34(tex, (TerInfo*)ter, 0x30, 0x23);
    }
    if (s != 0) {
        FontReset();
        fn_800CB3A8(0.8f, 0.0f, 0x60 - fn_800CA3DC(s, -1, 0.8f) / 2, 0xE, 1, 0, 0, s);
    }
    SetScale(1.0f);
    fn_8007E7F4();
}
}
