/* Static initialiser of the item exchange screen: constructs the fourteen cells and registers their destructor. */
#include "game/rC2_8005259C/trade.h"

void fn_8028BFD8(void* array, void* ctor, void* dtor, u32 size, u32 n); /* __construct_array */
void __register_global_object(void* object, void* dtor, void* record);
void* fn_80065D64(void* cell);          /* constructor of a cell */
void* fn_80065D98(void* cell, int del); /* destructor of a cell */
void fn_80065DF4(void);                 /* destroys the table */

void fn_80065D0C(void) {
    fn_8028BFD8(lbl_803CB4D0, (void*)fn_80065D64, (void*)fn_80065D98, sizeof(TradeCell), 2 * 7);
    __register_global_object(0, (void*)fn_80065DF4, &lbl_803CB4C0);
}
