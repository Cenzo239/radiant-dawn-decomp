/* Static initialiser of the file: the class pointers of the three bit sets in the global game data. */
#include "game/auto/m2c_prelude.h"
#include "game/auto/80060000/u_800607A0.h"

void fn_80063BE0(void* set, void* stream);
void fn_80063BF4(void* set, void* stream);
void fn_80063C08(void* set, void* stream);
void fn_80063C1C(void* set, void* stream);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern struct BitSetVt lbl_8037F7E0;
extern struct BitSetVt lbl_8037F7F0;
extern u8 lbl_803CAB38[0x988];
#else
/* Class table of BitSet<128>; the units 80105B04, 801B00C0 and 80242920 have such sets too and take it from here */
struct BitSetVt lbl_8037F7E0 = { 0, 0, fn_80063BE0, fn_80063C08 };
/* Class table of BitSet<384> */
struct BitSetVt lbl_8037F7F0 = { 0, 0, fn_80063BF4, fn_80063C1C };
#endif

void fn_80063BB8(void) {
    M2C_FIELD(&lbl_803CAB38, struct BitSetVt**, 0xD8) = &lbl_8037F7E0;
    M2C_FIELD(&lbl_803CAB38, struct BitSetVt**, 0xEC) = &lbl_8037F7E0;
    M2C_FIELD(&lbl_803CAB38, struct BitSetVt**, 0x100) = &lbl_8037F7F0;
}
