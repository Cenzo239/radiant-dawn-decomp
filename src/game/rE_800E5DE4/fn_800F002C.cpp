/* fn_800F002C: looks up the weapon-type index of a unit's animation class in the name table at
   lbl_804CB7C4, with special cases. The strings are read through the label of the original TU's string
   pool (lbl_803674B4, .rodata), which other units share. Lookup2 is Lookup with u16 n and a different
   declaration order, which is what gives the first lookup its own register ranks; the original probably
   had one inline (fn_800F080C is its out-of-line copy). */
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct Pair { const char* name; int v; } Pair;
typedef struct Unit { struct UData* d; } Unit;
typedef struct UData { u8 pad[0x12]; u8 kind; } UData;
typedef struct UF { u32 f0; u32 f4; } UF;

extern "C" {
extern u8 lbl_803674B4[];
extern void* lbl_804CB7C4;
extern u32 fn_80109A2C(void**);
extern int fn_80291188(const char*, const char*);
extern u8 fn_801108D8(UData*);
extern UF* fn_801116B8(Unit*);

/* Offsets of the (Shift-JIS) type names in the pool */
#define NAME_JAVELIN  ((const char*)lbl_803674B4 + 0x49B) /* "te yari" */
#define NAME_NONE     ((const char*)lbl_803674B4 + 0x4A0) /* "nashi" */
#define NAME_OFF      ((const char*)lbl_803674B4 + 0x4A5) /* "OFF" */
#define NAME_HANDAXE  ((const char*)lbl_803674B4 + 0x4A9) /* "te ono" */
#define NAME_STAFF    ((const char*)lbl_803674B4 + 0x4AE) /* "tsue" */
#define NAME_SWORD    ((const char*)lbl_803674B4 + 0x4B1) /* "ken" */
#define NAME_LANCE    ((const char*)lbl_803674B4 + 0x4B4) /* "yari" */
#define NAME_AXE      ((const char*)lbl_803674B4 + 0x4B7) /* "ono" */
#define NAME_BOW      ((const char*)lbl_803674B4 + 0x4BA) /* "yumi" */
#define NAME_CROSSBOW ((const char*)lbl_803674B4 + 0x4BD) /* "bougan" */
#define NAME_UNARMED  ((const char*)lbl_803674B4 + 0x4C6) /* "sude" */

static inline int Spec(const char* s) {
    if (fn_80291188(NAME_NONE, s) == 0) return -1;
    return -(BOOL)!fn_80291188(NAME_OFF, s);
}
/* s: a local copy, so that the address is formed before the first call as in the original */
static inline int Lookup(const char* name) {
    void* b;
    int n;
    Pair* t;
    int i;
    const char* s;
    s = name;
    b = lbl_804CB7C4;
    n = (u16)fn_80109A2C(&b);
    fn_80109A2C(&b);
    t = (Pair*)b;
    for (i = 0; i < n; i++, t++) {
        if (fn_80291188(t->name, s) == 0) return i;
    }
    return Spec(s);
}
static inline int Lookup2(const char* name) {
    void* b;
    u16 n;
    Pair* t;
    const char* s;
    int i;
    s = name;
    b = lbl_804CB7C4;
    n = (u16)fn_80109A2C(&b);
    fn_80109A2C(&b);
    t = (Pair*)b;
    for (i = 0; i < n; i++, t++) {
        if (fn_80291188(t->name, s) == 0) return i;
    }
    return Spec(s);
}
static inline int Kind(Unit* u) {
    return u->d ? u->d->kind : 0x13;
}
int fn_800F002C(Unit* u, int a) {
    if (u == 0) goto def;
    if (u->d == 0) goto def;
    if (a == 0 && fn_801108D8(u->d) > 1 && !(fn_801116B8(u)->f4 & 0x200)) {
        switch (Kind(u)) {
        case 1:
            return Lookup2(NAME_JAVELIN);
        case 2:
            return Lookup(NAME_HANDAXE);
        }
    }
    if (fn_801116B8(u)->f0 & 0x4000000) {
        return Lookup(NAME_STAFF);
    }
    switch (Kind(u)) {
    case 0:
        return Lookup(NAME_SWORD);
    case 1:
        return Lookup(NAME_LANCE);
    case 2:
        return Lookup(NAME_AXE);
    case 3:
        return Lookup(NAME_BOW);
    case 0xB:
        return Lookup(NAME_STAFF);
    case 4:
        return Lookup(NAME_SWORD);
    case 0xD:
        return Lookup(NAME_CROSSBOW);
    case 0x10:
        return -1;
    default:
    def:
        return Lookup(NAME_UNARMED);
    }
}
}
