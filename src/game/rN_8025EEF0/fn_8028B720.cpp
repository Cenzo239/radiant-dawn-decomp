/* HOME Menu: preload the files of the console's language */
#include "game/rN_8025EEF0/calls.h"
#include "game/rN_8025EEF0/homemenu.h"

extern "C" {

int fn_80325918(void);
extern char lbl_8039310C[], lbl_803930E8[], lbl_803930C4[], lbl_803930A0[], lbl_8039307C[], lbl_80393058[], lbl_80393034[], lbl_80393014[];
extern char lbl_80392FF8[], lbl_80392FD8[], lbl_80392FB8[], lbl_80392F90[];

void fn_8028B720(void) {
    lbl_80432E90.region = (u8)fn_80325918();
    switch (lbl_80432E90.region) {
    case 0: fn_8023F1A0(lbl_8039310C, 0x880); break;
    case 1: fn_8023F1A0(lbl_803930E8, 0x880); break;
    case 2: fn_8023F1A0(lbl_803930C4, 0x880); break;
    case 3: fn_8023F1A0(lbl_803930A0, 0x880); break;
    case 4: fn_8023F1A0(lbl_8039307C, 0x880); break;
    case 5: fn_8023F1A0(lbl_80393058, 0x880); break;
    case 6: fn_8023F1A0(lbl_80393034, 0x880); break;
    default: fn_8023F1A0(lbl_80393014, 0x880); break;
    }
    fn_8023F1A0(lbl_80392FF8, 0x880);
    fn_8023F1A0(lbl_80392FD8, 0x880);
    fn_8023F1A0(lbl_80392FB8, 0x880);
    fn_8023F1A0(lbl_80392F90, 0x880);
}

}
