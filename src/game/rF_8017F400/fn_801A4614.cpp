/* fn_801A4614: draws the small map of the battle alone, on a dark screen ("E_JyokyoMap"). */
#include "game/rF_8017F400/u_801A4068.h"

#pragma auto_inline off

extern "C" {

extern int fn_8017F990(int a, int b);
extern double fn_80295940(double x); /* sin */
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E7DC(int a);
extern void fn_8007E4E4(f32 x, f32 y, f32 z, f32 w);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int b);
#else
extern void fn_8007E174(int a, int b);
#endif
extern void fn_800800D4(int x);
extern void fn_80080388(f32 x0, f32 y0, f32 x1, f32 y1);
extern void fn_800804D4(int r, int g, int b, int a);
extern void fn_80080308(void);
extern void fn_801A4744(int a, f32 x, f32 y);

void fn_801A4614(void)
{
    lbl_804CB964->blink = 126.0f * (f32)fn_80295940(3.141592f * (2.0f * fn_8017F990(0, 1000)) / 1000.0f) + 128.0f;
    fn_8007E154();
    fn_8007E7DC(lbl_804CB964->alpha);
    fn_8007E4E4(0.0f, 0.0f, 300.0f, 1.0f);
    fn_8007E164();
    fn_8007E154();
    fn_8007E174(0, 0x12);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080388(0.0f, 0.0f, 608.0f, 480.0f);
    fn_800804D4(0, 0, 0, 0x80);
    fn_80080308();
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 150.0f, 1.0f);
    fn_8007E164();
    fn_801A4744(0xFF, 124.0f, 149.0f);
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
}

}
