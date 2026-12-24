#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/item_ufx.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036E6D8) */
extern "C" {
/* registers the use effects of the staves ("IID_..._UFX") by name */
extern void fn_80076D48(const char* name, void* cls);

/* Scaffolding, not game code: the strings of fn_801C875C, fn_801C8858 and fn_801C89B4, which come first in the pool. */
#pragma push
#pragma force_active off
void StringPool_801C9E98(const char** p) {
    p[0] = "IID_LIVE";
    p[1] = "IID_RELIVE";
    p[2] = "IID_RECOVER";
    p[3] = "IID_REBLOW";
    p[4] = "IID_RESERVE";
    p[5] = "IID_GODDESSROD";
    p[6] = "IID_REWARP";
    p[7] = "IID_MATRONA";
    p[8] = "IID_HERB";
    p[9] = "IID_VULNERARY";
    p[10] = "IID_CONCOCTION";
    p[11] = "IID_ELIXIR";
    p[12] = "IID_OLIVI";
    p[13] = "IID_DETOXDRUG";
    p[14] = "IID_HOLYWATER";
    p[15] = "IID_JACKLIGHT";
    p[16] = "IID_REST";
    p[17] = "IID_SILENCE";
    p[18] = "IID_ELSILENCE";
    p[19] = "IID_SLEEP";
    p[20] = "IID_ELSLEEP";
    p[21] = "IID_HAMMERNE";
    p[22] = "IID_MSHIELD";
    p[23] = "IID_TORCH";
}
#pragma pop

/* the functions of the staves, declared as the records call them: some take less */
extern BOOL fn_801C8C80(u8* unit, u8* item);
extern void fn_8003CD54(void* proc);
extern int fn_801C8CB4(void* proc);
extern int fn_801C8D70(void* proc);
extern BOOL fn_801C8E9C(u8* unit, u8* item);
extern void fn_8003CFD4(void* proc);
extern int fn_801C8F10(void* proc);
extern BOOL fn_801C9484(u8* unit, u8* item);
extern void fn_8003D09C(void* proc);
extern int fn_801C92D0(void* proc);
extern BOOL fn_801C8FB4(u8* unit, u8* item);
extern void fn_8003D154(void* proc);
extern int fn_801C8FE8(void* proc);
extern int fn_801C90E0(void* proc);
extern int fn_801C91D8(void* proc);
extern void fn_801C94B8(void* proc);
extern int fn_801C94C8(void* proc);
extern BOOL fn_801C957C(u8* unit, u8* item);
extern void fn_801C9718(void* proc);
extern int fn_801C971C(void* proc);
extern BOOL fn_801C936C(u8* unit, u8* item);
extern void fn_8003D3B0(void* proc);
extern int fn_801C93A0(void* proc);
extern BOOL fn_801C9B18(u8* unit, u8* item);
extern void fn_801C9B80(void* proc);
extern int fn_801C9BC8(void* proc);
extern int fn_801C9C50(void* proc);
extern BOOL fn_801C9CCC(u8* unit, u8* item);
extern void fn_801C9D00(void* proc);
extern int fn_801C9D10(void* proc);
extern BOOL fn_801C9DCC(u8* unit, u8* item);
extern int fn_801C9E0C(void* proc);
extern BOOL fn_801C97D0(u8* unit, u8* item);
extern int fn_801C9980(void* proc);
extern BOOL fn_801C9A0C(u8* unit, u8* item);
extern void fn_8003CE54(void* proc);
extern int fn_801C9A40(void* proc);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8038AB9C[];
#define UFX(n) (*(ItemUfx*)(lbl_8038AB9C + 0x2C + (n) * 0x14))
#define sHeal UFX(0)
#define sReserve UFX(1)
#define sRest UFX(2)
#define sMShield UFX(3)
#define sSleep UFX(4)
#define sSilence UFX(5)
#define sBerserk UFX(6)
#define sWarp UFX(7)
#define sRewarp UFX(8)
#define sRescue UFX(9)
#define sUnlock UFX(10)
#define sHammerne UFX(11)
#define sTorch UFX(12)
#define sGoddessRod UFX(13)
#define sMatrona UFX(14)
#else
/* Process scripts of the target choice of Warp (started by fn_801C94B8) and Hammerne (fn_801C9D00): two choices, the
 * second only if the first was not cancelled. Commands: 0x2003 name, 0x200F call, 0x100A wait, 0x1201 goto if the choice
 * was cancelled, 0x1001 label (99: the end), 0 end. */
extern void fn_8003D370(void* proc);
extern void fn_8003D5D8(void* proc);
extern void fn_8003D408(void* proc);
extern void fn_8004AB2C(void* proc);
#pragma pool_strings off /* the names are objects of their own, in front of the functions' pool */
void* lbl_8038AB70[11] = {
    (void*)0x2003, (void*)"E_WarpSeq",
    (void*)0x200F, (void*)fn_8003D370,
    (void*)0x100A,
    (void*)0x631201,
    (void*)0x200F, (void*)fn_8003D5D8,
    (void*)0x100A,
    (void*)0x631001,
    0,
};
void* lbl_8038AB9C[11] = {
    (void*)0x2003, (void*)"E_HamSeq",
    (void*)0x200F, (void*)fn_8003D408,
    (void*)0x100A,
    (void*)0x631201,
    (void*)0x200F, (void*)fn_8004AB2C,
    (void*)0x100A,
    (void*)0x631001,
    0,
};
#pragma pool_strings on
static ItemUfx sHeal = { fn_801C8C80, 1, 0, fn_8003CD54, fn_801C8CB4, NULL };
static ItemUfx sReserve = { fn_801C8C80, 1, 0, NULL, fn_801C8D70, NULL };
static ItemUfx sRest = { fn_801C8E9C, 1, 0, fn_8003CFD4, fn_801C8F10, NULL };
static ItemUfx sMShield = { fn_801C9484, 1, 0, fn_8003D09C, fn_801C92D0, NULL };
static ItemUfx sSleep = { fn_801C8FB4, 1, 0, fn_8003D154, fn_801C8FE8, NULL };
static ItemUfx sSilence = { fn_801C8FB4, 1, 0, fn_8003D154, fn_801C90E0, NULL };
static ItemUfx sBerserk = { fn_801C8FB4, 1, 0, fn_8003D154, fn_801C91D8, NULL };
static ItemUfx sWarp = { fn_801C9484, 1, 0, fn_801C94B8, fn_801C94C8, NULL };
static ItemUfx sRewarp = { fn_801C957C, 1, 0, fn_801C9718, fn_801C971C, NULL };
static ItemUfx sRescue = { fn_801C936C, 1, 0, fn_8003D3B0, fn_801C93A0, NULL };
static ItemUfx sUnlock = { fn_801C9B18, 1, 0, fn_801C9B80, fn_801C9BC8, fn_801C9C50 };
static ItemUfx sHammerne = { fn_801C9CCC, 1, 0, fn_801C9D00, fn_801C9D10, NULL };
static ItemUfx sTorch = { fn_801C9DCC, 1, 0, NULL, fn_801C9E0C, NULL };
static ItemUfx sGoddessRod = { fn_801C97D0, 1, 0, NULL, fn_801C9980, NULL };
static ItemUfx sMatrona = { fn_801C9A0C, 1, 0, fn_8003CE54, fn_801C9A40, NULL };
#endif

void fn_801C9E98(void) {
    fn_80076D48("IID_LIVE_UFX", &sHeal);
    fn_80076D48("IID_REBLOW_UFX", &sHeal);
    fn_80076D48("IID_RELIVE_UFX", &sHeal);
    fn_80076D48("IID_RECOVER_UFX", &sHeal);
    fn_80076D48("IID_RESERVE_UFX", &sReserve);
    fn_80076D48("IID_REST_UFX", &sRest);
    fn_80076D48("IID_MSHIELD_UFX", &sMShield);
    fn_80076D48("IID_SLEEP_UFX", &sSleep);
    fn_80076D48("IID_ELSLEEP_UFX", &sSleep);
    fn_80076D48("IID_SILENCE_UFX", &sSilence);
    fn_80076D48("IID_ELSILENCE_UFX", &sSilence);
    fn_80076D48("IID_BERSERK_UFX", &sBerserk);
    fn_80076D48("IID_WARP_UFX", &sWarp);
    fn_80076D48("IID_REWARP_UFX", &sRewarp);
    fn_80076D48("IID_RESCUE_UFX", &sRescue);
    fn_80076D48("IID_UNLOCK_UFX", &sUnlock);
    fn_80076D48("IID_HAMMERNE_UFX", &sHammerne);
    fn_80076D48("IID_TORCH_UFX", &sTorch);
    fn_80076D48("IID_GODDESSROD_UFX", &sGoddessRod);
    fn_80076D48("IID_MATRONA_UFX", &sMatrona);
}
}
