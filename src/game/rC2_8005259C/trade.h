#ifndef RC2_TRADE_H
#define RC2_TRADE_H
/* Variables of the item exchange screen (processes "E_Trade" and "E_TradeFromBase"), one original file:
 * 0x80063DFC..0x80065E10. Included by the static initialiser fn_80065D0C.c, which owns them; the other files of the
 * screen declare the table with their own view of a cell. */
#include "game/rO_80065D64/types.h"

/* Working copy of one item slot of a unit (unit+0x1BC, seven of 0x28 bytes). Fields as in rP_80105B04/u_8010F4F0.h. */
typedef struct TradeItem {
    void* item;          /* 0x00: the item record, 0 = no item */
    u8 uses;             /* 0x04 */
    u8 flags;            /* 0x05: fn_800650DC clears 0x80 when the item is exchanged */
    char name[0x18];     /* 0x06 */
    s8 mt, hit, crt, wt; /* 0x1E */
    u8 r, g, b, a;       /* 0x22 */
    u8 x26;
} TradeItem;

/* One cell of the screen: two columns (the two units) of seven items */
typedef struct TradeCell {
    s16 x, y;        /* 0x00: where the item is drawn */
    TradeItem item;  /* 0x04 */
    u8 enabled;      /* 0x2C: the cursor can stop here */
    u8 pad2d[3];
} TradeCell;

/* The record with which __register_global_object chains the destructor of a static object */
typedef struct TradeDtorRecord {
    struct TradeDtorRecord* next;
    void* dtor;
    void* object;
} TradeDtorRecord;

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern TradeDtorRecord lbl_803CB4C0;
extern TradeCell lbl_803CB4D0[2][7];
#else
TradeDtorRecord lbl_803CB4C0; /* of the table */
TradeCell lbl_803CB4D0[2][7];
#endif
#ifdef __cplusplus
}
#endif

#endif
