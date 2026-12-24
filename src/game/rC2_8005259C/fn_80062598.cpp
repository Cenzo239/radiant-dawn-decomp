#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8037F7B0[48];
#else
extern "C" void fn_8006247C(void);
#pragma push
#pragma pool_strings off /* the name is an object of its own, before the string pool of the functions */
#pragma readonly_strings on
/* Process script that frees the map after the last frame that draws it. Command words as in rK_800CF8BC/evcmd.h:
 * 0x2003 name, 0x200F call, 0x100A wait a frame, 0x110F wait for the callbacks that run after drawing, 0 end. */
void* lbl_8037F7B0[12] = {
    (void*)0x2003, (void*)"E_MapFree",
    (void*)0x200F, (void*)fn_80068E00, /* end the process that draws the map */
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_8006247C, /* free the map */
    (void*)0x100A,
    (void*)0x110F,
    0, 0,
};
#pragma pop
#endif

/* Free the map: with a parent process through the script, else at once */
extern "C" void
#if TARGET_PC
*
#endif
fn_80062598(void* a, void* p) {
    if (fn_8013B9A8()) {
        if (p == 0) {
            fn_8013B974(fn_80068E00());
        } else {
#if TARGET_PC
            return fn_800811E4(lbl_8037F7B0, p);
#else
            fn_800811E4(lbl_8037F7B0, p);
#endif
        }
    }
#if TARGET_PC
    return 0;
#endif
}
