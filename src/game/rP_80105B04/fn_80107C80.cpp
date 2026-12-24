/* Item list rows, 80107C80 and 80108048..801080CC: three calls of fn_80107AE0 with fixed options, and a row that is only the
   icon of the item (split from fn_80107864.cpp: other TU). */
#include "game/rP_80105B04/slot.h"
extern "C" {
#pragma use_lmw_stmw on
void fn_80107AE0(Slot* s, int a, int x, int y, int icon, char* nums);
static inline BOOL Flag(Slot* s) {
    BOOL r = 1;
    if ((*fn_801116B8(s) & 0x0100000000000000ULL) == 0 && s->f04 == 0) r = 0;
    return r;
}

void fn_80107C80(Slot* s, int a, int x, int y) {
    if (s->item == 0) return;
    if (s->f80 && Flag(s)) {
        ICONS->v4(x - 0x12, y, 0x79);
    } else if (s->f80) {
        ICONS->v4(x - 0x12, y, 0x57);
    } else if (Flag(s)) {
        ICONS->v4(x - 0x12, y, 0x7B);
    }
    fn_80107AE0(s, a, x, y, 1, (char*)1);
}

#pragma use_lmw_stmw on
void fn_80108048(Slot* s, int a, int x, int y) {
    if (s->item) fn_80107AE0(s, a, x, y, 1, 0);
}
void fn_80108064(Slot* s, int a, int x, int y) {
    if (s->item) fn_80107AE0(s, a, x, y, 0, 0);
}
void fn_80108080(Slot* s, int x, int y, int d) {
    if (s->item == 0) return;
    ICONS->v5(x, y, (u8)(s->item ? s->item->icon : 0) + 0x81, d, 0xFF, 0x258);
}
}
