#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_800453B4(char *, char);
FE10_PROTO void fn_8004AAF0(int);
#else
M2C_UNK fn_800453B4();
M2C_UNK fn_8004AAF0();
#endif
extern u8 lbl_803CA870[0x130];

#if !TARGET_PC
void fn_80025388();
void fn_80025444();
void fn_8002545C();
void fn_80025510();
void fn_8002563C();
void fn_80025660();
void fn_800256C0();
void fn_8002573C();
void fn_800257E4();
void fn_80025830();
void fn_80025894();
void fn_800258D4();
void fn_80025918();
void fn_8002594C();

/* Process script that saves and suspends the game, started by fn_80025990. In a command word bits 0-15 are the command and
   bits 16-31 its argument:
     0x1001 label    0x100A wait (0: one frame)    0x100C goto    0x2005 call every frame, after the script
     0x200F call     0x201A call every frame until it ends the loop or goes to a label    0x1104 wait for the end of the fade */
void* lbl_80378F80[] = {
    (void*)0x0006100A,
    (void*)0x2005, (void*)fn_80025388, /* draws the hint for the buttons */
    (void*)0x1001,
    (void*)0x200F, (void*)fn_80025444,
    (void*)0x100A,
    (void*)0x00011001,                 /* 1: writes the file */
    (void*)0x200F, (void*)fn_8002545C,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80025510, /* goes to a label by the result: 1 again, 2 to 5 below */
    (void*)0x100A,
    (void*)0x00021001,                 /* 2: ECC error */
    (void*)0x200F, (void*)fn_8002563C,
    (void*)0x201A, (void*)fn_800256C0,
    (void*)0x00031001,                 /* 3: the file is corrupt */
    (void*)0x200F, (void*)fn_80025660,
    (void*)0x201A, (void*)fn_800256C0,
    (void*)0x00051001,                 /* 5: another error */
    (void*)0x201A, (void*)fn_800257E4,
    (void*)0x00061001,                 /* 6: closes the message */
    (void*)0x200F, (void*)fn_80025918,
    (void*)0x000A100A,
    (void*)0x0007100C,
    (void*)0x00041001,                 /* 4: saved */
    (void*)0x200F, (void*)fn_8002573C,
    (void*)0x201A, (void*)fn_800257E4,
    (void*)0x200F, (void*)fn_80025830, /* goes to 7 where the battle goes on after the save */
    (void*)0x200F, (void*)fn_80025894,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_800258D4,
    (void*)0x0007100C,
    (void*)0x00071001,                 /* 7: end */
    (void*)0x200F, (void*)fn_8002594C,
    0,
};
#endif

void fn_80025950(s32 arg0) {
    fn_800453B4(lbl_803CA870, 1);
    fn_8004AAF0(arg0);
}
