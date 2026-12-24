#include "game/rG_800A3D88/chr.h"
#include "game/rG_800A3D88/u_800BEEF4.h"

#pragma auto_inline off

/* Weapon of a battle character (process "E_BWeaponActor", script lbl_803825A8 in fn_800BF148.cpp): its small
 * functions. */
extern "C" {

extern u8 lbl_803825A8[];

int fn_80007630(void*, const char*);
f32 fn_800A84A4(const char*);
void* fn_80081050(void*, void*);
void fn_8001A954(void*);
void fn_8001AA84(void*);
void fn_800829CC(void*, void*);
void fn_80006EE0(void*);
void fn_8023F1A8(void*);
void fn_80011CBC(void (*)(void*), void*);
int fn_800A6844(void*, int);
void fn_80008F20(void*, u8);
void fn_80008F10(void*, u8, u8, u8);
void* fn_800A7FAC(int);
void fn_80108618(void*, void*);
void fn_801780B0(void*);

/* Effect attached to a battle character */
struct EffData {
    u8 pad[0xC];
    void* mc;
    void* m10;
    void* m14;
    void* m18;
    u8 pad1c[0x21 - 0x1C];
    u8 m21;
};

struct EffMdl {
    u8 pad[0xB];
    u8 mb;
};

struct Eff {
    void* pad0[0x30 / 4];
    void* m30;
    EffMdl* m34;
    EffData* m38;
    Chr* m3c;
    void* m40;
    s16 m44;
    u16 m46;
    Vec m48;
    f32 m54;
    u8 pad58[0x5C - 0x58];
    s16 m5c;
    u8 pad5e[0x6C - 0x5E];
    f32 m6c;
    u8 pad70[0x9C - 0x70];
    f32 m9c;
    f32 ma0;
    u16 ma4;
    s16 ma6;
};

void fn_800BEEF4(Eff* e) {
    Vec v;
    *(u32*)&v.x = 0;
    *(u32*)&v.y = 0;
    *(u32*)&v.z = 0;
    e->m34 = NULL;
    e->m30 = NULL;
    e->m3c = NULL;
    e->m38 = NULL;
    e->m40 = NULL;
    e->m44 = -1;
    e->m46 = 0;
    e->m5c = 0;
    e->ma4 = 0;
    e->m54 = 1.0f;
    e->m48 = v;
}

void fn_800BF0B4(Eff* e) {
    e->m46 |= 1;
    if (e->m34 != NULL) {
        fn_800829CC(e, lbl_803825A8);
        fn_80011CBC(fn_80006EE0, e->m34);
        if (e->m30 != NULL) {
            fn_80011CBC(fn_8023F1A8, e->m30);
        }
        e->m34 = NULL;
        e->m30 = NULL;
        e->m46 = 0;
    }
}

void* fn_800BF138(void* parent) {
    return fn_80081050(lbl_803825A8, parent);
}

void fn_800C1064(Eff*, int);
void fn_800C0F44(Eff*, int);
void fn_800BF444(Eff*, int, int);

void fn_800BF568(Eff* e, int n) {
    if (e->m38 != NULL) {
        if (e->m38->m21 & 2) {
            e->m46 &= ~0x10;
            fn_800C1064(e, 0);
            fn_800829CC(e, lbl_803825A8);
        } else {
            e->m46 |= 0x10;
            fn_800C0F44(e, -1);
            if (n > 1) {
                fn_800BF444(e, n - 1, -1);
            }
        }
    }
}

void fn_800BF750(Eff* e, Chr* c, const char* name) {
    int i = fn_80007630(c->mdl, name);
    e->m3c = c;
    e->m44 = i;
}

void fn_800C0988(Eff* e) {
    e->m6c = 0.0f;
    e->m46 |= 0x40;
    if (e->m40 != NULL) {
        fn_801780B0(e->m40);
        e->m40 = NULL;
    }
}

u8 fn_800C09E0(Eff* e, int i) {
    if (e->m38 == NULL) {
        return 0;
    }
    return fn_800A6844(e->m38, i);
}

void* fn_800C0A18(Eff* e) {
    EffData* d = e->m38;
    if (d == NULL) {
        return NULL;
    }
    return d->mc;
}

void* fn_800C0A34(Eff* e) {
    EffData* d = e->m38;
    if (d == NULL) {
        return NULL;
    }
    return d->m10;
}

void* fn_800C0A50(Eff* e) {
    EffData* d = e->m38;
    if (d == NULL) {
        return NULL;
    }
    return d->m14;
}

void* fn_800C0A6C(Eff* e) {
    EffData* d = e->m38;
    if (d == NULL) {
        return NULL;
    }
    return d->m18;
}

static inline u16 EffFlag(Eff* e, u16 m) {
    return e->m46 & m;
}

BOOL fn_800C0EE4(Eff* e) {
    return EffFlag(e, 2) != 0;
}

void fn_800C0EFC(Eff* e) {
    if (e->m34 != NULL && (e->m46 & 0x10)) {
        fn_8001A954(e->m34);
    }
}

void fn_800C0F20(Eff* e) {
    if (e->m34 != NULL && (e->m46 & 0x10)) {
        fn_8001AA84(e->m34);
    }
}

void fn_800C0F44(Eff* e, int t) {
    if (e->m34 != NULL) {
        if (t < 0) {
            t = fn_800A84A4(STR_WEAPON_FADE_TIME);
        }
        if (e->m38->m21 & 8) {
            if (e->ma4 != 0 && 255.0f == e->ma0) {
                return;
            }
            e->m9c = e->m34->mb;
            e->ma0 = 255.0f;
            if (t == 0) {
                fn_80008F20(e->m34, e->ma0);
            }
        } else {
            if (e->ma4 != 0 && 1.0f == e->ma0) {
                return;
            }
            e->m9c = e->m54;
            e->ma0 = 1.0f;
            if (t == 0) {
                e->m54 = e->ma0;
            }
        }
        e->ma4 = t;
        e->ma6 = 0;
    }
}

void fn_800C1064(Eff* e, int t) {
    if (e->m34 != NULL) {
        if (t < 0) {
            t = fn_800A84A4(STR_WEAPON_FADE_TIME);
        }
        if (e->m38->m21 & 8) {
            if (e->ma4 != 0 && 0.0f == e->ma0) {
                return;
            }
            e->m9c = e->m34->mb;
            e->ma0 = 0.0f;
            if (t == 0) {
                fn_80008F20(e->m34, e->ma0);
            }
        } else {
            if (e->ma4 != 0 && 0.0f == e->ma0) {
                return;
            }
            e->m9c = e->m54;
            e->ma0 = 0.0f;
            if (t == 0) {
                e->m54 = e->ma0;
            }
        }
        e->ma4 = t;
        e->ma6 = 0;
    }
}

void fn_800C1184(Eff* e, int i) {
    e->m38 = (EffData*)fn_800A7FAC(i);
}

void fn_800C11B8(Eff* e, u8* c) {
    if (e->m34 != NULL) {
        fn_80008F10(e->m34, c[0], c[1], c[2]);
        fn_80008F20(e->m34, c[3]);
    }
}

void fn_800C1218(Eff* e, void* p) {
    fn_80108618(e->m34, p);
}

} // extern "C"
