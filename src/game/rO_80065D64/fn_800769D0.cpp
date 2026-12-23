/* Named data files: name string of symbol idx. h is either the file itself or
   the image right behind its 0x20-byte header (tag check on both). The keys
   follow the image, then the symbols, a second 8-byte table and the names.
   The entry count is an own local of the caller passed by reference: that
   colours it after the inline's table pointers and the scaled index. */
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

extern "C" {
extern s8* lbl_804CA3A8;

static inline BOOL TagOk(Hdr* h, const s8* m) {
    int i;
    for (i = 0; i < 7; i++) {
        if (h->tag[i] != m[i]) {
            return 0;
        }
    }
    return 1;
}

static inline Hdr* GetHdr(Hdr* h) {
    const s8* m = lbl_804CA3A8;
    if (TagOk(h, m)) {
        return h;
    }
    h = (Hdr*)((u8*)h - 0x20);
    if (TagOk(h, m)) {
        return h;
    }
    return 0;
}

static inline u32* Keys(Hdr* h) {
    return (u32*)((u32)h + (h->size & ~3) + 0x20);
}

static inline const char* SymName(Hdr* h, int idx, const u32& n) {
    const char* name;
    u32 j;
    u32* k;
    Sym* tab;
    Sym* e;
    k = Keys(h);
    tab = (Sym*)(k + n);
    name = (char*)(tab + h->nSym) + h->nC * 8 + tab[idx].off;
    e = &tab[idx];
    for (j = 0; j < n; j++) {
        if (e->key == *k) {
            return name;
        }
        k++;
    }
    return name;
}

const char* fn_800769D0(Hdr* h, int idx) {
    u32 n;
    h = GetHdr(h);
    n = h->nKey;
    return SymName(h, idx, n);
}
}
