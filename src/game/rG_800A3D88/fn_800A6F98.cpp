#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/u_800A64AC.h"

// Texture set (FE10BTex) for a unit's model: by three names of the unit, else by its army.
extern "C" {
struct AnimE { const char* name; void* a; };
struct E154 { u8 p[0x14D]; u8 n; u8 p14e[2]; AnimE* anims; };
struct UnitA { u8 p[0xF4]; struct { u8 p[8]; u8 m8; }* f4; };
int fn_80291188(const char*, const char*);
const char* fn_800F416C(UnitA*);
const char* fn_801283C0(UnitA*);
const char* fn_801283DC(UnitA*);
static inline int FindN(E154* e, const char* name) {
int n;
int k;
const char* nm;
    nm = name;
    if (nm == NULL) return 0;
    n = e->n;
    for (k = 0; k < n; k++) {
        if (fn_80291188(e->anims[k].name, nm) == 0) return k;
    }
    return -1;
}
#pragma use_lmw_stmw on
int fn_800A6F98(E154* e, UnitA* u) {
    int k;
    if (u != NULL) {
        k = FindN(e, fn_800F416C(u));
        if (k >= 0) return k;
        k = FindN(e, fn_801283C0(u));
        if (k >= 0) return k;
        k = FindN(e, fn_801283DC(u));
        if (k >= 0) return k;
        switch (u->f4->m8) {
        case 0: return FindN(e, STR_ARMY_PLAYER);
        case 1: return FindN(e, STR_ARMY_ENEMY);
        case 2: return FindN(e, STR_ARMY_NEUTRAL);
        case 3: return FindN(e, STR_ARMY_ALLY);
        default: return FindN(e, STR_ARMY_PLAYER);
        }
    }
    return -1;
}
}
