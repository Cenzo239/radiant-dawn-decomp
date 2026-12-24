/* fn_801B7554: unit list page (classes at lbl_80389848.., pages made by fn_801B78F0), virtual function 0x14:
 * draws the column headings at (x, y) with the scissor callback fn_801B5E64. page[0x23] is the row of the
 * 336x24 heading strip in the list texture. */
#include "game/auto/m2c_prelude.h"
void fn_8007E154(void);
void fn_8007E164(void);
#if TARGET_PC
FE10_PROTO void fn_8007E374(void *, void *, unsigned short);
FE10_PROTO void fn_8007E4E4(float, float, float, float);
FE10_PROTO void fn_8007E74C(int, int);
FE10_PROTO void fn_8007E7DC(unsigned char);
FE10_PROTO void fn_800800D4(unsigned int);
#else
void fn_8007E374(void *tex, int a, int b);
void fn_8007E4E4(f32 x, f32 y, f32 z, f32 w);
void fn_8007E74C(void *cb, void *arg);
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
extern u8 fn_801B5E64[0x14];

void fn_801B7554(u8 *page, void *tex, f32 x, f32 y) {
    s32 v;

    fn_8007E154();
    fn_8007E4E4(x, y, 300.0f, 1.0f);
    fn_8007E374(tex, 1, 0x11);
    fn_8007E74C(fn_801B5E64, 0);
    fn_8007E7DC(0xC0);
    fn_8007E164();
    fn_800800D4(1);
    v = page[0x23] * 0x18;
    fn_80080430(0.0f, 0.0f, 0.0f, (f32) v, 336.0f, 24.0f);
    fn_80080578(0);
    fn_80080308();
}
