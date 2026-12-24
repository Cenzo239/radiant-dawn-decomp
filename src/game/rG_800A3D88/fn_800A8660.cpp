#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/u_800A64AC.h"

// Opens the battle data file and relocates the tables that hold offsets.
extern "C" {
struct UnitT { u8 p[0x14D]; u8 n; u8 p14e[2]; u8* tex; };
struct GroupT { u8 p[0xB]; u8 n; u8* idx; u8* rate; };
struct ListT { u8 p[8]; u8* m[16]; };
void fn_80075FB4(const char*, int);
u8* fn_80077064(const char*); /* the data that a loaded file has under a name */
u32 fn_80109A2C(u8**);
static inline u16 Cnt(u8* t) {
    u8* r = t;
    u16 n = fn_80109A2C(&r);
    fn_80109A2C(&r);
    return n;
}
static inline u8* Dat(u8* t) {
    u8* r = t;
    fn_80109A2C(&r);
    fn_80109A2C(&r);
    return r;
}
#pragma use_lmw_stmw on
void fn_800A8660() {
    fn_80075FB4("FE10Battle.cms", 0x80);
    lbl_804CB650 = fn_80077064("FE10BUnit");
    lbl_804CB654 = fn_80077064("FE10BAnimData");
    lbl_804CB658 = fn_80077064("FE10BFootEffect");
    lbl_804CB65C = fn_80077064("FE10BSFXList");
    lbl_804CB660 = fn_80077064("FE10BSFXData");
    lbl_804CB664 = fn_80077064("FE10BMapModel");
    lbl_804CB668 = fn_80077064("FE10BMapData");
    lbl_804CB66C = fn_80077064("FE10BSky");
    lbl_804CB670 = fn_80077064("FE10BSkill");
    lbl_804CB674 = fn_80077064("FE10BWeapon");
    lbl_804CB678 = fn_80077064("FE10BWeaponType");
    lbl_804CB67C = fn_80077064("FE10BMotion");
    lbl_804CB680 = fn_80077064("FE10BCamFile");
    lbl_804CB684 = fn_80077064("FE10BCamGroup");
    lbl_804CB688 = fn_80077064("FE10BCamEffect");
    lbl_804CB68C = fn_80077064("FE10BCamList");
    lbl_804CB690 = fn_80077064("FE10BCamType");
    lbl_804CB694 = fn_80077064("FE10BFlags");
    lbl_804CB698 = fn_80077064("FE10BParam");
    lbl_804CB69C = fn_80077064("FE10BSetup");
    u8* tex = Dat(fn_80077064("FE10BTex"));
    int n = Cnt(lbl_804CB650);
    UnitT* u = (UnitT*)Dat(lbl_804CB650);
    for (int i = 0; i < n; i++, u++) {
        u->tex = tex;
        tex += u->n * 8;
    }
    u8* idx = fn_80077064("FE10BCamFileIndex");
    u8* rate = fn_80077064("FE10BCamFileRate");
    n = Cnt(lbl_804CB684);
    GroupT* g = (GroupT*)Dat(lbl_804CB684);
    for (int i = 0; i < n; i++, g++) {
        g->idx = idx;
        g->rate = rate;
        idx += g->n;
        rate += g->n;
    }
    int cnt = Cnt(lbl_804CB67C);
    u8* q = fn_80077064("FE10BCamGroupIndex");
    n = Cnt(lbl_804CB68C);
    ListT* l = (ListT*)Dat(lbl_804CB68C);
    for (int i = 0; i < n; i++, l++) {
        for (int j = 0; j < 16; j++) {
            l->m[j] = q;
            q += cnt;
        }
    }
}
}
