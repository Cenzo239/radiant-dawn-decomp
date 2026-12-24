/* Set the state of the random number generator (game/rD_8008E3B4/fn_80089AA8.cpp) to one that fn_80089BFC stored. */
#include "game/rJ_800799AC/types.h"

typedef struct Rng {
    u16 a;
    u16 b;
    u16 c;
} Rng;
extern Rng lbl_804CB5D0;

void fn_80089BDC(u16* state) {
    lbl_804CB5D0.a = state[0];
    lbl_804CB5D0.b = state[1];
    lbl_804CB5D0.c = state[2];
}
