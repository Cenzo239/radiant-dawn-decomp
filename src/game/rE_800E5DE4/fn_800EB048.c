/* fn_800EB048: event process init, onager shot. Measures the tile distance, sets the frame count and
   spawns the "EID_ONAGER" effect turned towards the target.
   opt_propagation off keeps `z` a real local, so it is coloured after u2/u1 (r29, shared with u1). */
#include "game/rE_800E5DE4/types.h"
#include "game/rE_800E5DE4/evproc.h"
#pragma auto_inline off

typedef struct EvX {
    EvProc b;
    f32 f84;   /* 0x84 */
    s16 h88;   /* 0x88 */
    s16 h8A;   /* 0x8A */
    f32 f8C;   /* 0x8C */
} EvX;

extern u8 lbl_803CAB38[];
extern f32 fn_80313508(Vec*);
extern f32 fn_80176A4C(f32, f32, f32, f32);
extern void fn_800E4AD4(EvCmd*, f32);
extern void fn_800E49AC(EvCmd*, f32);
extern void fn_800EA848(EvCmd*);
extern void fn_800EA894(EvCmd*);

/* The string is a literal of the unit's .rodata pool (lbl_8036707C); the helper gives this file
 * the original string offsets. */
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

#pragma opt_propagation off
void fn_800EB048(EvX* p) {
    void (*u2)(EvCmd*);
    void (*u1)(EvCmd*);
    u32 z;
    EvCmd* c;
    f32 a;
    Vec v;
    z = 0;
    *(u32*)&v.x = z;
    *(u32*)&v.y = z;
    *(u32*)&v.z = z;
    v.x = (f32)(p->b.unk7E - p->b.unk7C);
    v.y = (f32)(p->b.unk7F - p->b.unk7D);
    p->f8C = fn_80313508(&v);
    p->h88 = z;
    p->h8A = 8.0f * p->f8C;
    if (p->h8A <= 0) p->h8A = 1;
    a = fn_80176A4C((f32)p->b.unk7C, (f32)p->b.unk7D, (f32)p->b.unk7E, (f32)p->b.unk7F);
    u1 = fn_800EA848;
    u2 = fn_800EA894;
    c = fn_800E3810("EID_ONAGER", p);
    if (c) {
        fn_800E4904(c, 0, p);
        fn_800E48F0(c, 1, 0);
        c->ctl->onUpdate = u1;
        c->ctl->onEvent = u2;
        c->ctl->flags |= 0x901;
        fn_800E4AD4(c, 1.5f);
        fn_800E49AC(c, a);
    }
    fn_800620A8(lbl_803CAB38, (f32)p->b.unk7E, (f32)p->b.unk7F);
}
#pragma opt_propagation reset
