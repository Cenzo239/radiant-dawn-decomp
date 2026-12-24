/* fn_801BC5E0: unit list page 0 (class table lbl_80389B0C), virtual function 0x10: help message of a column. The strings
 * are defined in fn_801BA664.cpp. */
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
extern char lbl_80389FB8[]; /* "Mess_Help_list_Name" */
extern char lbl_80389FCC[]; /* "Mess_Help_list_MHP" */
extern char lbl_80389FE0[]; /* "Mess_Help_list_HP" */
extern char lbl_80389FF4[]; /* "Mess_Help_list_EXP" */
extern char lbl_8038A008[]; /* "Mess_Help_list_LV" */
extern char lbl_8038A01C[]; /* "Mess_Help_list_Class" */

const char *fn_801BC5E0(void *self, int col) {
    switch (col) {
    case 1:
        return lbl_8038A01C;
    case 2:
        return lbl_8038A008;
    case 3:
        return lbl_80389FF4;
    case 4:
        return lbl_80389FE0;
    case 5:
        return lbl_80389FCC;
    default:
        return lbl_80389FB8;
    }
}
