#include "game/auto/m2c_prelude.h"
#include "game/rR_80175E5C/u_801D5DC4.h"
void fn_80006A2C(void**);

/* Releases the sheets with their last user (fn_801D5DFC loads them for the first one). */
void fn_801D607C(void) {
    if (--lbl_804CBE0C == 0) {
        fn_80006A2C(&lbl_804CBDF8);
        fn_80006A2C(&lbl_804CBDFC);
        fn_80006A2C(&lbl_804CBE00);
        fn_80006A2C(&lbl_804CBE04);
        fn_80006A2C(&lbl_804CBE08);
    }
}
