/* fn_80169558: AI: use a staff: the healing staves first, then the others, in each group the one of the highest rank that
 * finds a target (names guessed). Sibling of fn_80169718.
 * Shape: the item loop is an inline L(u, a, b, heal, mh, mo, i) with heal, mh, mo and i as the caller's own locals passed
 * by reference (coloured first, in declaration order), then the inline's parameters (b, a, u), the hoisted lis, and the
 * inline's locals in reverse declaration order (p, it); the 0x81 branch is `if (.. < mh) continue;` without a goto. */
#include "game/rQ_80163178/common.h"
#include "game/rQ_80163178/u_80169510.h"

struct Bf110 { u8 pad[0x110]; u16 a : 9; u16 s : 3; };

static inline void L(Unit* u, Filter* a, Filter* b, BOOL& heal, s16& mh, s16& mo, int& i) {
    u8* it;
    Inv* p = u->inv;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (fn_8012BB48(u, p->item)) {
            it = p->item;
            if ((u8)(it ? it[0x14] : 0x13) == 0x81) {
                if ((it ? *(s16*)(it + 0x18) : 0) < mh) continue;
            } else {
                if (heal) continue;
                if ((it ? *(s16*)(it + 0x18) : 0) < mo) continue;
            }
            StaffAct* e = FindAct(u, it);
            if (e && e->func(u, i, a, b)) {
                it = p->item;
                if ((u8)(it ? it[0x14] : 0x13) == 0x81) {
                    mh = it ? *(s16*)(it + 0x18) : 0;
                    heal = 1;
                } else {
                    mo = it ? *(s16*)(it + 0x18) : 0;
                }
            }
        }
    }
}

extern "C" u8 fn_80169558(Unit* u, Filter* a, Filter* b) {
    if (((Bf110*)u)->s == 0) {
        BOOL heal = 0;
        s16 mh = 0;
        s16 mo = 0;
        int i;
        L(u, a, b, heal, mh, mo, i);
    }
    return lbl_804183F0.done;
}
