/* fn_8011A36C (0x498): sort an 18-slot item list. Proposed name: ItemSlots_Sort.
 * Slots with uses == 2 are taken out first, the rest is sorted, then the ones taken out are added back
 * to their own slot (same item) or to the first empty one.
 * The find loop indexes the list (`Slot* e = &list[i]` inside the loop): with a stepped pointer the
 * walker of the outer loop and `e` swap registers. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off

extern "C" {

struct Slot {
    u8* item;
    u8 uses;
    u8 flags;
    Slot() : item(0), uses(2), flags(0) {
        if (item) {
            flags |= item[0x20] == 0 ? 1 : 0;
        }
    }
    Slot& operator=(const Slot& o) {
        /* volatile only forces the reload the original has. */
        item = *(u8* volatile*)&o.item;
        uses = o.uses;
        flags = o.flags;
        return *this;
    }
};

struct SlotLess {
    char c;
    SlotLess() {}
};

extern void fn_8011BD2C(Slot*, Slot*, const SlotLess&);

static inline u8 SlotCount(Slot* list) {
    Slot* e = list;
    u8 n = 0;
    int i;
    for (i = 0; i < 18; i++) {
        if (e && e->item) {
            n++;
        }
        e++;
    }
    return n;
}

static inline Slot* SlotFind(Slot* list, const Slot& s) {
    u8* item = s.item;
    int i;
    if (item == 0) {
        return 0;
    }
    for (i = 0; i < 18; i++) {
        Slot* e = &list[i];
        if (e && e->item && e->item == item) {
            return e;
        }
    }
    return 0;
}

static inline Slot* SlotEmpty(Slot* list) {
    int i;
    for (i = 0; i < 18; i++) {
        if (list[i].item == 0) {
            return &list[i];
        }
    }
    return 0;
}

static inline void SlotAdd(Slot* list, const Slot& s) {
    Slot* e = SlotFind(list, s);
    if (e == 0) {
        e = SlotEmpty(list);
    }
    *e = s;
}

static inline void SlotSort(Slot* first, Slot* last, SlotLess less) {
    fn_8011BD2C(first, last, less);
}

void fn_8011A36C(Slot* list) {
    Slot kept[18];
    int n = 0;
    if (SlotCount(list) > 1) {
        Slot* p = list;
        int i;
        for (i = 0; i < 18; i++) {
            if (p && p->item && p->uses == 2) {
                kept[n++] = *p;
                p->item = 0;
            }
            p++;
        }
        if (SlotCount(list)) {
            SlotSort(list, list + 18, SlotLess());
        }
        for (i = 0; i < n; i++) {
            SlotAdd(list, kept[i]);
        }
    }
}

}
