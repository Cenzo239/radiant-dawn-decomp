/* fn_80230524, fn_80232508, fn_80234640: steps of the forge shop process that only wait for the player to press A or B,
   then let the script go on. (From fn_80226BF0.cpp, which feeds other link units too.) */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/forge_shop.h"
#pragma auto_inline off
extern "C" {
void fn_80083B78(void*);
void fn_80253EE4(const char*, f32);
extern VO0N* lbl_804CB5B8;
}
static inline void waitOk(void* s) {
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
        fn_80253EE4("SFX_SYS_MSG_OK1", 0.0f);
        fn_80083B78(s);
    }
}
extern "C" void fn_80230524(void* s) { waitOk(s); }
extern "C" void fn_80232508(void* s) { waitOk(s); }
extern "C" void fn_80234640(void* s) { waitOk(s); }
