/* fn_800232FC: step of the battle preparation process (lbl_803789A0 in fn_80023360.cpp): once the files that
   fn_800232D0 asked for are loaded, keeps the first one and ends the wait. */
#include "game/rA_800068A0/types.h"
extern "C" {
extern void* fn_801D5DC4(void);
extern int fn_8023F880(void*);
extern int fn_801D5F7C(void);
extern void fn_801D5DFC(void);
extern void* fn_80075FB4(void*, int);
extern void fn_80083B78(void*);
struct P { u8 x0[0x4C]; void* x4c; };
void fn_800232FC(P* p) {
    if (fn_8023F880(fn_801D5DC4()) == 0 || fn_801D5F7C() == 0) return;
    fn_801D5DFC();
    p->x4c = fn_80075FB4(fn_801D5DC4(), 0x80);
    fn_80083B78(p);
}
}
