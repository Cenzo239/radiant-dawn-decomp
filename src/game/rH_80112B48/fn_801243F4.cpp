/* HP bonus from equipment and aura, 801243F4. */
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
#if TARGET_PC
extern FE10_PROTO void fn_80107864(u8*, void *, float);
#else
extern Bonus fn_80107864(u8*, f32);
#endif
extern int fn_80124A4C(Unit*, void*, void*);
extern s8 fn_8010F030(void);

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

struct UB2 { u16 pad : 11; u16 f : 3; u16 pad2 : 2; };
#define UBF(u) (((UB2*)&(u)->skills110[2])->f)

#define EQUIP_SUM22                                                     \
    {                                                                   \
        int idx = EquipIdx(u);                                          \
        if (idx < 0) {                                                  \
            e = 0;                                                      \
        } else {                                                        \
            e = &u->inv[idx];                                           \
        }                                                               \
    }                                                                   \
    if (e) {                                                            \
        r = *(s8*)(e->item + 0x22);                                     \
    }                                                                   \
    for (i = 0; i < 7; i++) {                                           \
        u32 t;                                                          \
        if (base == 0 || base->item == 0) {                             \
            break;                                                      \
        }                                                               \
        t = base->item ? base->item[0x12] : 0x13;                       \
        if (t == 0xe) {                                                 \
            if (base->equipped || (*(u32*)fn_801116B8(base) & 0x2000000)) { \
                r += (s8)base->item[0x22];                              \
            }                                                           \
        }                                                               \
        base++;                                                         \
    }

#pragma push
#pragma use_lmw_stmw on
s8 fn_801243F4(Unit* u) {
    Inv* base = u->inv;
    int r = 0;
    Inv* e;
    int i;
    EQUIP_SUM22
    if (YuneProtection::isOn(u)) {
        r += fn_8010F030();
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
