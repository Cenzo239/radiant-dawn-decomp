/* fn_80159244: AI scripts, runs the next command of a unit's script 2, which chooses the second move of a unit that acts
 * twice. Returns 1 when the script stops for this time. See fn_80158CA0.cpp. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"

extern "C" {

extern int lbl_804CB8B4;
extern u8 fn_80129600(Unit*, int);
extern AiCmd* fn_80076F54(u32);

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

u8 fn_80159244(Unit* u) {
    lbl_804CB8B4 = 2;
    lbl_804CB8B8 = fn_80076F54(*(u32*)((u8*)u + 0x39C));
    lbl_804CB8B8 += fn_80129600(u, lbl_804CB8B4);
    lbl_804CB8B0 = 0;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

}
