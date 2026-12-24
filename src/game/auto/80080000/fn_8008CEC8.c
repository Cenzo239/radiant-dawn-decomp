/* video.cpp: the adjust menu starts to load its picture (lbl_80381300, fn_8008CD0C.cpp). */
#if TARGET_PC
#include "game/auto/m2c_prelude.h"
FE10_PROTO unsigned char fn_801D09F0(void); FE10_PROTO void fn_8023F1A0(s8 *, int, ...); s8 * fn_8024BC94();
FE10_PROTO extern void *lbl_80381300[6][2];
void fn_8008CEC8(void){ s32 i = fn_801D09F0(); fn_8023F1A0(lbl_80381300[*(s8*)(fn_8024BC94()+0x1BC8)][i], 0, lbl_80381300); }
#else
#include "game/rJ_800799AC/types.h"

int fn_801D09F0(void);                         /* is the screen 16:9? */
u8* fn_8024BC94(void);                         /* 0x1BC8: language */
void fn_8023F1A0(const char* path, int flags); /* starts to read a file */
extern const char* lbl_80381300[6][2];

void fn_8008CEC8(void) {
    int wide = fn_801D09F0();
    fn_8023F1A0(lbl_80381300[(s8)fn_8024BC94()[0x1BC8]][wide], 0);
}
#endif
