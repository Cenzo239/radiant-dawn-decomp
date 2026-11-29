/* Equipment-and-aura stat bonuses with the halved doubled stat, 801252F8 and 801258D8 (siblings in fn_80124CF0.cpp).
   Under `opt_lifetimes off` the aura test's first flag walk takes its counter and table walker from the
   function (`y`, `q`, by reference), and the second and third doubled-stat reads store into `y`: that puts
   those temps in the flag counter's saved register (r27) as in the original. Locals are declared in this order. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int fn_8011B77C(void*, void*);
extern u8* fn_801116B8(Inv*);
extern f32 fn_801070A4(Unit*);
extern u32 fn_80076D18(const char*);
extern int fn_80291188(const char*, const char*);
extern char lbl_80385DD0[];
extern char lbl_80385DBC[];
extern void* lbl_804CA4EC;
extern void* lbl_804CA4F4;
extern void* lbl_804CA65C;
extern void* lbl_804CA660;
extern void* lbl_804CA664;
extern void* lbl_804CA6D8;
extern int fn_80124A4C(Unit*, void*, void*);
extern s8 fn_8010F0C8(void);
extern s8 fn_8010F160(void);
extern s8 fn_8010F1F8(void);
extern s8 fn_8010F290(void);
extern s8 fn_8010F3C0(void);
extern s8 fn_8010F328(void);
extern s8 fn_8010F458(void);

struct FlagTable {
    u8 pad0[0x144];
    const char* names[0x80]; /* 0x144 */
    u32 hashes[0x80];        /* 0x344 */
    u8 bits[0x10];           /* 0x544 */
};
extern FlagTable lbl_803CAB38;

static inline int flagFind(FlagTable* t, const char* name) {
    u32 h = fn_80076D18(name);
    int i;
    FlagTable* p;
    for (i = 0, p = t; i < 0x80; i++, p = (FlagTable*)((u8*)p + 4)) {
        if (h == p->hashes[0] && fn_80291188(p->names[0], name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline bool flagTestBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}

static inline bool flagGetBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}

static inline int EquipIdx2(Unit* u) {
    int i;
    for (i = 0; i < 7; i++) {
        Inv* it = &u->inv[i];
        if (it->item == 0) {
            break;
        }
        if ((*(u32*)(fn_801116B8(it) + 4) & 0x11) && it->equipped) {
            return (s8)i;
        }
    }
    return -1;
}

struct UBits {
    u16 a : 2;
    u16 b : 2;
    u16 pad : 2;
    u16 d : 2;
    u16 c : 3;
    u16 pad2 : 5;
};
#define UB(u) ((UBits*)&(u)->skills110[2])

static inline int StatJ(Unit* u, int i) {
    return u->stat[i] + u->job->base[i];
}

static inline s16 StatBaseF(Unit* u, int i) {
    int a = StatJ(u, i);
    int v = u->person->base[i] + a;
    if (v > u->job->max[i]) {
        v = u->job->max[i];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

static inline s16 StatDbl(Unit* u, int i) {
    int v = StatBaseF(u, i);
    if (fn_8011B77C(u->skills, lbl_804CA4EC)) {
        if (fn_8011B77C(u->skills, lbl_804CA4F4) || (u->flags10C & 0x8000000)) {
            v *= 1.5f;
        } else {
            v *= 2;
        }
    }
    if (v > u->job->max[i]) {
        v = u->job->max[i];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

static inline int flagFindR(FlagTable* t, const char* name, int& i) {
    u32 h = fn_80076D18(name);
    FlagTable* p;
    for (i = 0, p = t; i < 0x80; i++, p = (FlagTable*)((u8*)p + 4)) {
        if (h == p->hashes[0] && fn_80291188(p->names[0], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline s16 StatDblR(Unit* u, int i, int& v) {
    v = StatBaseF(u, i);
    if (fn_8011B77C(u->skills, lbl_804CA4EC)) {
        if (fn_8011B77C(u->skills, lbl_804CA4F4) || (u->flags10C & 0x8000000)) {
            v *= 1.5f;
        } else {
            v *= 2;
        }
    }
    if (v > u->job->max[i]) {
        v = u->job->max[i];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}
static inline int flagFindo(FlagTable* t, const char* name) { int i; return flagFindR(t, name, i); }
static inline int flagFind2RP(FlagTable* t, const char* name, int& i, FlagTable*& p) {
    u32 h = fn_80076D18(name);
    p = t;
    for (i = 0; i < 0x80; i++) {
        if (h == p->hashes[0] && fn_80291188(p->names[0], name) == 0) {
            return i;
        }
        p = (FlagTable*)((u8*)p + 4);
    }
    return -1;
}
static inline BOOL AuP(Unit* u, int& y, FlagTable*& q) {
    if (u == 0) {
        return 0;
    }
    switch (u->team[8]) {
    case 1:
    case 4:
    default:
        return 0;
    case 0:
    case 2:
    case 3:
    case 5:
        break;
    }
    return flagFind2RP(&lbl_803CAB38, lbl_80385DD0, y, q) >= 0 && flagGetBit(&lbl_803CAB38, flagFindo(&lbl_803CAB38, lbl_80385DBC));
}

#define BONUS_B(NAME, OFF, SK, ST, FN, BIT) \
s8 NAME(Unit* u) { \
    int i; Inv* e; Inv* base; FlagTable* q; int r; int y; \
    base = u->inv; \
    r = 0; \
    { \
        int idx = EquipIdx2(u); \
        if (idx < 0) { \
            e = 0; \
        } else { \
            e = &u->inv[idx]; \
        } \
    } \
    if (e) { \
        r = (s8)e->item[OFF]; \
    } \
    for (i = 0; i < 7; i++) { \
        u32 t; \
        if (base == 0 || base->item == 0) { \
            break; \
        } \
        t = base->item ? base->item[0x12] : 0x13; \
        if (t == 0xe) { \
            if (base->equipped || (*(u32*)fn_801116B8(base) & 0x2000000)) { \
                r += (s8)base->item[OFF]; \
            } \
        } \
        base++; \
    } \
    if (u->flags108 & 0x80) { \
        r += StatDbl(u, ST) / 2; \
    } \
    r += fn_80124A4C(u, SK, 0) * 5; \
    if (AuP(u, y, q)) { \
        r += FN(); \
    } \
    if (UB(u)->BIT) { \
        r -= StatDblR(u, ST, y) / 2; \
    } \
    if ((u->flags10C & 2) && !fn_8011B77C(u->skills, lbl_804CA6D8)) { \
        r -= (r + StatDblR(u, ST, y)) / 2; \
    } \
    if (r > 0x7f) { \
        r = 0x7f; \
    } \
    if (r < -0x80) { \
        r = -0x80; \
    } \
    return r; \
}

#pragma push
#pragma opt_lifetimes off
BONUS_B(fn_801252F8, 0x25, lbl_804CA65C, 3, fn_8010F1F8, a)
BONUS_B(fn_801258D8, 0x26, lbl_804CA660, 4, fn_8010F290, b)
#pragma pop

}
