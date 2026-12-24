/* BitSet<128>: load, slot +0xC of its class table (lbl_8037F7E0). */
#include "game/auto/m2c_prelude.h"
#include "game/auto/80060000/u_800607A0.h"
#if TARGET_PC
FE10_PROTO void fn_8008A43C(char *, int, void *);
#else
void fn_8008A43C(void* stream, int n, void* p); /* reads n bytes */
#endif

void fn_80063C08(void* set, void* stream) {
    fn_8008A43C(stream, 0x10, ((struct BitSet128*)set)->w);
}
