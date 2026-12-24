#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct BSeq { u8 pad[2]; s16 kind; u8 pad4[7]; u8 bB; u8 nC; u8 padD; u16 ids[1]; } BSeq;
typedef struct BtlProc {
    u8 pad[0x30];
    BSeq* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
    void* v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
    u8 pad41[4];
    s8 b45;       /* 0x45 */
    s8 b46;       /* 0x46 */
    u8 pad47;
    s8 b48;       /* 0x48 */
    s8 b49;       /* 0x49 */
} BtlProc;
typedef struct HObj { u8 pad[0x48B]; u8 b48B; } HObj;
/* Copy of a position for the by-reference argument of fn_802549C4 (not derived from Vec: types.h may be read as C). */
struct V { f32 x, y, z; V(const Vec& o) { x = o.x; y = o.y; z = o.z; } };

extern "C" {
extern Vec fn_800D5C44(Handle*);
extern Vec fn_800D5B4C(Handle*);
extern void fn_800EE1BC(Vec, BtlProc*);
extern BOOL fn_801CFE78(BSeq*, u16);
extern int fn_801D0214(BSeq*, u16);
extern Handle* fn_801D0784(BSeq*, int);
extern BOOL fn_801CFDEC(BSeq*, u16);
extern BOOL fn_801D012C(BSeq*, u16);
extern void* fn_801D009C(BSeq*, u16);
#if TARGET_PC
extern FE10_PROTO ptr32<void> fn_8013B9B0(void);
#else
extern void* fn_8013B9B0(void);
#endif
extern void fn_801CE2F4(void*, int, void*);
#if TARGET_PC
extern FE10_PROTO void fn_80102928(void*, int, int, int, p32arg);
extern FE10_PROTO void fn_80102D70(void*, const char*, p32arg, p32arg);
#else
extern void fn_80102928(void*, int, int, int, int);
extern void fn_80102D70(void*, const char*, int, int);
#endif
extern void fn_802549C4(const char*, const V&, f32);

/* Only the per-function check needs this helper: it puts the strings of the functions before into the pool,
 * in DOL order (lbl_803672A0). */
#pragma pool_strings on
#pragma readonly_strings on
void pool_72a0() {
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
}

#define OUCH "\x8d""\\\x82""\xa6"""
static inline void* Act(Handle* h) {
    return h->obj ? h->obj->actor : 0;
}
static inline void Item(BtlProc* p, u16 id) {
    if (fn_801CFE78(p->seq, id)) {
        Handle* h = fn_801D0784(p->seq, fn_801D0214(p->seq, id));
        if ((!fn_801CFDEC(p->seq, id) || (int)p->seq->bB == 1) && h && fn_801D012C(p->seq, id)) {
            void* a = fn_801D009C(p->seq, id);
            HObj* o = (HObj*)h->obj;
            void* b = fn_8013B9B0();
            if (o->b48B) {
                fn_801CE2F4(a, 9, b);
            } else {
                fn_801CE2F4(a, 10, b);
            }
        }
    }
}
static inline void Notify(BtlProc* p) {
    int i;
    for (i = 0; i < p->seq->nC; i++) {
        Item(p, p->seq->ids[i]);
    }
    p->b45++;
    p->b46++;
}
void fn_800EBE80(BtlProc* p) {
    void* a = Act(p->h1);
    void* b = Act(p->h2);
    if (p->b40 != 2) {
        fn_800EE1BC(fn_800D5C44(p->h2), p);
    }
    Notify(p);
    fn_802549C4("SFX_BMP_MISS1", V(fn_800D5B4C(p->h2)), 0.0f);
    if (b) {
        if (p->b48 >= 0) {
            fn_80102928(b, p->b48, 2, 0, 0);
            fn_80102D70(b, OUCH, 8, 0);
        }
        if (p->b49 >= 0) {
            fn_80102928(a, p->b49, 2, 0, 0);
            fn_80102D70(a, OUCH, 8, 0);
        }
    }
}
}
