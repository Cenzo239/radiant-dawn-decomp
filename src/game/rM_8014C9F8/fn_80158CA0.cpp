/* fn_80158CA0: AI scripts, takes the place of a unit's script 0 when that has not chosen an action after 256 commands:
 * attack any enemy. fn_80158DB8 and fn_80158EE0 do the same for the scripts 1 and 2; what they share with this one and
 * with fn_80159008..fn_80159244, which run the unit's own scripts, is RunCmd.
 * What makes it match: the search in the table is written like the library's lower_bound (u_80158C8C.h). */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"

extern "C" {

extern int lbl_804CB8B4;
extern u8 fn_80129600(Unit*, int);
extern const AiCmd lbl_8036A128[2];

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern const AiCmd lbl_8036A128[2] = {
    {CP_ALLUNITATK, 100, 0xFFFF},
    {CP_END, 0, 0xFFFF},
};
#endif

/* Runs the command lbl_804CB8B8. Its option 0x20 sets 0x80000 in Unit 0x3B4 while it runs. */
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

u8 fn_80158CA0(Unit* u) {
    lbl_804CB8B4 = 0;
    lbl_804CB8B8 = (AiCmd*)lbl_8036A128;
    lbl_804CB8B8 += fn_80129600(u, 0);
    lbl_804CB8B0 = 0;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

}
