/* fn_801BBB1C: unit list page 3 (class table lbl_80389A20), virtual function 0x10: help message of a column. The strings
 * are defined in fn_801BA664.cpp. */
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
extern char lbl_80389DA0[]; /* "Mess_Help_list_Name" */
extern char lbl_80389DB4[]; /* "Mess_Help_list_Weight" */
extern char lbl_80389DCC[]; /* "Mess_Help_list_Build" */
extern char lbl_80389DE4[]; /* "Mess_Help_list_Move" */
extern char lbl_80389DF8[]; /* "Mess_Help_list_Range" */
extern char lbl_80389E10[]; /* "Mess_Help_list_CritAvo" */
extern char lbl_80389E28[]; /* "Mess_Help_list_Crit" */

const char *fn_801BBB1C(void *self, int col) {
    switch (col) {
    case 1:
        return lbl_80389E28;
    case 2:
        return lbl_80389E10;
    case 3:
        return lbl_80389DF8;
    case 4:
        return lbl_80389DE4;
    case 5:
        return lbl_80389DCC;
    case 6:
        return lbl_80389DB4;
    default:
        return lbl_80389DA0;
    }
}
