#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
extern u8 lbl_80389E48[0x14];
extern u8 lbl_80389E5C[0x13];
extern u8 lbl_80389E70[0x13];
extern u8 lbl_80389E84[0x12];
extern u8 lbl_80389E98[0x15];

/* Virtual tables of two page classes of the unit list (pages 3 and 2 of fn_801B78F0): critical, critical avoid,
 * range, move, build, weight; equipped weapon, attack, hit, avoid. The original TU has them here, between the
 * jump tables of fn_801BBC84 and fn_801BC094. Slots: see fn_801BB530.cpp. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
M2C_UNK *fn_801BBE68(s32 arg0, s32 arg1);
extern M2C_UNK fn_801BBC84();
extern M2C_UNK fn_801BBBA4();
extern M2C_UNK *fn_801BBB1C(s32 arg0, s32 arg1);
extern M2C_UNK fn_801BBA8C();
extern M2C_UNK fn_801BBF8C();
extern M2C_UNK fn_801BBECC();
extern M2C_UNK fn_801BBDE4();
extern M2C_UNK fn_801B7644();
void fn_801B7554(u8 *page, void *tex, f32 x, f32 y);
void fn_801B6DD0(u8 *page, void *tex, f32 x, f32 y);
void *lbl_80389A20[9] = {
    0, 0, (void *) fn_801BBC84, (void *) fn_801BBBA4, (void *) fn_801BBB1C, (void *) fn_801B7554,
    (void *) fn_801B6DD0, (void *) fn_801B7644, (void *) fn_801BBA8C,
};
void *lbl_80389A44[9] = {
    0, 0, (void *) fn_801BBF8C, (void *) fn_801BBECC, (void *) fn_801BBE68, (void *) fn_801B7554,
    (void *) fn_801B6DD0, (void *) fn_801B7644, (void *) fn_801BBDE4,
};
#endif

M2C_UNK *fn_801BBE68(s32 arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 1:
        return lbl_80389E98;
    case 2:
        return lbl_80389E84;
    case 3:
        return lbl_80389E70;
    case 4:
        return lbl_80389E5C;
    default:
        return lbl_80389E48;
    }
}

