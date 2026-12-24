/* fn_8014CFEC: stop the banner process, keeping the talk-state word and flags (names guessed). */
#include "game/rM_8014C9F8/u_8014CAEC.h"
#pragma auto_inline off

extern "C" {

#pragma use_lmw_stmw off
static inline u16 gh() { return lbl_804CB878.h; }
void fn_8014CFEC(void) {
    u32 w = lbl_804CB878.w;
    u16 h = gh();
    Proc* p;
    lbl_804CB700 |= 2;
    if (!(lbl_804CB878.w & 0x40)) {
        p = fn_80083B84(lbl_80386C80);
        if (p != NULL) {
            if (lbl_804CB700 & 3) {
                fn_80081A90(p);
            } else {
                fn_80083B78(p);
            }
        }
    }
    lbl_804CB878.w = w;
    lbl_804CB878.h = h;
}

}
