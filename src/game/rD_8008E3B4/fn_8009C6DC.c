#include "game/rD_8008E3B4/types.h"

#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on

void fn_800C3C3C(const char* name, void* func, int nargs);
#if TARGET_PC
FE10_PROTO int fn_8009C5C4(void);
FE10_PROTO int fn_8009C5F8(void);
FE10_PROTO int fn_8009C62C(void);
FE10_PROTO int fn_8009C674(void);
FE10_PROTO int fn_8009C6A8(void);
#else
void fn_8009C5C4();
void fn_8009C5F8();
void fn_8009C62C();
void fn_8009C674();
void fn_8009C6A8();
#endif

#if !TARGET_PC
/* Not game code, nothing calls it (dead-stripped at link time): the strings that the original file pools before the ones
 * of fn_8009C6DC (fn_8009C464 and fn_8009C52C use them), so that these have their original offsets here too. */
#pragma push
#pragma force_active off
void fe10_pool_order_8009C464(const char** p)
{
    p[0] = "GrandFinale";
    p[1] = "EID_FIN";
}
#pragma pop
#endif

/* Registers the script commands of the end of the game. */
void fn_8009C6DC(void)
{
    fn_800C3C3C("Epilogue", fn_8009C5C4, 0);
    fn_800C3C3C("StaffRoll", fn_8009C5F8, 0);
    fn_800C3C3C("FinEffect", fn_8009C62C, 0);
    fn_800C3C3C("WarRecord", fn_8009C674, 0);
    fn_800C3C3C("UnitRanking", fn_8009C6A8, 0);
}
