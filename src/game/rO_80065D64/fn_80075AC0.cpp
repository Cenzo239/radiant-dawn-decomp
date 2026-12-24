/* Named data files: tag check, relocation, symbol table, 80075874..80076C28 (part). The table of the names of all loaded
 * files is in fn_80076D48.cpp. */
#include "game/rO_80065D64/types.h"
#pragma auto_inline off
#pragma pool_strings off
#pragma readonly_strings on /* the tag is in .sdata2 */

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
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern s8* lbl_804CA3A8;
#else
/* Tag in the header (Hdr::tag) of a data file whose pointers are relocated */
s8* lbl_804CA3A8 = (s8*)"HSDArc";
#endif

static inline BOOL TagOk(Hdr* h, const s8* m) {
    int i;
    for (i = 0; i < 7; i++) {
        if (h->tag[i] != m[i]) {
            return 0;
        }
    }
    return 1;
}

static inline u32* Keys(Hdr* h) {
    Hdr* q = (Hdr*)((u8*)h + (h->size & ~3));
    return (u32*)(q + 1);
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

static inline void SymFind(Hdr* h, u32* k, u32 key) {
    u32 j;
    for (j = 0; j < h->nKey; j++) {
        if (key == *k) {
            break;
        }
        k++;
    }
}

#if TARGET_PC
extern FE10_PROTO ptr32<Hdr> fn_8023F8EC(void*);
#else
extern Hdr* fn_8023F8EC(void*);
#endif
extern Hdr* fn_8023F1A4(void*, int);
extern void fn_8023F7EC(void*, int);
#if TARGET_PC
extern FE10_PROTO void fn_8023F1A8(ptr32<const void>);
#else
extern void fn_8023F1A8(Hdr*);
#endif
extern void fn_80076D48(const char*, void*);

#pragma push
#pragma use_lmw_stmw on
void fn_80075874(Hdr* h) {
#if TARGET_PC
    /* convert the container header/tables to host order once (data stays big-endian) */
    if (!TagOk(h, lbl_804CA3A8)) {
        fe10_isbin_meta_to_native(h);
    }
#endif
    u8* base = (u8*)h + 0x20;
    u32* keys = (u32*)(base + (h->size & ~3));
    char* strs;
    Sym* s = (Sym*)(keys + h->nKey);
    strs = (char*)(s + h->nSym) + h->nC * 8;
    if (!TagOk(h, lbl_804CA3A8)) {
        u32* k = keys;
        u32 i;
        h->tag[0] = lbl_804CA3A8[0];
        h->tag[1] = lbl_804CA3A8[1];
        h->tag[2] = lbl_804CA3A8[2];
        h->tag[3] = lbl_804CA3A8[3];
        h->tag[4] = lbl_804CA3A8[4];
        h->tag[5] = lbl_804CA3A8[5];
        h->tag[6] = lbl_804CA3A8[6];
        i = 0;
        while (i < h->nKey) {
            u32 v = *k;
            k++;
            i++;
            u32 off = v & ~3;
#if TARGET_PC
            /* big-endian pointer field; the 32-bit value is the window offset */
            fe10_st32(base + off, fe10_ld32(base + off) + fe10_c32(base));
#else
            *(u32*)(base + off) += (u32)base;
#endif
        }
    }
    if (!h->reg) {
        h->reg = 1;
        u32 i = 0;
        if (h->nSym != 0) {
            for (; i < h->nSym; i++) {
                u32 key = s->key;
                const char* name = strs + s->off;
                void* data = base + (key & ~3);
                SymFind(h, keys, key);
                fn_80076D48(name, data);
                s++;
            }
        }
    }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
void fn_80075AC0(Hdr* h);
#pragma pop

Hdr* fn_80075B90(Hdr* h) {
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

void* fn_80075D78(void* a) {
    Hdr* h = fn_8023F1A4(a, 1);
    fn_80075874(h);
    fn_8023F7EC(a, 0x400000);
    return (u8*)GetHdr(h) + 0x20;
}

void* fn_80075FB4(void* a, int f) {
    Hdr* h = fn_8023F1A4(a, f | 1);
    fn_80075874(h);
    fn_8023F7EC(a, 0x400000);
    return (u8*)GetHdr(h) + 0x20;
}

void fn_800761F0(Hdr* h) {
    fn_8023F1A8(GetHdr(h));
}

void fn_800763E0(void* a) {
    fn_8023F1A8(GetHdr((Hdr*)((u8*)GetHdr(fn_8023F8EC(a)) + 0x20)));
}

u32 fn_800767DC(Hdr* h) {
    return GetHdr(h)->nSym;
}
}
