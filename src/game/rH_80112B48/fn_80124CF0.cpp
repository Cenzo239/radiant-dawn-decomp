/* Equipment-and-aura stat bonuses, 80124CF0..801264E8. */
#include "game/rH_80112B48/u_80121E3C.h"
#pragma auto_inline off

extern "C" {

extern int fn_8011B77C(void*, void*);
extern u8* fn_801116B8(Inv*);
extern f32 fn_801070A4(Unit*);
extern void* lbl_804CA65C;
extern void* lbl_804CA660;
extern void* lbl_804CA664;

struct Bonus {
    s8 v[7];
    Bonus() {}
    Bonus(const Bonus& o);
};
extern Bonus fn_80107864(u8*, f32);
extern int fn_80124A4C(Unit*, void*, void*);
extern s8 fn_8010F0C8(void);
extern s8 fn_8010F160(void);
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

#define EQUIP_SUM(off)                                                  \
    {                                                                   \
        int idx = EquipIdx(u);                                          \
        if (idx < 0) {                                                  \
            e = 0;                                                      \
        } else {                                                        \
            e = &u->inv[idx];                                           \
        }                                                               \
    }                                                                   \
    if (e) {                                                            \
        r = (s8)e->item[off];                                           \
    }                                                                   \
    for (i = 0; i < 7; i++) {                                           \
        u32 t;                                                          \
        if (base == 0 || base->item == 0) {                             \
            break;                                                      \
        }                                                               \
        t = base->item ? base->item[0x12] : 0x13;                       \
        if (t == 0xe) {                                                 \
            if (base->equipped || (*(u32*)fn_801116B8(base) & 0x2000000)) { \
                r += (s8)base->item[off];                               \
            }                                                           \
        }                                                               \
        base++;                                                         \
    }

/* the body of the three functions that differ only in these values */
#define BONUS_A(off, sk, idx, fn)                                       \
    Inv* base = u->inv;                                                 \
    int r = 0;                                                          \
    Inv* e;                                                             \
    int i;                                                              \
    EQUIP_SUM(off)                                                      \
    r += fn_80124A4C(u, sk, 0) * 5;                                     \
    f32 bio = fn_801070A4(u);                                           \
    {                                                                   \
        Bonus b;                                                        \
        b = fn_80107864(u->skills, bio);                                \
        r += b.v[idx];                                                  \
    }                                                                   \
    if (YuneProtection::isOn(u)) {                                      \
        r += fn();                                                      \
    }                                                                   \
    if (r > 0x7f) {                                                     \
        r = 0x7f;                                                       \
    }                                                                   \
    if (r < -0x80) {                                                    \
        r = -0x80;                                                      \
    }                                                                   \
    return r;

#pragma push
#pragma use_lmw_stmw on
s8 fn_80124CF0(Unit* u) {
    BONUS_A(0x23, lbl_804CA65C, 0, fn_8010F0C8)
}

s8 fn_80124FF4(Unit* u) {
    BONUS_A(0x24, lbl_804CA660, 0, fn_8010F160)
}
#pragma pop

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

#pragma push
#pragma use_lmw_stmw on
static inline s16 Stat5(Unit* u) {
    int v = StatBaseF(u, 5);
    if (v > u->job->max[5]) {
        v = u->job->max[5];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

s8 fn_80125EB8(Unit* u) {
    Inv* base = u->inv;
    int r = 0;
    Inv* e;
    int i;
    EQUIP_SUM(0x27)
    if (YuneProtection::isOn(u)) {
        r += fn_8010F328();
    }
    if (UB(u)->d) {
        r -= Stat5(u);
    }
    if (r > 0x7f) {
        r = 0x7f;
    }
    if (r < -0x80) {
        r = -0x80;
    }
    return r;
}

s8 fn_801261E4(Unit* u) {
    BONUS_A(0x28, lbl_804CA664, 1, fn_8010F3C0)
}

s8 fn_801264E8(Unit* u) {
    Inv* base = u->inv;
    int r = 0;
    Inv* e;
    int i;
    EQUIP_SUM(0x29)
    r += UB(u)->c;
    r += fn_80124A4C(u, lbl_804CA664, 0) * 5;
    f32 bio = fn_801070A4(u);
    {
        Bonus b;
        b = fn_80107864(u->skills, bio);
        r += b.v[1];
    }
    if (YuneProtection::isOn(u)) {
        r += fn_8010F458();
    }
    if (r > 0x7f) {
        r = 0x7f;
    }
    if (r < -0x80) {
        r = -0x80;
    }
    return r;
}
#pragma pop

}
