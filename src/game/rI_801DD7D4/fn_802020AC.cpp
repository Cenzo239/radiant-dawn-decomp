/* fn_802020AC: builds the help bar (0x68 widget, id -0x1000) and the box with the names of the shop and of its keeper
   (0x48 widget, id 3; the keeper is the number at +0x44 of the screen), then sets the help text from the screen's
   context (+0x48)->+0x30.
   Exact (check_func.py --symbol-map fn_802020AC.symbols.json --strict-references). */
#include "game/rI_801DD7D4/types.h"
#include "game/helpbar.h"
#include "game/rI_801DD7D4/shop_info.h"
#include "game/rI_801DD7D4/sshop_str.h"

struct Ctx { u8 p[0x30]; const char* x30; };
struct Sc { u8 p[0x44]; u8 x44; u8 p45[3]; Ctx* x48; };
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E5448(void*, void*);
const char* fn_800D0864(const char*);
#if TARGET_PC
FE10_PROTO ptr32<const char> fn_801E7204(u8);
#else
const char* fn_801E7204(u8); /* name of a shopkeeper */
#endif
}
extern "C" void fn_802020AC(Sc* o) {
    HbHelpBar* s;
    HbInfoPanel* g;
    s = new HbHelpBar;
    s->id = -0x1000;
    s->s.w[3] = 1;
    s->a64 = "";
    s->flags |= 0x10;
    s->a60 = 0;
    s->a28 = 8;
    fn_801E5448(o, s);
    g = new HbInfoPanel;
    g->id = 3;
    g->a28 = 0;
    g->shop = fn_800D0864("MJID_SSHOP");
    g->keeper = fn_801E7204(o->x44);
    fn_801E5448(o, g);
    {
        const char* m = o->x48->x30;
        HbHelpBar* w = (HbHelpBar*)fn_801E5640(o, -0x1000, 0);
        if (w) w->a64 = m;
    }
}
