/* fn_801BB87C: unit list page 4 (class table lbl_803899A8), virtual function 0x10: help message of a column. The strings
 * are defined in fn_801BA664.cpp. */
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
extern char lbl_80389D58[]; /* "Mess_Help_list_Name" */
extern char lbl_80389D6C[]; /* "Mess_Help_list_Cond" */
extern char lbl_80389D80[]; /* "Mess_Help_list_Link" */

const char *fn_801BB87C(void *self, int col) {
    switch (col) {
    case 1:
        return lbl_80389D80;
    case 2:
        return lbl_80389D6C;
    default:
        return lbl_80389D58;
    }
}
