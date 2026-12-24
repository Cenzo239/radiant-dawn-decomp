/* fn_801BBE68: unit list page 2 (class table lbl_80389A44), virtual function 0x10: help message of a column. The strings
 * are defined in fn_801BA664.cpp. */
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
extern char lbl_80389E48[]; /* "Mess_Help_list_Name" */
extern char lbl_80389E5C[]; /* "Mess_Help_list_Avo" */
extern char lbl_80389E70[]; /* "Mess_Help_list_Hit" */
extern char lbl_80389E84[]; /* "Mess_Help_list_At" */
extern char lbl_80389E98[]; /* "Mess_Help_list_Equip" */

/* Virtual tables of two page classes of the unit list (pages 3 and 2 of fn_801B78F0): critical, critical avoid,
 * range, move, build, weight; equipped weapon, attack, hit, avoid. The original TU has them here, between the
 * jump tables of fn_801BBC84 and fn_801BC094. Slots: see fn_801BB530.cpp. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
const char *fn_801BBE68(void *self, int col);
extern M2C_UNK fn_801BBC84();
extern M2C_UNK fn_801BBBA4();
extern const char *fn_801BBB1C(void *self, int col);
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

const char *fn_801BBE68(void *self, int col) {
    switch (col) {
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

