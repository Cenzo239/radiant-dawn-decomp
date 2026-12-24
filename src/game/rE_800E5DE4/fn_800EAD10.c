#include "game/rE_800E5DE4/evproc.h"
#pragma auto_inline off

/* Onager event process: EvZ and EvX are two views of its fields. */
typedef struct EvX {
    EvProc b;
    f32 f84;   /* 0x84 */
    s16 h88;   /* 0x88 */
    s16 h8A;   /* 0x8A */
    f32 f8C;   /* 0x8C */
} EvX;

typedef struct EvZ {
    u8 pad[0x6C];
    s8 x6C, y6C;
    u8 pad6E[0xA];
    u8* o;     /* 0x78 */
    s8 x0, y0, x1, y1; /* 0x7C */
    f32 z0;    /* 0x80 */
    f32 z1;    /* 0x84 */
} EvZ;

extern f32 fn_801142F0(void*, f32, f32);

#pragma pool_strings on
#pragma readonly_strings on

/* The whole pool in DOL order, so that this file alone gets the original string offsets. */
void pool_707c(void) {
    const char* volatile s;
    s = "\x8f""\xf1"""; /* 0x0 */
    s = "SFX_BMP_MISS1"; /* 0x3 */
    s = "\x83""_\x83""\x81""\x81""[\x83""W"; /* 0x11 */
    s = "EID_HEALINGHAND"; /* 0x1a */
    s = "r_hand"; /* 0x2a */
    s = "EID_HEALINGHAND_HEAL"; /* 0x31 */
    s = "\x89""\x9c""\x8b""`\x82""T"; /* 0x46 */
    s = "EID_CHANT"; /* 0x4d */
    s = "EID_BLISS"; /* 0x57 */
    s = "EID_SORROW"; /* 0x61 */
    s = "EID_BRAVE"; /* 0x6c */
    s = "EID_HEAL"; /* 0x76 */
    s = "EID_BOON"; /* 0x7f */
    s = "EID_BLESSING"; /* 0x88 */
    s = "EID_CHANT_H"; /* 0x95 */
    s = "EID_BLISS_H"; /* 0xa1 */
    s = "EID_SORROW_H"; /* 0xad */
    s = "EID_BRAVE_H"; /* 0xba */
    s = "EID_HEAL_H"; /* 0xc6 */
    s = "EID_BLESSING_HEAL"; /* 0xd1 */
    s = "EID_BOON_CURE"; /* 0xe3 */
    s = "EID_EVILEYE_STONE"; /* 0xf1 */
    s = "EID_EVILEYE"; /* 0x103 */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0x10f */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x122 */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x139 */
    s = "EID_CURE"; /* 0x14e */
    s = "EID_POISON_H"; /* 0x157 */
    s = "EID_ATTK1"; /* 0x164 */
    s = "EID_LAVA01"; /* 0x16e */
    s = "EID_LAVA02"; /* 0x179 */
    s = "EID_STATE_RECOVER"; /* 0x184 */
    s = "EID_SHOOTER"; /* 0x196 */
    s = "\x8d""\\\x82""\xa6"""; /* 0x1a2 */
    s = "\x89""\xf1""\x94""\xf0"""; /* 0x1a7 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x1ac */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x1c3 */
    s = "SFX_BMP_ROCK_BREAK2"; /* 0x1db */
    s = "EID_ONAGER"; /* 0x1ef */
    s = "EID_ONAGERSTONES"; /* 0x1fa */
    s = ""; /* 0x20b */
}

void fn_800EAD10(EvZ* p) {
    int i;
    ShooterCfg* c = &lbl_803CA870;
    u8* o;
    p->x6C = c->x;
    p->y6C = c->y;
    p->o = o = fn_80135A54(fn_8013B9A8(), p->x6C, p->y6C, 0x8000, 0);
    if (o == 0) {
        fn_80083DC4(p, 0x63);
        return;
    }
    p->x0 = o[1];
    p->y0 = o[2];
    p->x1 = c->tx;
    p->y1 = c->ty;
    p->z0 = fn_801142F0(lbl_803EC898, (f32)p->x0, (f32)p->y0);
    p->z1 = fn_801142F0(lbl_803EC898, (f32)p->x1, (f32)p->y1);
    fn_800E24F8("EID_ONAGER");
    fn_800E24F8("EID_ONAGERSTONES");
    fn_800E24F8("EID_ATTK1");
    for (i = 0; i < lbl_803E7320.count; i++) {
        void* x = fn_800CFB0C(fn_800CFD18(&lbl_803E7320, i));
        if (x) {
            fn_800F6604(x, "\x83""_\x83""\x81""\x81""[\x83""W"); /* "damage" */
        }
    }
}

void fn_800EB274(EvX* p) {
    if (p->h88 >= p->h8A - 4) {
        int i;
        EvCmd* c = fn_800E3A10("EID_ONAGERSTONES", &p->b);
        if (c) {
            fn_800E48AC(c, 0.5f + (f32)p->b.unk7E, 0.5f + (f32)p->b.unk7F, p->f84);
        }
        for (i = 0; i < lbl_803E7320.count; i++) {
            void* x = fn_800CFB0C(fn_800CFD18(&lbl_803E7320, i));
            if (x) {
                fn_80102C6C(x, "\x83""_\x83""\x81""\x81""[\x83""W", 8, 0, 0); /* "damage" */
                fn_80102CD8(x, -1, 0x10, 0);
                fn_80103234(x, 1, 2, 0);
                c = fn_800E3810("EID_ATTK1", p);
                if (c) {
                    fn_800E5878(c, x);
                }
            }
        }
        fn_80083B78(p);
    }
}
