/* fn_80075AC0: exact (round m10). Takes the symbols of a named data file out of the table of names (fn_80076D48.cpp), once.
 * Lever: the end of the header block is integer arithmetic in a named local,
 * `u32 q = (u32)h + (h->size & ~3); u32* keys = (u32*)(q + 0x20);`, which keeps q in r5 apart from keys (r30);
 * the pointer form through Keys() folds both into r30. Kept apart from fn_80075AC0.cpp, which holds the
 * following functions. */
#include "game/rO_80065D64/types.h"
#pragma auto_inline off

struct Hdr {
    u32 f0;
    u32 size;   /* 4 */
    u32 nKey;   /* 8 */
    u32 nSym;   /* C */
    u32 nC;     /* 10 */
    u8 pad14[4];
    s8 tag[7];  /* 18 */
    s8 reg;     /* 1F */
};

struct Sym { u32 key; u32 off; };

#pragma use_lmw_stmw on
extern "C" {
extern int fn_80077174(const char*);

void fn_80075AC0(Hdr* h) {
    u32 q = (u32)h + (h->size & ~3);
    u32* keys = (u32*)(q + 0x20);
    char* strs;
    Sym* s = (Sym*)(keys + h->nKey);
    strs = (char*)(s + h->nSym) + h->nC * 8;
    if (h->reg) {
        u32 i = 0;
        if (h->nSym != 0 && h->nSym != 0)
        for (; i < h->nSym; i++) {
            u32* k = keys;
            const char* name = strs + s->off;
            u32 j;
            for (j = 0; j < h->nKey; j++) {
                if (s->key == *k) {
                    break;
                }
                k++;
            }
            fn_80077174(name);
            s++;
        }
        h->reg = 0;
    }
}


}
