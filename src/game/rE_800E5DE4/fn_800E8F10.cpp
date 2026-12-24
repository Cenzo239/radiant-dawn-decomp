#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
typedef struct BSeq { u8 b0; u8 b1; s16 kind; } BSeq; /* EvProc.unk30 */
/* Copy of a position for the by-reference argument of fn_802549C4 (not derived from Vec: types.h may be read as C). */
struct V { f32 x, y, z; V(const Vec& o) { x = o.x; y = o.y; z = o.z; } };
/* The prototypes are those of evproc.h, which the C files of this unit include; the ones that take a
 * Vec by value (a pointer to a copy) differ from it in the parameter type only. */
extern "C" {
extern int fn_800E46C4(EvCmd*, int);
extern Vec fn_800D5B4C(Handle*);
extern Vec fn_800D5C44(Handle*);
extern void fn_8013C14C(int, int, void*, f32);
extern void fn_800EE1BC(Vec, void*);
extern void fn_800EDE14(Vec, void*);
extern void fn_800EE61C(Vec, int, void*);
extern void fn_802549C4(const char*, const V&, f32);
extern int fn_801CE5B8(Handle*);
extern void fn_800EFEB8(Handle*, int, void*);
extern void fn_80103234(void*, int, int, void*);
extern void fn_80102C6C(void*, char*, int, int, int);
#if TARGET_PC
extern FE10_PROTO void fn_80102CD8(void*, p32arg, p32arg, p32arg);
#else
extern void fn_80102CD8(void*, int, int, int);
#endif
extern void fn_8008319C(EvCmd*);
extern void fn_800E28E4(EvCmd*);
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036707C) */
void pool_707c() {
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

#define Snd(s, e) fn_802549C4(s, V(e), 0.0f);
static inline void* Act(Handle* h) { return h->obj ? h->obj->actor : 0; }
static inline int Neg(EvProc* p) {
    if (p->h2->unkE < 0) {
        switch (p->u78.b) {
        case 0: case 1: case 2:
            return 1;
        }
    }
    return 0;
}
void fn_800E8F10(EvCmd* c) {
    EvProc* p = c->proc;
    void* a = Act(p->h2);
    if (fn_800E46C4(c, 0)) {
        Vec pos = fn_800D5B4C(p->h2);
        s16 dmg = p->h2->unkE;
        switch (p->u78.b) {
        case 0: case 1: case 2: case 4:
            fn_8013C14C(6, 2, p, 15.0f);
            if (dmg == 0) {
                if (((BSeq*)p->unk30)->kind == 0x70) {
                    fn_800EE1BC(fn_800D5C44(p->h2), p);
                    Snd("SFX_BMP_MISS1", pos)
                } else {
                    fn_800EDE14(fn_800D5C44(p->h2), p);
                    Snd("SFX_BMP_NO_DAMAGE1", pos)
                }
            } else {
                if (fn_801CE5B8(p->h2)) {
                    Snd("SFX_BMP_DAMAGE_FINISH1", pos)
                } else {
                    Snd("SFX_BMP_DAMAGE_DOWN1", pos)
                }
                fn_800EFEB8(p->h2, dmg, p);
                fn_800EE61C(fn_800D5C44(p->h2), dmg, p);
            }
            if (a) fn_80103234(a, 1, 4, p);
            break;
        case 3:
            fn_800EFEB8(p->h2, dmg, p);
            fn_800EE61C(fn_800D5C44(p->h2), dmg, p);
            if (a) fn_80103234(a, 1, 0x20, p);
            break;
        }
        if (Neg(p) && a) {
            fn_80102C6C(a, "\x83""_\x83""\x81""\x81""[\x83""W", 8, 0, 0);
            fn_80102CD8(a, -1, 0x10, 0);
        }
        if (p->cb && !p->doneCb) {
            p->doneCb = 1;
            p->cb(p);
        }
    }
    if (fn_800E46C4(c, 5)) fn_8008319C(c);
    fn_800E28E4(c);
}
}
