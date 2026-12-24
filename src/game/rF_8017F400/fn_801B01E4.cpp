#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"

#pragma auto_inline off

extern "C" {

extern int fn_8023F880(const char* path);
extern void* fn_80075D78(const char* path);
extern void fn_800068A0(void* res, const char* path);
extern void fn_80083B78(void* p);

/* loads the menu's files once both are in memory */
void fn_801B01E4(void) {
    if (!fn_8023F880(TutDataPath()) || !fn_8023F880(TutPicPath())) return;
    lbl_804CB9BC->data = fn_80075D78(TutDataPath());
    fn_800068A0(lbl_804CB9BC, TutPicPath());
    fn_80083B78(lbl_804CB9B8);
}

}
