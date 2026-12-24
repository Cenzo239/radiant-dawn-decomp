#include "game/rD_8008E3B4/types.h"

#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_803649D4) */

void fn_800C3C3C(const char* name, void* func, int nargs);
#if TARGET_PC
FE10_PROTO int fn_8009CA68(void);
FE10_PROTO int fn_8009CAF4(char *);
FE10_PROTO int fn_8009CC50(char *);
FE10_PROTO int fn_8009CD1C(char *);
FE10_PROTO int fn_8009CD9C(void);
FE10_PROTO int fn_8009CDF8(void);
FE10_PROTO int fn_8009CE68(int);
#else
void fn_8009CA68();
void fn_8009CAF4();
void fn_8009CC50();
void fn_8009CD1C();
void fn_8009CD9C();
void fn_8009CDF8();
void fn_8009CE68();
#endif

/* The strings of fn_8009C76C..fn_8009CD1C, first in the pool of the original TU: this file alone gets the
 * original offsets from them (the TU generator drops the function). */
void StringPool_8009CEA4(void)
{
    const char* volatile s;
    s = "ex1"; s = "ex2"; s = "%s%s"; s = ".cmp"; s = ".gs"; s = ".g"; s = ".tpl"; s = ".ga";
}

/* Registers the script commands of the movie player. */
void fn_8009CEA4(void)
{
    fn_800C3C3C("ScriptMovieStart", fn_8009CA68, 0);
    fn_800C3C3C("ScriptMovieReference", fn_8009CAF4, 1);
    fn_800C3C3C("ScriptMoviePlay", fn_8009CC50, 1);
    fn_800C3C3C("ScriptMoviePreLoad", fn_8009CD1C, 1);
    fn_800C3C3C("ScriptMovieWait", fn_8009CD9C, 0);
    fn_800C3C3C("ScriptMovieEnd", fn_8009CDF8, 0);
    fn_800C3C3C("SetTalkTick", fn_8009CE68, 1);
}
