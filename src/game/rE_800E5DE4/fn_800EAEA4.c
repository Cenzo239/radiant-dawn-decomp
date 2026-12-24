#include "game/rE_800E5DE4/evproc.h"
#pragma auto_inline off

typedef struct Seq2 {
    u8 pad[0xB];
    u8 bB;     /* 0x0B */
    u8 bC;     /* 0x0C */
    u8 padD;
    u16 ids[1]; /* 0x0E */
} Seq2;

typedef struct BP2 {
    u8 pad[0x30];
    Seq2* seq; /* 0x30 */
    u8 pad34[0x10];
    u8 b44;    /* 0x44 */
} BP2;

extern int fn_801CFE78(Seq2*, int);
extern void fn_800EB4AC(BP2*, int);
extern int fn_801D0214(Seq2*, int);
extern int fn_801CFDEC(Seq2*, int);
extern int fn_801D012C(Seq2*, int);
extern void* fn_801D009C(Seq2*, int);
extern int fn_8013B9B0(void);
extern void fn_801CE2F4(void*, int, int);

void fn_800EAEA4(EvProc* p) {
    p->unk70 = fn_80176A4C((f32)p->unk7C, (f32)p->unk7D, (f32)p->unk7E, (f32)p->unk7F);
    fn_801CAD54(p->u78.p, p, 0x14, (f32)p->unk70);
    fn_801030B8(p->actor1, p->unk7C, p->unk7D, 0x18, 0, 0);
}

#pragma use_lmw_stmw off

int fn_800EC46C(BP2* p) {
    int i;
    Seq2* q = p->seq;
    int k;
    i = p->b44;
    if (i >= q->bC) return 0;
    k = q->ids[(u8)i];
    p->b44 = i + 1;
    if (k == 0x3C) return 1;
    if (fn_801CFE78(q, k) == 0) {
        Handle* h;
        fn_800EB4AC(p, k);
        h = fn_801D0784(p->seq, fn_801D0214(p->seq, k));
        if (fn_801CFDEC(p->seq, k) == 0 || (int)p->seq->bB == 1) {
            if (h && fn_801D012C(p->seq, k)) {
                UnitObj* o;
                void* r = fn_801D009C(p->seq, k);
                int t;
                o = h->obj;
                t = fn_8013B9B0();
                if (((u8*)o)[0x48B]) {
                    fn_801CE2F4(r, 9, t);
                } else {
                    fn_801CE2F4(r, 10, t);
                }
            }
        }
    }
    return 1;
}

typedef struct EvY {
    EvProc b;
    f32 f84;
} EvY;

extern f32 fn_80313508(Vec*);
extern void fn_800E4AD4(EvCmd*, f32);
int fn_800E9DF0(EvCmd*);

/* The next function belongs to the TU before fn_800EC46C's: its strings and floats are literals
 * (.rodata pool lbl_8036707C, .sdata2 pool from lbl_804CD928). The helper has the whole pool in DOL
 * order, so that this file alone gets the original string offsets. */
#pragma pool_strings on
#pragma readonly_strings on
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

void fn_800EA224(EvY* p) {
    Vec v = {0.0f, 0.0f, 0.0f};
    f32 d;
    f32 a;
    EvCmd* c;
    v.x = (f32)(p->b.unk7E - p->b.unk7C);
    v.y = (f32)(p->b.unk7F - p->b.unk7D);
    d = fn_80313508(&v);
    p->f84 = d;
    p->b.unk82 = 3.0f * p->f84;
    if (p->b.unk82 <= 0) p->b.unk82 = 1;
    p->b.unk80 = 0;
    a = fn_80176A4C((f32)p->b.unk7C, (f32)p->b.unk7D, (f32)p->b.unk7E, (f32)p->b.unk7F);
    c = fn_800E3810("EID_SHOOTER", p);
    if (c) {
        c->ctl->onUpdate = fn_800E9DA4;
        c->ctl->onEvent = (void (*)(EvCmd*))fn_800E9DF0;
        c->ctl->flags |= 0x801;
        fn_800E4AD4(c, 1.5f);
        fn_800E49AC(c, a);
    }
}
