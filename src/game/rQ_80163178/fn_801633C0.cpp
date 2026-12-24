/* fn_801633C0: AI: the better of two healing items for `u`: the one whose effect is closer to the HP that it has lost;
 * with the same effect, the one with fewer uses left. Names are guesses.
 * Shape: ItemHeal returns int and the caller converts it; the items and the locals have to be declared in this order
 * (saved registers follow it), and the second value goes through a temporary of its own. */
#include "game/rQ_80163178/u_80163178.h"
#pragma use_lmw_stmw on

extern "C" {

int fn_8028DB44(int); /* abs */

#if !TARGET_PC /* the port takes the data objects from the dtk split */
__declspec(weak) char lbl_80387348[] = "IID_ELIXIR";
__declspec(weak) char lbl_80387354[] = "IID_CONCOCTION";
__declspec(weak) char lbl_80387364[] = "IID_VULNERARY";
__declspec(weak) char lbl_80387374[] = "IID_HERB";
#endif

Inv* fn_801633C0(Unit* u, Inv* a, Inv* b) {
    s8 vb;
    int miss;
    void* itemA;
    int hp;
    s8 va;
    void* itemB;
    s8 tv;
    Inv* t;
    itemA = a->item;
    va = ItemHeal(u, itemA);
    itemB = b->item;
    tv = ItemHeal(u, itemB);
    vb = tv;
    if (va != tv) {
        if (va > tv) {
            t = a;
            vb = va;
            a = b;
            va = tv;
            b = t;
        }
        hp = u->hp;
        miss = fn_801237EC(u) - hp;
        if (fn_8028DB44(miss - va) <= fn_8028DB44(miss - vb)) {
            return a;
        }
        return b;
    }
    if (a->uses < b->uses) {
        return a;
    }
    if (a->uses > b->uses) {
        return b;
    }
    return a;
}

}
