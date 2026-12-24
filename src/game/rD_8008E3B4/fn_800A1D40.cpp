/* End of a chapter, map marks of the location events: 0x800A1D40, 0x800A20F4. */
#include "game/rD_8008E3B4/evflags.h"
#include "game/rD_8008E3B4/u_8009DF28.h"

extern "C" {

extern u8 lbl_803EC898[];

u8* fn_800C3BC8(void* p);
void fn_800444F4(int k);
void fn_80084F0C(const char* name);
int fn_800A0330(u8* p);

int fn_800A1D40(void)
{
    /*P*/
    FlagTable* q3;
    int i;
    FlagTable* q2;
    FlagTable* q;
    BOOL r;
    u32 h2;
    int i2;
    const char* name2;
    const char* name;
    BOOL r2;
    u32 h3;
    int i3;
    const char* name3;
    u32 h;
    BOOL r3;
/*E*/
    if (flagGet(&lbl_803CAB38, "gf_gameover")) {
        fn_800444F4(3);
    } else {
        name = "gf_complete";
        FLAG_GET_R(r, q, name, h, i);
        if (r) {
            fn_800444F4(1);
        }
    }
    name2 = "gf_gameover";
    FLAG_GET_R(r2, q2, name2, h2, i2);
    if (r2) {
        goto ok;
    }
    name3 = "gf_complete";
    FLAG_GET_R(r3, q3, name3, h3, i3);
    if (r3) {
    ok:
        fn_80084F0C("E_BMapPlph");
        fn_80084F0C("E_CP_PhaseMain");
        return 1;
    }
    return 0;
}

#pragma push
#pragma use_lmw_stmw on
void fn_800A20F4(void)
{
    /*P*/
    int one;
    int zero;
    int m1;
    u8* p;
/*E*/
    p = fn_800C3BC8(NULL);
    m1 = -1;
    zero = 0;
    one = 1;
    while (p != NULL) {
        if ((int)p[0xc] == 5) {
            EvFilter s = lbl_803E50B0;
            lbl_803E50B0.b = m1;
            lbl_803E50B0.a = m1;
            lbl_803E50B0.c = zero;
            if (fn_800A0330(p)) {
                s8 x = *(s16*)(p + 0x14);
                s8 y = *(s16*)(p + 0x16);
                lbl_803EC898[x + y * 0x40 + 0x400d] = one;
            }
            lbl_803E50B0.a = s.a;
            lbl_803E50B0.b = s.b;
            lbl_803E50B0.c = s.c;
            lbl_803E50B0.d = s.d;
            lbl_803E50B0.d2 = s.d2;
            lbl_803E50B0.e = s.e;
        }
        p = fn_800C3BC8(p);
    }
}
#pragma pop

}
