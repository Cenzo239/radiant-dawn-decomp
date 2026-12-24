/* fn_801F977C: opens the menu of the convoy (store, check) and shows its help text. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/u_801F17C4.h"
extern "C" {
extern char lbl_8036F03C[];
struct W;
W* fn_801E5640(void*, int, int);
void* fn_800D5448(void*, void*, int);
}
struct W { u8 p[0x64]; const char* x64; };
struct Sc { u8 p[0x5c]; void* x5c; };
static inline void help(void* o, const char* const& s) {
    W* h = fn_801E5640(o, -0x1000, 0);
    if (h) h->x64 = s;
}
extern "C" void fn_801F977C(Sc* o) {
    outfit::Menu* m = outfit::newConvoyMenu();
    m->x1e = 0;
    o->x5c = fn_800D5448(m, o, 0);
    help(o, lbl_8036F03C + 0x1bb);
}
