#include "game/rC2_8005259C/more.h"
#include "game/rC2_8005259C/u_80053E7C.h"
#pragma use_lmw_stmw on

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8037DD48[];
#else
extern "C" void fn_80054124(int proc);
extern "C" void fn_80054164(void);
#pragma push
#pragma pool_strings off /* the name is an object of its own, not part of the string pool */
#pragma readonly_strings on
/* E_RoundBeast: the laguz units on the list transform (list made by fn_80054194) */
void* lbl_8037DD48[16] = {
    (void*)0x2003, (void*)"E_RoundBeast",
    (void*)0x1001, /* 0: one unit */
    (void*)0x200F, (void*)fn_80053E7C,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80054124,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80054164,
    (void*)0x200F, (void*)fn_80053F34,
    (void*)0x100C,
    (void*)0x631001,
    0,
};
#pragma pop
#endif

extern "C" int fn_80054194(void* parent) {
    u8 buf[24];
    int i;
    fn_800CFB34(&lbl_803E7320);
    fn_8010E41C(buf, 0);
    for (i = 1; i <= 0xfe; i++) {
        UFull* u = GetU(i);
        if (u->ec && buf[u->f4->b8] && !(u->flags & 4) && fn_8011799C(lbl_803EC898, u->x, u->y) && *(s16*)lbl_803CAB38.pad12 > 1 && fn_80128744((Unit2*)u) && !fn_801284C4((Unit2*)u)) {
            fn_800CFC50(&lbl_803E7320, u->x, u->y, u->fc, 0);
        }
    }
    if (lbl_803E7320.i0 != 0) {
        fn_80081194(lbl_8037DD48, parent);
        return 1;
    }
    return 0;
}
