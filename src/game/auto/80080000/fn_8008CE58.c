/* video.cpp: the adjust menu waits until its picture (lbl_80381300, fn_8008CD0C.cpp) is loaded. */
#if TARGET_PC
#include "game/auto/m2c_prelude.h"
FE10_PROTO unsigned char fn_801D09F0(void);
FE10_PROTO s32 fn_8023F880(void *, ...);
u8* fn_8024BC94();
FE10_PROTO void fn_80083B78(void *);
FE10_PROTO extern void *lbl_80381300[6][2];
void fn_8008CE58(s32 arg0) {
    s32 t = fn_801D09F0();
    if (fn_8023F880(lbl_80381300[(s8) fn_8024BC94()[0x1BC8]][t], lbl_80381300) != 0) {
        fn_80083B78(arg0);
    }
}
#else
#include "game/rJ_800799AC/types.h"

int fn_801D09F0(void);             /* is the screen 16:9? */
u8* fn_8024BC94(void);             /* 0x1BC8: language */
int fn_8023F880(const char* path); /* is the file loaded? */
void fn_80083B78(void* proc);      /* ends the waiting of the process */
extern const char* lbl_80381300[6][2];

void fn_8008CE58(void* proc) {
    int wide = fn_801D09F0();
    if (fn_8023F880(lbl_80381300[(s8)fn_8024BC94()[0x1BC8]][wide]) != 0) {
        fn_80083B78(proc);
    }
}
#endif
