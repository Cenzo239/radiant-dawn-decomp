/* fn_8011CDC0: exact. Selection sort of skill slots (MSL __selection_sort with min_element), predicate fn_8011A804 inlined.
 * The left item pointer must be re-read through the slot (no named local) for the original register choice. */
#include "game/rH_80112B48/types.h"
extern "C" {
struct SkillSlot { u8* item; u8 kind; u8 flags; };
static inline int CompareSortSlots(const unsigned char* left, const unsigned char* right, const unsigned char* lhs, const unsigned char* rhs) {
    unsigned int rightDisabled = (rhs[5] >> 1) & 1;
    unsigned int rightKey = rightDisabled ? 0 : right[0x1e];
    unsigned int leftDisabled = (lhs[5] >> 1) & 1;
    unsigned int leftKey = leftDisabled ? 0 : left[0x1e];

    if (leftKey != rightKey) {
        rightKey = rightDisabled ? 0 : right[0x1e];
        leftKey = leftDisabled ? 0 : left[0x1e];
        return (leftKey - rightKey) >> 31;
    }
    return left[0x1c] < right[0x1c];
}

static inline int SlotLess(void* leftEntry, void* rightEntry) {
    const unsigned char* const* leftSlot = (const unsigned char* const*)leftEntry;
    const unsigned char* const* rightSlot = (const unsigned char* const*)rightEntry;
    const unsigned char* right;
    const unsigned char* lhs = (const unsigned char*)leftEntry;
    const unsigned char* rhs = (const unsigned char*)rightEntry;
    unsigned int leftGroup;
    unsigned int rightGroup;
    unsigned int flags;

    right = *rightSlot;
    if (!right) return 1;

    if (!*leftSlot) return 0;
    leftGroup = lhs[4];
    if (leftGroup == 0) {
        flags = lhs[5];
        if (flags & 1) {
            unsigned int rightFlags = rhs[5];
            if (rightFlags & 1) return CompareSortSlots(*leftSlot, right, lhs, rhs);
            return 1;
        }
        if (rhs[4] == 0) return CompareSortSlots(*leftSlot, right, lhs, rhs);
        return 1;
    }
    rightGroup = rhs[4];
    if (rightGroup == 0) return 0;
    if (leftGroup == 1) {
        flags = lhs[5];
        if (flags & 1) {
            unsigned int rightFlags = rhs[5];
            if (rightFlags & 1) return CompareSortSlots(*leftSlot, right, lhs, rhs);
            return 1;
        }
        if (rightGroup == 1) return CompareSortSlots(*leftSlot, right, lhs, rhs);
        return 1;
    }
    if (rightGroup == 1) return 0;
    return CompareSortSlots(*leftSlot, right, lhs, rhs);
}

static inline SkillSlot* MinElement(SkillSlot* first, SkillSlot* last) {
    SkillSlot* r = first;
    if (first != last) {
        SkillSlot* i = first;
        for (++i; i != last; ++i) {
            if (SlotLess(i, r)) {
                r = i;
            }
        }
    }
    return r;
}
static inline void SwapSlot(SkillSlot* a, SkillSlot* b) {
    SkillSlot t; t = *a;
    *a = *b;
    *b = t;
}
void fn_8011CDC0(SkillSlot* first, SkillSlot* last, void* c) {
    if (first != last) {
        SkillSlot* lm1 = last;
        for (--lm1; first != lm1; ++first) {
            SkillSlot* i = MinElement(first, last);
            if (i != first) {
                SwapSlot(i, first);
            }
        }
    }
}
}
