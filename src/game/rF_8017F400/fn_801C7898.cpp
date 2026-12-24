/* fn_801C7898: registers the effects of the promotion and stat items ("IID_<item>_UFX") by name with
   fn_80076D48. Items that work alike share one effect; the six effects are lbl_8038A990 (.data), in
   declaration order. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036E3E0) */
extern "C" {
/* one item effect (as in fn_801C864C.cpp): whether the unit can use the item, the target choice, the effect itself */
typedef struct ItemUfx {
    BOOL (*usable)(u8* unit, u8* item); /* 0x00 */
    u8 x4;
    u8 x5;
    void* select;              /* 0x08 */
    int (*apply)(void* proc);  /* 0x0C */
    void* x10;
} ItemUfx;

extern void fn_80076D48(const char* name, void* cls);
extern BOOL fn_801C6F48(u8* unit, u8* item);
extern BOOL fn_801C6FB8(u8* unit, u8* item);
extern int fn_801C7068(void* proc);
extern BOOL fn_801C7110(u8* unit, u8* item);
extern int fn_801C7378(void* proc);
extern BOOL fn_801C7404(u8* unit, u8* item);
extern int fn_801C74B4(void* proc);
extern BOOL fn_801C7558(u8* unit, u8* item);
extern int fn_801C7668(void* proc);
extern BOOL fn_801C7750(u8* unit, u8* item);
extern int fn_801C77DC(void* proc);
extern void fn_801C7898(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8038A990[];
#define UFX(n) (*(ItemUfx*)(lbl_8038A990 + (n) * 0x14))
#define sMasterProof UFX(0)
#define sCrown UFX(1)
#define sStatUp UFX(2)
#define sBuildUp UFX(3)
#define sMartialArt UFX(4)
#define sSatoriSign UFX(5)
#else
static ItemUfx sMasterProof = { fn_801C6F48, 1, 1, NULL, fn_801C7068, NULL };
static ItemUfx sCrown = { fn_801C6FB8, 1, 1, NULL, fn_801C7068, NULL };
static ItemUfx sStatUp = { fn_801C7110, 1, 1, NULL, fn_801C7378, NULL };
static ItemUfx sBuildUp = { fn_801C7404, 1, 1, NULL, fn_801C74B4, NULL };
static ItemUfx sMartialArt = { fn_801C7558, 1, 1, NULL, fn_801C7668, NULL };
static ItemUfx sSatoriSign = { fn_801C7750, 1, 1, NULL, fn_801C77DC, NULL };
#endif

void fn_801C7898(void) {
    fn_80076D48("IID_MASTERPROOF_UFX", &sMasterProof);
    fn_80076D48("IID_MASTERCROWN_UFX", &sCrown);
    fn_80076D48("IID_HOLYCROWN_UFX", &sCrown);
    fn_80076D48("IID_ANGELROBE_UFX", &sStatUp);
    fn_80076D48("IID_ENERGYDROP_UFX", &sStatUp);
    fn_80076D48("IID_SPIRITPOWDER_UFX", &sStatUp);
    fn_80076D48("IID_SECRETBOOK_UFX", &sStatUp);
    fn_80076D48("IID_SPEEDWING_UFX", &sStatUp);
    fn_80076D48("IID_GODDESSICON_UFX", &sStatUp);
    fn_80076D48("IID_DRAGONSHIELD_UFX", &sStatUp);
    fn_80076D48("IID_TALISMAN_UFX", &sStatUp);
    fn_80076D48("IID_BOOTS_UFX", &sBuildUp);
    fn_80076D48("IID_STATUESPALL_UFX", &sBuildUp);
    fn_80076D48("IID_MARTIALART_UFX", &sMartialArt);
    fn_80076D48("IID_SATORISIGN_UFX", &sSatoriSign);
}
}
