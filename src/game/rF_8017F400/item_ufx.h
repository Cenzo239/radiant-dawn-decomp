/* The use effect of an item: the record registered with fn_80076D48 under the item's id plus "_UFX", where
 * fn_801116B8.cpp finds it again. Names are guesses. The records are in fn_801C7898.cpp (promotion and stat items),
 * auto/801C0000/fn_801C7A04.c (keys), fn_801C864C.cpp (other items) and fn_801C9E98.cpp (staves).
 * Include it after types.h or m2c_prelude.h. */
#ifndef RF_8017F400_ITEM_UFX_H
#define RF_8017F400_ITEM_UFX_H

typedef struct ItemUfx {
    int (*usable)(u8* unit, u8* item); /* 0x00: whether the unit can use the item (fn_801118C0) */
    u8 x4;                             /* 0x04: can it be used while fn_800CD4DC() is 0x13 (fn_8012B35C) */
    u8 x5;                             /* 0x05: ... and in the other cases */
    void (*select)(void* proc);        /* 0x08: starts the choice of the target, NULL if there is none (fn_8011196C) */
    int (*apply)(void* proc);          /* 0x0C: the effect itself (fn_80111A0C) */
    int (*x10)(void* proc);            /* 0x10: fn_80111A98 */
} ItemUfx;

#endif
