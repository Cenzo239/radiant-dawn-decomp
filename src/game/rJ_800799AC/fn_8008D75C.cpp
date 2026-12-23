/* Bonus experience tally (names guessed): a list of up to eight named awards
   gathered at the end of a chapter.
   The order of the stores after the first call depends on whether the compiler
   has already generated floating-point code when it gets to this function. In
   the original it had, although no function left before this one in the unit
   uses floats. bookExp gives that: a plain `static` helper is compiled where it
   stands and the compiler inlines it below on its own; as `static inline` it
   leaves no earlier code and the first store changes places with the handler's
   address. */
#include "game/rJ_800799AC/types.h"

struct Save {
    u8 pad[0xba];
    s16 xba;
    int xbc;
};

struct Tally {
    char names[8][0x20]; /* 0x000 */
    int vals[8];         /* 0x100 */
    int seen;            /* 0x120 */
    int n;               /* 0x124 */
    int base;            /* 0x128 */

    /* fn_8008DB58 */
    int sum() {
        int s = 0;
        int i;
        for (i = 0; i < n; i++) {
            s += vals[i];
        }
        return s;
    }
};

extern "C" {
extern Save lbl_803CAB38;
extern Tally lbl_803E4EF8;
extern Tally* lbl_804CB608;
extern char lbl_803631E0[];

int fn_80062780(void* save);
int fn_8009EAB8(int cmd, int (*handler)(void*));
const char* fn_800D0864(const char* id);
char* strcpy(char*, const char*);
void fn_8006198C(void* save, f32 v);
int fn_8008D91C(void*);
}

/* Books the awards as experience. (Not force_active: the link drops the copy
   the compiler leaves, as it did in the original.) */
#pragma push
#pragma force_active off
static void bookExp(int total) {
    lbl_803CAB38.xbc = total;
    fn_8006198C(&lbl_803CAB38, total);
}
#pragma pop

extern "C" void fn_8008D75C(void) {
    Tally* t = &lbl_803E4EF8;
    t->base = fn_80062780(&lbl_803CAB38);
    t->n = 0;
    t->seen = 0;
    lbl_804CB608 = t;
    fn_8009EAB8(0xc, fn_8008D91C);
    if (lbl_803CAB38.xba != 0) {
        strcpy(t->names[t->n], fn_800D0864(lbl_803631E0));
        t->vals[t->n] = lbl_803CAB38.xba;
        t->n++;
        t->seen++;
    }
    bookExp(t->sum());
}
