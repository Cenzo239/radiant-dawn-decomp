#include "game/rE_800E5DE4/evproc.h"
#pragma auto_inline off

/* Battle-sequence process, all the fields these two functions use (evproc.h's BtlProc has only some). */
typedef struct BtlSeq {
    u8 pad[0x30];
    void* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
    void* v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
    u8 b41;       /* 0x41 */
    u8 b42;       /* 0x42 */
    u8 b43;       /* 0x43 */
    u8 pad44[3];
    s8 b47;       /* 0x47 */
    s8 b48;       /* 0x48 */
    s8 b49;       /* 0x49 */
} BtlSeq;

typedef struct SeqCtl {
    u8 pad[0xA4];
    BtlSeq* a;    /* 0xA4 */
    void* b;      /* 0xA8 */
    u8 padAC[8];
    s32 d;        /* 0xB4 */
} SeqCtl;

extern void fn_800E59CC(EvCmd*, Vec*, Vec*);
extern void fn_800F4284(void*, char*);
#if TARGET_PC
extern FE10_PROTO int fn_801D04AC();
extern FE10_PROTO void fn_800D619C(Handle*, int);
#else
extern void* fn_801D04AC(void*);
extern void fn_800D619C(Handle*, void*);
#endif
extern int fn_800D7D74(void);
extern void fn_800D6624(void*);

/* Only the per-function check needs this helper: it puts the strings of the functions before into the
 * pool, in DOL order (lbl_803672A0). */
#pragma pool_strings on
#pragma readonly_strings on
void pool_72a0(void) {
    const char* volatile s;
    s = "SFX_BMP_DAMAGE_DOOR_FINISH1"; /* 0x0 */
    s = "SFX_BMP_DAMAGE_DOOR1"; /* 0x1c */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x31 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x48 */
    s = "SFX_BMP_DAMAGE_UP1"; /* 0x5f */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x72 */
    s = "SFX_BMP_DAMAGE_SPECIAL2"; /* 0x87 */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x9f */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0xb7 */
    s = "\x8d""\\\x82""\xa6"""; /* 0xca */
    s = "SFX_BMP_MISS1"; /* 0xcf */
    s = "\x89""\x9c""\x8b""`\x82""P"; /* 0xdd */
    s = "\x89""\x9c""\x8b""`\x82""Q"; /* 0xe4 */
    s = "\x89""\x9c""\x8b""`\x82""R"; /* 0xeb */
    s = "\x89""\x9c""\x8b""`\x82""S"; /* 0xf2 */
    s = "\x89""\x9c""\x8b""`\x82""T"; /* 0xf9 */
    s = "\x8f""\xe3""\x8d""U\x8c""\x82""\x82""P"; /* 0x100 */
    s = "\x89""\xba""\x8d""U\x8c""\x82""\x82""P"; /* 0x109 */
    s = "\x8d""U\x8c""\x82""\x82""P"; /* 0x112 */
    s = "\x8f""\xe3""\x96""\x82""\x96""@\x82""P"; /* 0x119 */
    s = "\x89""\xba""\x96""\x82""\x96""@\x82""P"; /* 0x122 */
    s = "\x96""\x82""\x96""@\x82""P"; /* 0x12b */
    s = "\x83""K\x81""[\x83""h"; /* 0x132 */
    s = "\x92""e\x82""\xa9""\x82""\xea""\x82""P"; /* 0x139 */
    s = "\x92""e\x82""\xa9""\x82""\xea""\x82""Q"; /* 0x142 */
    s = "\x83""_\x83""\x81""\x81""[\x83""W"; /* 0x14b */
    s = "\x89""\xf1""\x94""\xf0"""; /* 0x154 */
}

void fn_800ECD90(EvCmd* c) {
    SeqCtl* ctl = (SeqCtl*)c->ctl;
    BtlSeq* a = ctl->a;
    void* b = ctl->b;
    s32 d = ctl->d;
    switch (a->b40) {
    case 1: {
        Vec x = fn_800D5B4C(a->h1);
        Vec y = fn_800D5B4C(a->h2);
        fn_800E59CC(c, &x, &y);
        break;
    }
    default:
        fn_800E5BC0(c, a->h1->obj, a->h2->obj);
        break;
    }
    if (d == 3) {
        fn_800F4284(b, "magic");
    }
}

void fn_800ED918(BtlSeq* p) {
    Handle* h;
    int i;
    p->b41 = 0;
    p->b47 = -1;
    p->b48 = -1;
    p->b49 = -1;
    p->b43 = 0;
    p->seq = fn_800D68BC();
    fn_801CE800(p->seq);
    for (i = 0; i < 3; i++) {
        void* a;
        h = fn_801D0784(p->seq, i);
        fn_800D619C(h, fn_801D04AC(p->seq));
        a = HandleActor(h);
        if (a) {
            fn_80103304(a, p);
        }
    }
    if (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x40000000) {
        p->b42 = 1;
    } else {
        p->b42 = 0;
    }
    if (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x100) {
        void* g;
        p->b40 = 1;
        g = fn_8013B9A8();
        if (g) {
            ShooterCfg* c = &lbl_803CA870;
            p->v3C = fn_80135800(g, c->tx, c->ty, 0x1000, 0x10);
        } else {
            p->v3C = NULL;
        }
    } else {
        p->b40 = 0;
    }
    if (fn_800D7D74()) {
        p->b40 = 2;
    }
    fn_800D6624(p->seq);
}
