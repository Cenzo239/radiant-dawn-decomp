/* fn_80023170: the last function of main's file (.text 0x80022698-0x800231C0). It cancels the thread that
   watches the drive (fn_80022CCC), unless that thread itself calls it. */
#include "game/rA_800068A0/types.h"
extern "C" {
extern u8 lbl_803C0210[];
extern u8* fn_8031F69C(void);
extern int fn_8031F6BC(u8*);
extern void fn_8031FF98(u8*);

#if !TARGET_PC
/* .sdata2 0x804CCC90-0x804CCC98: size of the heap that fn_8023F0C8 creates, 18.8 MB. main only sees the
   declaration, so it loads the value; the definition follows the float literals of fn_80022CCC. */
extern const u32 lbl_804CCC90 = 18.8f * 1024 * 1024;
#endif

void fn_80023170(void) {
    u8* cur = fn_8031F69C();
    u8* t = lbl_803C0210;
    if (cur == t) return;
    if (fn_8031F6BC(t) != 0) return;
    fn_8031FF98(t);
}
}
