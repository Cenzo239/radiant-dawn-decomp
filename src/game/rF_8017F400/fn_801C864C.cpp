#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/item_ufx.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036E538) */
extern "C" {
/* registers the use effects of the items that are used up ("IID_..._UFX") by name */
extern void fn_80076D48(const char* name, void* cls);
extern void fn_801C7AF0(void);
extern void fn_801C7898(void);

/* Scaffolding, not game code: the strings of the functions above, which come first in the pool. */
#pragma push
#pragma force_active off
void StringPool_801C864C(const char** p) {
    p[0] = "IID_HERB";
    p[1] = "IID_VULNERARY";
    p[2] = "IID_CONCOCTION";
    p[3] = "IID_ELIXIR";
    p[4] = "IID_OLIVI";
    p[5] = "SFX_BMP_ITEM_KEKKAI1";
}
#pragma pop

extern void fn_801C827C(void);
extern void fn_801C828C(void);
extern void fn_801C8300(void);

/* the functions of the items, declared as the records call them: some take less */
extern BOOL fn_801C7B4C(u8* unit, u8* item);
extern int fn_801C7B94(void* proc);
extern BOOL fn_801C7C1C(u8* unit, u8* item);
extern int fn_801C7C64(void* proc);
extern BOOL fn_801C7CF0(u8* unit, u8* item);
extern int fn_801C7D38(void* proc);
extern BOOL fn_801C7DC4(u8* unit, u8* item);
extern int fn_801C7E0C(void* proc);
extern BOOL fn_801C7E98(u8* unit, u8* item);
extern int fn_801C7EFC(void* proc);
extern BOOL fn_801C7F90(u8* unit, u8* item);
extern int fn_801C7FA8(void* proc);
extern BOOL fn_801C8028(u8* unit, u8* item);
extern int fn_801C8030(void* proc);
extern BOOL fn_801C80B0(u8* unit, u8* item);
extern int fn_801C80C0(void* proc);
extern BOOL fn_801C8144(u8* unit, u8* item);
extern int fn_801C8184(void* proc);
extern BOOL fn_801C8208(u8* unit, u8* item);
extern int fn_801C8298(void* proc);
extern int fn_801C8318(void* proc);
extern BOOL fn_801C8380(u8* unit, u8* item);
extern void fn_8003F744(void* proc);
extern int fn_801C83F0(void* proc);
extern BOOL fn_801C8434(u8* unit, u8* item);
extern void fn_8003FBC0(void* proc);
extern int fn_801C846C(void* proc);
extern BOOL fn_801C8598(u8* unit, u8* item);
extern void fn_8003FC28(void* proc);
extern int fn_801C85D0(void* proc);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8038AA38[];
#define UFX(n) (*(ItemUfx*)(lbl_8038AA38 + 0x20 + (n) * 0x14))
#define sHerb UFX(0)
#define sVulnerary UFX(1)
#define sConcoction UFX(2)
#define sElixir UFX(3)
#define sOlivi UFX(4)
#define sDetoxDrug UFX(5)
#define sPanax UFX(6)
#define sHolyWater UFX(7)
#define sJackLight UFX(8)
#define sChangeStone UFX(9)
#define sChangeGem UFX(10)
#define sCard UFX(11)
#define sShineBarrier UFX(12)
#define sFreyrBomb UFX(13)
#else
/* process scripts of the laguz stone and gem (fn_801C8298, fn_801C8318) */
void* lbl_8038AA20[6] = {
    (void*)0x200F, (void*)fn_801C827C, (void*)0x100A, (void*)0x200F, (void*)fn_801C828C, 0,
};
void* lbl_8038AA38[8] = {
    (void*)0x200F, (void*)fn_801C827C, (void*)0x100A, (void*)0x200F, (void*)fn_801C828C,
    (void*)0x200F, (void*)fn_801C8300, 0,
};
static ItemUfx sHerb = { fn_801C7B4C, 1, 0, NULL, fn_801C7B94, NULL };
static ItemUfx sVulnerary = { fn_801C7C1C, 1, 0, NULL, fn_801C7C64, NULL };
static ItemUfx sConcoction = { fn_801C7CF0, 1, 0, NULL, fn_801C7D38, NULL };
static ItemUfx sElixir = { fn_801C7DC4, 1, 0, NULL, fn_801C7E0C, NULL };
static ItemUfx sOlivi = { fn_801C7E98, 1, 0, NULL, fn_801C7EFC, NULL };
static ItemUfx sDetoxDrug = { fn_801C7F90, 1, 0, NULL, fn_801C7FA8, NULL };
static ItemUfx sPanax = { fn_801C8028, 1, 0, NULL, fn_801C8030, NULL };
static ItemUfx sHolyWater = { fn_801C80B0, 1, 0, NULL, fn_801C80C0, NULL };
static ItemUfx sJackLight = { fn_801C8144, 1, 0, NULL, fn_801C8184, NULL };
static ItemUfx sChangeStone = { fn_801C8208, 1, 0, NULL, fn_801C8298, NULL };
static ItemUfx sChangeGem = { fn_801C8208, 1, 0, NULL, fn_801C8318, NULL };
static ItemUfx sCard = { fn_801C8380, 1, 0, fn_8003F744, fn_801C83F0, NULL };
static ItemUfx sShineBarrier = { fn_801C8434, 1, 0, fn_8003FBC0, fn_801C846C, NULL };
static ItemUfx sFreyrBomb = { fn_801C8598, 1, 0, fn_8003FC28, fn_801C85D0, NULL };
#endif

void fn_801C864C(void) {
    fn_80076D48("IID_HERB_UFX", &sHerb);
    fn_80076D48("IID_VULNERARY_UFX", &sVulnerary);
    fn_80076D48("IID_CONCOCTION_UFX", &sConcoction);
    fn_80076D48("IID_ELIXIR_UFX", &sElixir);
    fn_80076D48("IID_OLIVI_UFX", &sOlivi);
    fn_80076D48("IID_DETOXDRUG_UFX", &sDetoxDrug);
    fn_80076D48("IID_PANAX_UFX", &sPanax);
    fn_80076D48("IID_HOLYWATER_UFX", &sHolyWater);
    fn_80076D48("IID_JACKLIGHT_UFX", &sJackLight);
    fn_80076D48("IID_CHANGESTONE_UFX", &sChangeStone);
    fn_80076D48("IID_CHANGESTONE1_UFX", &sChangeStone);
    fn_80076D48("IID_CHANGEGEM_UFX", &sChangeGem);
    fn_80076D48("IID_SPECTERCARD_UFX", &sCard);
    fn_80076D48("IID_DEATHCARD_UFX", &sCard);
    fn_80076D48("IID_ANASTASISCARD_UFX", &sCard);
    fn_80076D48("IID_SHINEBARRIER_UFX", &sShineBarrier);
    fn_80076D48("IID_FREYRBOMB_UFX", &sFreyrBomb);
    fn_801C7AF0();
    fn_801C7898();
}
}
