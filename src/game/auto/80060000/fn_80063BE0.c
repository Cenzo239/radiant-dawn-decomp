/* BitSet<128>: save, slot +8 of its class table (lbl_8037F7E0). */
#include "game/auto/m2c_prelude.h"
#include "game/auto/80060000/u_800607A0.h"
#if TARGET_PC
FE10_PROTO void fn_8008A780(char *, int, void *);
#else
void fn_8008A780(void* stream, int n, void* p); /* writes n bytes */
#endif

void fn_80063BE0(void* set, void* stream) {
    fn_8008A780(stream, 0x10, ((struct BitSet128*)set)->w);
}
