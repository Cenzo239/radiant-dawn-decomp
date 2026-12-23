/* fn_8011C330: exact. Median-of-three step of the skill slot quicksort (MSL std::sort helper): orders *a, *b, *c so
 * the median ends in *c, the pivot slot. Register levers: the predicate reads item, kind and flags through the slots
 * (no named locals), and the second pair of keys (k2, k3) are their own locals instead of reusing kr and kl. */
#include "game/rH_80112B48/types.h"
extern "C" {
struct SkillSlot { u8* item; u8 kind; u8 flags; };
/* 0x1e: sort key (0 while the slot is hidden, flag bit 1); 0x1c: tie break */
static inline int Cmp(const SkillSlot* l, const SkillSlot* r) {
    u32 hr; u32 kr; u32 hl; u32 kl;
    hr = ((r->flags >> 1) & 1); kr = hr ? 0 : r->item[0x1e];
    hl = ((l->flags >> 1) & 1); kl = hl ? 0 : l->item[0x1e];
    if (kl != kr) {
        u32 k2 = hr ? 0 : r->item[0x1e];
        u32 k3 = hl ? 0 : l->item[0x1e];
        return (k3 - k2) >> 31;
    }
    return l->item[0x1c] < r->item[0x1c];
}
/* fn_8011A804, inlined three times */
static inline int SlotLess(const SkillSlot* l, const SkillSlot* r) {
    if (!r->item) return 1;
    if (!l->item) return 0;
    if (l->kind == 0) {
        if (l->flags & 1) {
            if (r->flags & 1) return Cmp(l, r);
            return 1;
        }
        if (r->kind == 0) return Cmp(l, r);
        return 1;
    }
    if (r->kind == 0) return 0;
    if (l->kind == 1) {
        if (l->flags & 1) {
            if (r->flags & 1) return Cmp(l, r);
            return 1;
        }
        if (r->kind == 1) return Cmp(l, r);
        return 1;
    }
    if (r->kind == 1) return 0;
    return Cmp(l, r);
}
static inline void SwapSlot(SkillSlot* a, SkillSlot* b) {
    SkillSlot t; t = *a;
    *a = *b;
    *b = t;
}
void fn_8011C330(SkillSlot* a, SkillSlot* b, SkillSlot* c, void* cmp) {
    int x = !SlotLess(c, a);
    int y = !SlotLess(b, c);
    if (x && y) {
        return;
    }
    if (!x && !y) {
        SwapSlot(a, b);
        return;
    }
    if (SlotLess(b, a)) {
        SwapSlot(a, b);
    }
    if (x) {
        SwapSlot(b, c);
    } else {
        SwapSlot(a, c);
    }
}
}
