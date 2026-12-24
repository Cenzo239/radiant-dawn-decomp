/* fn_80158EE0: AI scripts, takes the place of a unit's script 2 when that has not chosen a second move after 256 commands:
 * go to a safe tile. See fn_80158CA0.cpp. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"

extern "C" {

extern int lbl_804CB8B4;
extern u8 fn_80129600(Unit*, int);
extern const AiCmd lbl_8036A1C8[2];

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern const AiCmd lbl_8036A1C8[2] = {
    {CP_SAFETYMOVE},
    {CP_END, 0, 0xFFFF},
};
#endif

static inline void RunCmd(Unit* u) {
    const AiCmdInfo* e;
    u32 old;
    e = FindOp(lbl_804CB8B8);
    old = *(volatile u32*)&u->w3B4;
    if (lbl_804CB8B8->fl & 0x20) {
        u->w3B4 |= 0x80000;
    }
    e->fn(u);
    if (old & 0x80000) {
        u->w3B4 |= 0x80000;
    } else {
        u->w3B4 &= ~0x80000;
    }
}

u8 fn_80158EE0(Unit* u) {
    lbl_804CB8B4 = 2;
    lbl_804CB8B8 = (AiCmd*)lbl_8036A1C8;
    lbl_804CB8B8 += fn_80129600(u, 2);
    lbl_804CB8B0 = 0;
    *((u8*)u + 0x3D0) = 0x40;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

}
