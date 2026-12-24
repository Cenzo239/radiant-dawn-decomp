/* The effect of the keys: fn_801C7988 (usable), fn_801C7A04 (choice of the target) and fn_801C7A70 (the effect itself),
   registered under the names of the three keys by fn_801C7AF0. */
#include "game/auto/m2c_prelude.h"
#include "game/rF_8017F400/item_ufx.h"
#if TARGET_PC
FE10_PROTO void fn_8003D234(void *);
FE10_PROTO unsigned char * fn_80044FD0(char *);
FE10_PROTO void fn_800453B4(char *, char);
FE10_PROTO void fn_800482F8(char *, unsigned char *);
FE10_PROTO void fn_8010F4F0(unsigned char *, void *);
#else
M2C_UNK fn_8003D234();
s32 * fn_80044FD0();
M2C_UNK fn_800453B4();
M2C_UNK fn_800482F8();
M2C_UNK fn_8010F4F0();
#endif
extern u8 lbl_803CA870[0x130];

void fn_801C7A04(void *arg0) {
    M2C_UNK sp8;

    fn_800453B4(lbl_803CA870, 0xA);
    fn_8010F4F0(&sp8, *fn_80044FD0(lbl_803CA870));
    fn_800482F8(lbl_803CA870, &sp8);
    fn_8003D234(arg0);
}

#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036E500) */
extern void fn_80076D48(const char *name, void *cls);
extern int fn_801C7988(u8 *unit, u8 *item);
extern int fn_801C7A70(void *proc);
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8038AA08[];
#define sKey (*(ItemUfx *)lbl_8038AA08)
#else
static ItemUfx sKey = { fn_801C7988, 1, 0, fn_801C7A04, fn_801C7A70, NULL }; /* lbl_8038AA08 */
#endif

void fn_801C7AF0(void) {
    fn_80076D48("IID_TREASUREKEY_UFX", &sKey);
    fn_80076D48("IID_DOORKEY_UFX", &sKey);
    fn_80076D48("IID_ROBBERSKEY_UFX", &sKey);
}
