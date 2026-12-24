/* Equipment-and-aura stat bonuses with the halved doubled stat, 801252F8 and 801258D8 (siblings in fn_80124CF0.cpp). */
#include "game/rH_80112B48/u_80121E3C.h"
#pragma auto_inline off

extern "C" {

extern int fn_8011B77C(void*, void*);
extern u8* fn_801116B8(Inv*);
extern f32 fn_801070A4(Unit*);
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

static inline int EquipIdx(Unit* u) {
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

/* Two more inline levels around the stat: the original has its value as deep as the flag number of YuneProtection::isOn
   (isOn, has, find), which decides the saved register it gets behind that test. */
static inline s16 StatDbl2(Unit* u, int i) {
    return StatDbl(u, i);
}
static inline s16 Stat(Unit* u, int i) {
    return StatDbl2(u, i);
}

/* the body of both functions, which differ only in these values */
#define BONUS_B(OFF, SK, ST, FN, BIT) \
    Inv* base = u->inv; \
    int r = 0; \
    Inv* e; \
    int i; \
    { \
        int idx = EquipIdx(u); \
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
        r += Stat(u, ST) / 2; \
    } \
    r += fn_80124A4C(u, SK, 0) * 5; \
    if (YuneProtection::isOn(u)) { \
        r += FN(); \
    } \
    if (UB(u)->BIT) { \
        r -= Stat(u, ST) / 2; \
    } \
    if ((u->flags10C & 2) && !fn_8011B77C(u->skills, lbl_804CA6D8)) { \
        r -= (r + Stat(u, ST)) / 2; \
    } \
    if (r > 0x7f) { \
        r = 0x7f; \
    } \
    if (r < -0x80) { \
        r = -0x80; \
    } \
    return r;

s8 fn_801252F8(Unit* u) {
    BONUS_B(0x25, lbl_804CA65C, 3, fn_8010F1F8, a)
}

s8 fn_801258D8(Unit* u) {
    BONUS_B(0x26, lbl_804CA660, 4, fn_8010F290, b)
}

}
