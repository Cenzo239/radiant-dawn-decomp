/* fn_801BB2E0: unit list page 5 (class table lbl_80389984), virtual function 0x10: help message of a column. The strings
 * are defined in fn_801BA664.cpp. */
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
extern char lbl_80389CE4[]; /* "Mess_Help_list_Name" */
extern char lbl_80389CF8[]; /* "Mess_Help_list_Reliance" */
extern char lbl_80389D10[]; /* "Mess_Help_list_Divine" */
extern char lbl_80389D28[]; /* "Mess_Help_list_Skill" */

const char *fn_801BB2E0(void *self, int col) {
    switch (col) {
    case 1:
        return lbl_80389D28;
    case 2:
        return lbl_80389D10;
    case 3:
        return lbl_80389CF8;
    default:
        return lbl_80389CE4;
    }
}
