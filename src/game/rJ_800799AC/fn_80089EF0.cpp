/* Leaves the game: stops the video, the sound and the disc drive and does what lbl_804CA3C8 asks for (see there). The
 * functions behind it set the variable; fn_8008A15C is called every frame. Names guessed. */
#include "game/rJ_800799AC/types.h"

extern "C" {

extern u32 lbl_804CB700;
extern volatile u32 lbl_804CB5F4; /* display flags (video.cpp) */
void fn_8033111C(int a);
void fn_80330F9C(void);
void fn_80330018(void);
void fn_80303CB4(void);
void fn_80236D3C(void);
void fn_8023662C(void);
void fn_80236334(void);
void fn_800226C0(void);
void fn_803208BC(int a, int b, int c, int d);
u8* fn_8024BC94(void);
void fn_8024F2F4(void);
void fn_8024F364(void);
void fn_8002277C(void);
void fn_8024D810(void);
void fn_802FAFA8(void);
void fn_80023170(void);
void fn_8007A734(void);
u32 fn_800226A0(void);
#if TARGET_PC
FE10_PROTO p32ret fn_8031F69C(void);
FE10_PROTO void fn_80320548(p32arg);
#else
u32 fn_8031F69C(void);
void fn_80320548(u32 x);
#endif
void fn_8031E34C(void);
void fn_80322F58(u32 x);
void fn_8031E5B8(u32 x);
void fn_8031E644(void);
void fn_8031E3F4(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern s16 lbl_804CA3C8;
#else
/* What to do when the game is left. -1: nothing, go on; 0: restart (reset button, or the buttons of the pad held for a
 * second); 1: go back to the menu after an error; 0xFE: go back to the menu; 0xFF: switch off (power button) */
s16 lbl_804CA3C8 = -1;
#endif

void fn_80089EF0(void)
{
    u32 f;
    u32 c;
    u32 d;
    lbl_804CB700 |= 0x100;
    fn_8033111C(1);
    fn_80330F9C();
    fn_80330018();
    fn_80330018();
    fn_80303CB4();
    fn_80330018();
    fn_80330018();
    fn_80330018();
    fn_80236D3C();
    fn_8023662C();
    fn_80236334();
    fn_800226C0();
    fn_803208BC(0, 0, 0, 0);
    f = 0;
    if (lbl_804CB5F4 & 0x90000) {
        if (lbl_804CB5F4 & 0x40) {
            f |= 1;
        }
    } else if (lbl_804CB5F4 & 0x60000) {
        if (lbl_804CB5F4 & 0x40) {
            f |= 1;
        } else if (lbl_804CB5F4 & 0x100) {
            f |= 0x10;
        }
    }
    if (!(lbl_804CB700 & 0x10000000)) {
        f |= 0x10000;
    }
    f |= *(s8*)(fn_8024BC94() + 0x1bc8) << 20;
    fn_8024F2F4();
    fn_8024F364();
    fn_8002277C();
    fn_8024D810();
    fn_802FAFA8();
    fn_80023170();
    fn_8007A734();
    c = fn_800226A0();
    d = fn_8031F69C();
    if (d != c) {
        fn_80320548(fn_800226A0());
    }
    switch (lbl_804CA3C8) {
    case 1:
        fn_8031E34C();
        break;
    case 0:
        fn_80322F58(0xf0000000);
        fn_8031E5B8(f);
        break;
    case 0xfe:
        fn_8031E644();
        break;
    case 0xff:
        fn_8031E3F4();
        break;
    }
    for (;;) {
    }
}

}
