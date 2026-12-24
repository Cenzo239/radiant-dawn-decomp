#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* registers the use effects of the consumable items ("IID_..._UFX") by name */
extern void fn_80076D48(const char* name, void* cls);
extern char lbl_8036E538[];
extern void fn_801C7AF0(void);
extern void fn_801C7898(void);

extern void fn_801C827C(void);
extern void fn_801C828C(void);
extern void fn_801C8300(void);

extern void fn_801C7B4C(void);
extern void fn_801C7B94(void);
extern void fn_801C7C1C(void);
extern void fn_801C7C64(void);
extern void fn_801C7CF0(void);
extern void fn_801C7D38(void);
extern void fn_801C7DC4(void);
extern void fn_801C7E0C(void);
extern void fn_801C7E98(void);
extern void fn_801C7EFC(void);
extern void fn_801C7F90(void);
extern void fn_801C7FA8(void);
extern void fn_801C8028(void);
extern void fn_801C8030(void);
extern void fn_801C80B0(void);
extern void fn_801C80C0(void);
extern void fn_801C8144(void);
extern void fn_801C8184(void);
extern void fn_801C8208(void);
extern void fn_801C8298(void);
extern void fn_801C8318(void);
extern void fn_801C8380(void);
extern void fn_8003F744(void);
extern void fn_801C83F0(void);
extern void fn_801C8434(void);
extern void fn_8003FBC0(void);
extern void fn_801C846C(void);
extern void fn_801C8598(void);
extern void fn_8003FC28(void);
extern void fn_801C85D0(void);

/* one use effect: whether the unit can use the item, the target choice, the effect itself */
typedef struct ItemUfx {
    void* usable; /* 0x00 */
    u8 x4;
    u8 x5;
    void* select; /* 0x08 */
    void* apply;  /* 0x0C */
    void* x10;
} ItemUfx;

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
static ItemUfx sHerb = { (void*)fn_801C7B4C, 1, 0, 0, (void*)fn_801C7B94, 0 };
static ItemUfx sVulnerary = { (void*)fn_801C7C1C, 1, 0, 0, (void*)fn_801C7C64, 0 };
static ItemUfx sConcoction = { (void*)fn_801C7CF0, 1, 0, 0, (void*)fn_801C7D38, 0 };
static ItemUfx sElixir = { (void*)fn_801C7DC4, 1, 0, 0, (void*)fn_801C7E0C, 0 };
static ItemUfx sOlivi = { (void*)fn_801C7E98, 1, 0, 0, (void*)fn_801C7EFC, 0 };
static ItemUfx sDetoxDrug = { (void*)fn_801C7F90, 1, 0, 0, (void*)fn_801C7FA8, 0 };
static ItemUfx sPanax = { (void*)fn_801C8028, 1, 0, 0, (void*)fn_801C8030, 0 };
static ItemUfx sHolyWater = { (void*)fn_801C80B0, 1, 0, 0, (void*)fn_801C80C0, 0 };
static ItemUfx sJackLight = { (void*)fn_801C8144, 1, 0, 0, (void*)fn_801C8184, 0 };
static ItemUfx sChangeStone = { (void*)fn_801C8208, 1, 0, 0, (void*)fn_801C8298, 0 };
static ItemUfx sChangeGem = { (void*)fn_801C8208, 1, 0, 0, (void*)fn_801C8318, 0 };
static ItemUfx sCard = { (void*)fn_801C8380, 1, 0, (void*)fn_8003F744, (void*)fn_801C83F0, 0 };
static ItemUfx sShineBarrier = { (void*)fn_801C8434, 1, 0, (void*)fn_8003FBC0, (void*)fn_801C846C, 0 };
static ItemUfx sFreyrBomb = { (void*)fn_801C8598, 1, 0, (void*)fn_8003FC28, (void*)fn_801C85D0, 0 };
#endif

void fn_801C864C(void) {
    const char* s = lbl_8036E538;
    fn_80076D48(s + 0x50, &sHerb);
    fn_80076D48(s + 0x5D, &sVulnerary);
    fn_80076D48(s + 0x6F, &sConcoction);
    fn_80076D48(s + 0x82, &sElixir);
    fn_80076D48(s + 0x91, &sOlivi);
    fn_80076D48(s + 0x9F, &sDetoxDrug);
    fn_80076D48(s + 0xB1, &sPanax);
    fn_80076D48(s + 0xBF, &sHolyWater);
    fn_80076D48(s + 0xD1, &sJackLight);
    fn_80076D48(s + 0xE3, &sChangeStone);  /* IID_CHANGESTONE */
    fn_80076D48(s + 0xF7, &sChangeStone);  /* IID_CHANGESTONE1 */
    fn_80076D48(s + 0x10C, &sChangeGem);
    fn_80076D48(s + 0x11E, &sCard);        /* IID_SPECTERCARD */
    fn_80076D48(s + 0x132, &sCard);        /* IID_DEATHCARD */
    fn_80076D48(s + 0x144, &sCard);        /* IID_ANASTASISCARD */
    fn_80076D48(s + 0x15A, &sShineBarrier);
    fn_80076D48(s + 0x16F, &sFreyrBomb);
    fn_801C7AF0();
    fn_801C7898();
}
}
