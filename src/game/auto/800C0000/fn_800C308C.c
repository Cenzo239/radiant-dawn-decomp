#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void fn_8007E174(void *, unsigned short);
FE10_PROTO void fn_8007E374(void *, void *, unsigned short);
FE10_PROTO void fn_8007E4E4(float, float, float, float);
FE10_PROTO void fn_8007E720(float);
FE10_PROTO void fn_8007E7DC(unsigned char);
FE10_PROTO void fn_800800D4(unsigned int);
FE10_PROTO void fn_80080430(float, float, float, float, float, float);
FE10_PROTO void fn_80080578(int);
FE10_PROTO int fn_800CB0FC(float, int);
FE10_PROTO void fn_80176EA8(int, int, int, char *);
#else
void fn_8007E174(void *, u16);
void fn_8007E374(void *, void *, u16);
void fn_8007E4E4(f32, f32, f32, f32);
void fn_8007E720(f32);
void fn_8007E7DC(u8);
void fn_800800D4(u32);
void fn_80080430(f32, f32, f32, f32, f32, f32);
void fn_80080578(s32);
s32 fn_800CB0FC(f32, s32);
void fn_80176EA8(s32, s32, s32, char *);
#endif
void fn_8007E154();
void fn_8007E164();
void fn_80080308();
void fn_80080494();
extern u8 lbl_80365D94[0xc];

/* Title slide 3 (Title3 in fn_800C1220.cpp): one text line on a panel */
struct Title3Text {
    u8 pad[0x30];
    s16 x, y, z;
    u8 alpha, mode, panel;
    u8 pad39[3];
    s32 text;
    s32 tex;
};

void fn_800C308C(struct Title3Text *t) {
    s32 half;
    u8 panel;

    panel = t->panel;
    fn_8007E154();
    fn_8007E4E4(t->x, t->y, t->z, 1.0f);
    fn_8007E374((void *) t->tex, (void *) (panel + 1), 0x11);
    fn_8007E7DC(t->alpha);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080430(0.0f, 0.0f, 0.0f, 0.0f, 200.0f, 56.0f);
    if (t->mode == 1) {
        fn_80080494();
    }
    fn_80080578(0);
    fn_80080308();
    fn_8007E154();
    fn_8007E720(-1.0f);
    fn_8007E174(0, 0x13);
    fn_8007E164();
    half = fn_800CB0FC(1.0f, -1) >> 1;
    fn_800800D4(5);
    if (t->text != 0) {
        fn_80176EA8(0x64, 0x16 - half, 2, (char *) t->text);
    } else {
        fn_80176EA8(0x64, 0x16 - half, 2, (char *) lbl_80365D94 + 3);
    }
    fn_80080308();
}
