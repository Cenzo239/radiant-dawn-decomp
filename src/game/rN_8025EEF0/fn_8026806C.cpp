/* Army split screen: screen position of the slot under the cursor.
   A `const SlotMenu*` parameter moves the first lha above the stwu. */
#include "game/rN_8025EEF0/types.h"

#pragma use_lmw_stmw on

extern "C" {

struct SlotMenu {
    u8 pad[0x40];
    u8* m40;  /* 0x40 */
    u8* m44;  /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s16 grp;  /* 0x4C */
    s16 idx;  /* 0x4E */
};

u32 fn_8026806C(const SlotMenu* m) {
    int x;
    int y;
    s16 pos[2];
    switch (m->grp) {
    case 0: x = 0x23; y = 0x4C; break;
    case 1: x = 0xE3; y = 0x4C; break;
    case 2: x = 0x1A3; y = 0x4C; break;
    }
    pos[0] = x + (m->idx % 4) * 0x28;
    pos[1] = y + (m->idx / 4) * 0x30;
    return *(u32*)pos;
}

}
