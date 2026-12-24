#include "game/auto/m2c_prelude.h"
void fn_8007E154(void);
void fn_8007E164(void);
#if TARGET_PC
FE10_PROTO void fn_8007E174(void *, unsigned short);
#else
void fn_8007E174(int, int);
#endif

void fn_801BCA94(void) {
    fn_8007E154();
    fn_8007E174(0, 0x13);
    fn_8007E164();
}
