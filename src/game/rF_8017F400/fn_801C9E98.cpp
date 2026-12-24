#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* registers the use effects of the staves ("IID_..._UFX") by name */
extern void fn_80076D48(const char* name, void* cls);
extern char lbl_8036E6D8[];
extern const char lbl_8036E6C0[]; /* "E_WarpSeq" */
extern const char lbl_8036E6CC[]; /* "E_HamSeq" */

extern void fn_8003D370(void);
extern void fn_8003D5D8(void);
extern void fn_8003D408(void);
extern void fn_8004AB2C(void);

extern void fn_801C8C80(void);
extern void fn_8003CD54(void);
extern void fn_801C8CB4(void);
extern void fn_801C8D70(void);
extern void fn_801C8E9C(void);
extern void fn_8003CFD4(void);
extern void fn_801C8F10(void);
extern void fn_801C9484(void);
extern void fn_8003D09C(void);
extern void fn_801C92D0(void);
extern void fn_801C8FB4(void);
extern void fn_8003D154(void);
extern void fn_801C8FE8(void);
extern void fn_801C90E0(void);
extern void fn_801C91D8(void);
extern void fn_801C94B8(void);
extern void fn_801C94C8(void);
extern void fn_801C957C(void);
extern void fn_801C9718(void);
extern void fn_801C971C(void);
extern void fn_801C936C(void);
extern void fn_8003D3B0(void);
extern void fn_801C93A0(void);
extern void fn_801C9B18(void);
extern void fn_801C9B80(void);
extern void fn_801C9BC8(void);
extern void fn_801C9C50(void);
extern void fn_801C9CCC(void);
extern void fn_801C9D00(void);
extern void fn_801C9D10(void);
extern void fn_801C9DCC(void);
extern void fn_801C9E0C(void);
extern void fn_801C97D0(void);
extern void fn_801C9980(void);
extern void fn_801C9A0C(void);
extern void fn_8003CE54(void);
extern void fn_801C9A40(void);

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
/* process scripts of the target choice of Warp (fn_801C94B8) and Hammerne (fn_801C9D00) */
void* lbl_8038AB70[11] = {
    (void*)0x2003, (void*)lbl_8036E6C0, (void*)0x200F, (void*)fn_8003D370, (void*)0x100A,
    (void*)0x631201, (void*)0x200F, (void*)fn_8003D5D8, (void*)0x100A, (void*)0x631001, 0,
};
void* lbl_8038AB9C[11] = {
    (void*)0x2003, (void*)lbl_8036E6CC, (void*)0x200F, (void*)fn_8003D408, (void*)0x100A,
    (void*)0x631201, (void*)0x200F, (void*)fn_8004AB2C, (void*)0x100A, (void*)0x631001, 0,
};
static ItemUfx sHeal = { (void*)fn_801C8C80, 1, 0, (void*)fn_8003CD54, (void*)fn_801C8CB4, 0 };
static ItemUfx sReserve = { (void*)fn_801C8C80, 1, 0, 0, (void*)fn_801C8D70, 0 };
static ItemUfx sRest = { (void*)fn_801C8E9C, 1, 0, (void*)fn_8003CFD4, (void*)fn_801C8F10, 0 };
static ItemUfx sMShield = { (void*)fn_801C9484, 1, 0, (void*)fn_8003D09C, (void*)fn_801C92D0, 0 };
static ItemUfx sSleep = { (void*)fn_801C8FB4, 1, 0, (void*)fn_8003D154, (void*)fn_801C8FE8, 0 };
static ItemUfx sSilence = { (void*)fn_801C8FB4, 1, 0, (void*)fn_8003D154, (void*)fn_801C90E0, 0 };
static ItemUfx sBerserk = { (void*)fn_801C8FB4, 1, 0, (void*)fn_8003D154, (void*)fn_801C91D8, 0 };
static ItemUfx sWarp = { (void*)fn_801C9484, 1, 0, (void*)fn_801C94B8, (void*)fn_801C94C8, 0 };
static ItemUfx sRewarp = { (void*)fn_801C957C, 1, 0, (void*)fn_801C9718, (void*)fn_801C971C, 0 };
static ItemUfx sRescue = { (void*)fn_801C936C, 1, 0, (void*)fn_8003D3B0, (void*)fn_801C93A0, 0 };
static ItemUfx sUnlock = { (void*)fn_801C9B18, 1, 0, (void*)fn_801C9B80, (void*)fn_801C9BC8, (void*)fn_801C9C50 };
static ItemUfx sHammerne = { (void*)fn_801C9CCC, 1, 0, (void*)fn_801C9D00, (void*)fn_801C9D10, 0 };
static ItemUfx sTorch = { (void*)fn_801C9DCC, 1, 0, 0, (void*)fn_801C9E0C, 0 };
static ItemUfx sGoddessRod = { (void*)fn_801C97D0, 1, 0, 0, (void*)fn_801C9980, 0 };
static ItemUfx sMatrona = { (void*)fn_801C9A0C, 1, 0, (void*)fn_8003CE54, (void*)fn_801C9A40, 0 };
#endif

void fn_801C9E98(void) {
    const char* s = lbl_8036E6D8;
    fn_80076D48(s + 0x11E, &sHeal);        /* IID_LIVE */
    fn_80076D48(s + 0x12B, &sHeal);        /* IID_REBLOW */
    fn_80076D48(s + 0x13A, &sHeal);        /* IID_RELIVE */
    fn_80076D48(s + 0x149, &sHeal);        /* IID_RECOVER */
    fn_80076D48(s + 0x159, &sReserve);
    fn_80076D48(s + 0x169, &sRest);
    fn_80076D48(s + 0x176, &sMShield);
    fn_80076D48(s + 0x186, &sSleep);
    fn_80076D48(s + 0x194, &sSleep);       /* IID_ELSLEEP */
    fn_80076D48(s + 0x1A4, &sSilence);
    fn_80076D48(s + 0x1B4, &sSilence);     /* IID_ELSILENCE */
    fn_80076D48(s + 0x1C6, &sBerserk);
    fn_80076D48(s + 0x1D6, &sWarp);
    fn_80076D48(s + 0x1E3, &sRewarp);
    fn_80076D48(s + 0x1F2, &sRescue);
    fn_80076D48(s + 0x201, &sUnlock);
    fn_80076D48(s + 0x210, &sHammerne);
    fn_80076D48(s + 0x221, &sTorch);
    fn_80076D48(s + 0x22F, &sGoddessRod);
    fn_80076D48(s + 0x242, &sMatrona);
}
}
