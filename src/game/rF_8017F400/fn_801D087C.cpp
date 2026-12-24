#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801D0868.h"
#pragma auto_inline off
extern "C" {
extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int);
extern u8 lbl_80380F00[];
extern void* fn_8007E4C4(void*);
extern void fn_80312344(void*, void*);
extern void fn_8007E478(void*, f32);
struct Lock {
    void* vt;
    int lvl;
    Lock() { vt = lbl_80380F00; lvl = OSDisableInterrupts(); }
    ~Lock() { vt = lbl_80380F00; OSRestoreInterrupts(lvl); }
};
/* puts the matrix of the 2D layer aside */
void fn_801D087C(void) {
    Lock l;
    Saved2D* p = lbl_804CA900 - 1;
    lbl_804CA900 = p;
    fn_80312344(fn_8007E4C4(&p->z), p->mtx);
}
/* and takes it back */
void fn_801D08E4(void) {
    Lock l;
    Saved2D* p = lbl_804CA900;
    lbl_804CA900 = p + 1;
    fn_8007E478(p->mtx, p->z);
}
}
