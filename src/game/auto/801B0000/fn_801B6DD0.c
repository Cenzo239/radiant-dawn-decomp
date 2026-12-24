/* fn_801B6DD0: unit list page (classes at lbl_80389848.., pages made by fn_801B78F0), virtual function 0x18:
 * draws the page title at (x, y). page[0x22] is the row of the 224x36 title in the list texture. */
#include "game/auto/m2c_prelude.h"
void fn_8007E154(void);
void fn_8007E164(void);
#if TARGET_PC
FE10_PROTO void fn_8007E374(void *, void *, unsigned short);
FE10_PROTO void fn_8007E4E4(float, float, float, float);
#else
void fn_8007E374(void *tex, int a, int b);
void fn_8007E4E4(f32 x, f32 y, f32 z, f32 w);
#endif
void fn_8007E7B4(void);
#if TARGET_PC
FE10_PROTO void fn_8007E7DC(unsigned char);
FE10_PROTO void fn_800800D4(unsigned int);
#else
void fn_8007E7DC(int a);
void fn_800800D4(int a);
#endif
void fn_80080308(void);
#if TARGET_PC
FE10_PROTO void fn_80080430(float, float, float, float, float, float, ...);
FE10_PROTO void fn_80080578(int);
#else
void fn_80080430(f32 x, f32 y, f32 u, f32 v, f32 w, f32 h);
void fn_80080578(int a);
#endif

void fn_801B6DD0(u8 *page, void *tex, f32 x, f32 y) {
    s32 v;

    fn_8007E154();
    fn_8007E7B4();
    fn_8007E7DC(0xFF);
    fn_8007E164();
    fn_8007E154();
    fn_8007E4E4(x, y, 300.0f, 1.0f);
    fn_8007E374(tex, 2, 0x11);
    fn_8007E164();
    fn_800800D4(1);
    v = page[0x22] * 0x24;
    fn_80080430(0.0f, 0.0f, 0.0f, (f32) v, 224.0f, 36.0f);
    fn_80080578(1);
    fn_80080308();
}
