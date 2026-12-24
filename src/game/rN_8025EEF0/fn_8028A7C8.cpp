/* HOME Menu closing: leave the game as the player chose, or give the sound and the pointers back; the map's music goes on */
#define RN_FLAGS_PLAIN
#include "game/rN_8025EEF0/calls.h"
#include "game/rN_8025EEF0/homemenu.h"

extern "C" {

int fn_80348D78(void);              /* HBMGetSelectBtnNum */
void fn_8008A068(int a);
void fn_8024E3AC(f32 v);
#if TARGET_PC
FE10_PROTO void fn_80256BF8(ptr32<const void>);
FE10_PROTO void fn_80256D70(ptr32<const void>);
#else
void fn_80256BF8(void* p);
void fn_80256D70(void* p);
#endif
void* fn_8029C7D8(void);
void fn_8029D3E8(void* a, int b, int c);
void fn_8030D66C(int i);

void fn_8028A7C8(void) {
    switch (fn_80348D78()) {
    case 1:
        fn_8008A068(0xFE);
        break;
    case 2:
        fn_8008A068(0);
        break;
    default: {
        int i;
        fn_8024E3AC(250.0f);
        fn_80256BF8(&lbl_80430D00);
        fn_80256D70(&lbl_80430D2C);
        fn_8029D3E8(fn_8029C7D8(), 2, 0);
        for (i = 0; i < 4; i++) {
            fn_8030D66C(i);
        }
        break;
    }
    }
    homeMenuResumeMusic();
    lbl_804CB700 &= ~0x100000;
}

}
