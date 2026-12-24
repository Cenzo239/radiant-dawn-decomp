/* fn_8008A070: exact (round 25). The counter update is the conditional (b == a) ? n + 1 : 0, which CW turns into the original's branchless mask. */
/* Soft reset with the pad: a thread of its own calls this once per retrace (fn_800226A8). */
#include "game/rJ_800799AC/types.h"

#define VSLOT(n) virtual void v##n();
class PadObj4 {
public:
    VSLOT(08) VSLOT(0C) VSLOT(10) VSLOT(14) VSLOT(18)
    virtual int v1C();                 /* 0x1C button combination of the soft reset */
    VSLOT(20)
    virtual int v24();                 /* 0x24 buttons held */
};

extern "C" {

extern s16 lbl_804CA3C8; /* what to do when the game is left (fn_80089EF0.cpp) */
extern PadObj4* lbl_804CB5B8;

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u32 lbl_804CB5E0;
#else
u32 lbl_804CB5E0; /* number of retraces for which the combination has been held */
#endif

void fn_8008A070(void)
{
    int a = lbl_804CB5B8->v1C();
    int b = lbl_804CB5B8->v24();
    lbl_804CB5E0 = (b == a) ? lbl_804CB5E0 + 1 : 0;
    if ((int)lbl_804CB5E0 >= 0x3c) {
        lbl_804CA3C8 = 0;
    }
}

}
