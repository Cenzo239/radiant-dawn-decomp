/* fn_801241F4: movement bonus (class base + bit field + skill, +2 with the torch equipped), 801241F4.
   Three equipped-item walks: site 1 an index walk with its own counter (Equip4), sites 2 and 3 share the
   function's counter `i` by reference (E8, E5; E5 walks `base` itself). Under `opt_lifetimes off` the item
   pointer read at site 3 is stored into `i` too, which gives it the counter's saved register (r28). */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the TU's string pool is .rodata (lbl_80369088) and starts here */

extern "C" {

extern int fn_8011B77C(void*, void*);
extern u8* fn_801116B8(Inv*);
extern void* fn_8010B228(const char*);
extern void* lbl_804CA634;

struct UB2 { u16 pad : 11; u16 f : 3; u16 pad2 : 2; };
#define UBF(u) (((UB2*)&(u)->skills110[2])->f)

static inline Inv* Equip4(Unit* u, Inv* base) { Inv* it = base; int i; int idx; for (i = 0; i < 7; i++) { if (it->item == 0) break; if ((*(u32*)(fn_801116B8(it) + 4) & 0x11) && it->equipped) { idx = (s8)i; goto f; } it++; } idx = -1; f: if (idx < 0) return 0; return &u->inv[idx]; }
static inline Inv* E8(Unit* u, Inv* base, int& i) { Inv* it = base; int idx; for (i = 0; i < 7; i++) { if (it->item == 0) break; if ((*(u32*)(fn_801116B8(it) + 4) & 0x11) && it->equipped) { idx = (s8)i; goto f; } it++; } idx = -1; f: if (idx < 0) return 0; return &u->inv[idx]; }
static inline Inv* E5(Unit* u, Inv* base, int& i) { int idx; for (i = 0; i < 7; i++) { if (base->item == 0) break; if ((*(u32*)(fn_801116B8(base) + 4) & 0x11) && base->equipped) { idx = (s8)i; goto f; } base++; } idx = -1; f: if (idx < 0) return 0; return &u->inv[idx]; }

#pragma push
#pragma use_lmw_stmw on
#pragma opt_lifetimes off
int fn_801241F4(Unit* u) {
    Inv* base;
    s8 r;
    int i;
    r = (s8)u->job->padF8[0];
    r += UBF(u);
    r += fn_8011B77C(u->skills, lbl_804CA634) ? 5 : 0;
    base = u->inv;
    if (Equip4(u, base) && (*(u32*)(fn_801116B8(E8(u, base, i)) + 4) & 0x10)) {
        i = (int)E5(u, base, i)->item;
        if ((u8*)i == fn_8010B228("IID_TORCH")) {
            r += 2;
        }
    }
    if (r > 0x63) {
        r = 0x63;
    }
    if (r < 0) {
        r = 0;
    }
    return r;
}
#pragma pop

}
