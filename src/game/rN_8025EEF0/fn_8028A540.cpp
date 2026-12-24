/* HOME Menu: the process scripts; the GX state for the quad with the captured frame */
#include "game/rN_8025EEF0/calls.h"
#include "game/rN_8025EEF0/homemenu.h"

extern "C" {

void fn_80308090(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_80312F48(void* m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_80307D98(void* m, int a);
void fn_80312318(void* m);
void fn_80307E48(void* m, int a);
void fn_80021784(int a);
void fn_803031CC(void);
void fn_80302B80(int a, int b);
void fn_80303200(int a, int b, int c, int d, int e);
void fn_80022254(void* p, int a);
void fn_80021CB4(int a, int b, int c, int d);
void fn_80021BF4(int a);
void fn_80021E20(int a, int b, int c, int d, int e);
void fn_80021D18(int a, int b, int c, int d, int e, int f);
void fn_80021E8C(int a, int b, int c, int d, int e);
void fn_80021D9C(int a, int b, int c, int d, int e, int f);
void fn_80021C34(int a);
void fn_80021F7C(int a, int b, int c, int d);
void fn_80021B2C(int a);
void fn_80021A08(int a, int b, int c, int d, int e, int f, int g);
void fn_800218A8(int a, C4 c);
void fn_80021958(int a, C4 c);
void fn_80021C74(int a);
void fn_80306B24(int a);
void fn_80022158(int a, int b, int c);
void fn_80306FD8(int a, int b, int c, int d, int e);
void fn_80021BA4(int a, int b, int c, int d);
void fn_80021860(int a, int b, int c);
void fn_80021808(int a, int b, int c, int d, int e);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_8028A7C8(void);
void fn_8028A88C(void);
void fn_8028B120(void);
void fn_8028B154(void);
void fn_8028B27C(void* p);
void fn_8028B2E0(void* p);
void fn_8028B6F4(void);
void fn_8028B708(void);

/* The scripts. lbl_80392ED8 (fn_8028BBD0 starts it): prepare, let the sound fade for 280 ms, capture a frame, the loop of
   the menu, close. lbl_80392F10 (fn_8028B120 starts it): capture the frame. lbl_80392F30 (fn_8028BBD0 and fn_8028BC24 start
   it): the icon that says the menu is not available. The commands: 0x2003 name, 0x1001 label (0x5491 is one that no goto
   uses), 0x200F call, 0x1028 sleep (ms), 0x100A wait a frame, 0x1008 end another process of the same script, 0x2004
   callback at the end, 0x201A call every frame until fn_80083B78. */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_80392ED8[14] = {
    (void*)0x2003, (void*)"HomeButtonMenuProc", (void*)0x54911001, (void*)0x200F, (void*)fn_8028B154, (void*)0x1181028,
    (void*)0x200F, (void*)fn_8028B120, (void*)0x100A, (void*)0x200F, (void*)fn_8028A88C, (void*)0x200F, (void*)fn_8028A7C8, 0,
};
void* lbl_80392F10[7] = {
    (void*)0x2003, (void*)"HomeButtonMenuShotProc", (void*)0x54911001, (void*)0x100A, (void*)0x200F, (void*)fn_8028B27C, 0,
};
void* lbl_80392F30[10] = {
    (void*)0x2003, (void*)"HomeButtonMenuBanProc", (void*)0x1008, (void*)0x2004, (void*)fn_8028B708,
    (void*)0x200F, (void*)fn_8028B6F4, (void*)0x201A, (void*)fn_8028B2E0, 0,
};
#pragma pop
#endif

void fn_8028A540(void* tex) {
    u8 m2[0x40];
    u8 m1[0x30];
    C4 ca = kWhite;
    C4 cb = kBlack;
    fn_80308090(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    fn_80312F48(m2, 0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    fn_80307D98(m2, 1);
    fn_80312318(m1);
    fn_80307E48(m1, 0x1B);
    fn_80021784(0x1B);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(7, 9, 0, 3, 0);
    fn_80303200(7, 0xD, 1, 3, 0);
    fn_80022254(tex, 0);
    fn_80021CB4(0, 0, 0, 4);
    fn_80021BF4(1);
    fn_80021E20(0, 0xF, 10, 8, 0xF);
    fn_80021D18(0, 0, 0, 0, 1, 0);
    fn_80021E8C(0, 7, 7, 7, 5);
    fn_80021D9C(0, 0, 0, 0, 1, 0);
    fn_80021C34(1);
    fn_80021F7C(0, 1, 4, 0x3C);
    fn_80021B2C(1);
    fn_80021A08(4, 0, 0, 0, 0, 0, 2);
    fn_800218A8(4, cb);
    fn_80021958(4, ca);
    fn_80021C74(0);
    fn_80306B24(0);
    fn_80022158(0, 0, 0);
    fn_80306FD8(0, 0, 1, 2, 3);
    fn_80021BA4(1, 4, 5, 0);
    fn_80021860(1, 3, 0);
    fn_80021808(7, 0, 0, 7, 0);
}

}
