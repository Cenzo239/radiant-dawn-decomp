/* fn_80042D38: start of a phase (names guessed). */
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
extern "C" {
extern GameState lbl_803CAB38;
extern u8 lbl_803EC898[];
extern Unit** lbl_804CB814;
extern u8* lbl_804CB810;
int fn_8011799C(void*, int, int);
u32* fn_80060728(void*);
void fn_8010E41C(char*, int);
struct Group { Unit* head; u8 pad[8]; };

static inline Unit* unitAt(u8 id) {
    return id ? (Unit*)(lbl_804CB810 + (id - 1) * 0x3f0) : 0;
}


void fn_80102E10(Unit*, int, int, int, f32);
void fn_80114D00(void*);
static inline u32 gsMode(void) { return (fn_80060728(&lbl_803CAB38)[1] >> 28) & 3; }
struct PersonG { u8 pad[0xe3]; s8 gain; };
struct UnitG { u8 pad[0x379]; s8 gain; u8 pad37a[2]; u16 total; };
/* per-turn gain: the unit's own value, or its person's default when negative */
static inline s8 gainOf(Unit* u) {
    if (((UnitG*)u)->gain < 0) return ((PersonG*)u->ec)->gain;
    return ((UnitG*)u)->gain;
}
static inline void addTotal(Unit* u, u8 n) { ((UnitG*)u)->total += n; }
/* The map position bytes are read as u8 and sign-extended at the use. */
#define POS_X(u) ((s8)*(u8*)&(u)->x102)
#define POS_Y(u) ((s8)*(u8*)&(u)->y103)

/* Start of a phase: clear the "acted" flags, refresh units standing on special tiles and add
   each unit's per-turn gain. */
void fn_80042D38(void) {
    u8 m3[0xc];
    u8 m0[0xc];
    int i;
    for (i = 0; i < 4; i++) {
        if (lbl_803CAB38.sideOn[i] && gsMode() == 2) {
            int n = 0;
            Unit* head = ((Group*)lbl_804CB814)[i].head;
            Unit* w = head;
            for (; w;) {
                u32 f = w->f10c;
                w = w->next;
                if (!(f & 1)) n++;
            }
            if (n == 0) {
                for (w = head; w;) {
                    Unit* nx = w->next;
                    FLAGS(w) &= ~1ULL;
                    w = nx;
                }
            }
        }
    }
    fn_8010E41C((char*)m3, 3);
    for (i = 1; i <= 0xfe; i++) {
        Unit* u = unitAt(i);
        if (u->ec && m3[u->f4[8]]) {
            if (gsMode() != 2) {
                FLAGS(u) &= ~1ULL;
            }
            if (!((*fn_80060728(&lbl_803CAB38) >> 12) & 1)) {
                if (fn_8011799C(lbl_803EC898, POS_X(u), POS_Y(u))) {
                    fn_80102E10(u, 0x10, 0, 0, 0.0f);
                }
            }
            FLAGS(u) &= ~0x800ULL;
        }
    }
    fn_8010E41C((char*)m0, 0);
    for (i = 1; i <= 0xfe; i++) {
        Unit* u = unitAt(i);
        if (u->ec && m0[u->f4[8]]) {
            addTotal(u, gainOf(u));
            {
                u64 mm = ~0ULL;
                FLAGS(u) &= mm;
            }
        }
    }
    fn_80114D00(lbl_803EC898);
}
}
