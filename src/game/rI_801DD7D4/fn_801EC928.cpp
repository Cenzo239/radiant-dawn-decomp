/* fn_801EC928: fn_801EBF00 plus a final `a54 = a26 - 50.0f`.
   Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__6SbBase = lbl_8038CD64, __vt__5SbBar = lbl_8038CA88;
   __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#pragma auto_inline off
#pragma inline_max_size(20000)

class SbOwner : public HbWidget {
public:
    u8 p[0xc]; SbBar* a4c; u8 p50[4]; f32 a54;
    virtual int v0C(SbBar*, int);
};
extern "C" void fn_801E2F40(void*, void*);
#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* .data 0x8038CFA8: virtual table of the item list of the weapon shop, with six pages (WeaponShopList in shop_lists.h;
   fn_8020B8C8 builds it). Same slots as in fn_801EC414.cpp. Only the addresses of the functions matter. */
extern "C" {
void fn_801E2424(void); void fn_801E2924(void); void fn_801E30C8(void); void fn_801E31D4(void); void fn_801EBA3C(void);
void fn_801EBA94(void); void fn_801EBDC4(void); void fn_801EBDCC(void); void fn_801EBDD4(void); void fn_801EC848(void);
void fn_801EC8F0(void); void fn_801EC8FC(void); void fn_801EC910(void); void fn_801EC920(void); void fn_801ECD10(void);
void fn_801ECF24(void); void fn_801EEFA4(void); void fn_801EF020(void); void fn_801EF0F8(void); void fn_801EF21C(void);
void fn_801EF2A0(void); void fn_801EF90C(void); void fn_801EFC28(void); void fn_801EFE4C(void);
void fn_801EC928(SbOwner* s);
void* lbl_8038CFA8[27] = {
    0, 0,
    (void*)fn_801ECD10, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801EF2A0, (void*)fn_801EF90C, (void*)fn_801EFC28, (void*)fn_801EFE4C, (void*)fn_801EC928,
    (void*)fn_801EC910, (void*)fn_801EC8F0, (void*)fn_801EC8FC, (void*)fn_801EBDD4, (void*)fn_801EBDCC,
    (void*)fn_801ECF24, (void*)fn_801EEFA4, (void*)fn_801EF020, (void*)fn_801EF0F8, (void*)fn_801EBA94,
    (void*)fn_801EF21C, (void*)fn_801EBA3C, (void*)fn_801EC848, (void*)fn_801EC920, (void*)fn_801EBDC4,
};
}
#endif
extern "C" void fn_801EC928(SbOwner* s) {
    s->setI(4, 4, s->ow() - 4, s->oh() - 4);
    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    s->a4c = new SbBar(s->ih(), s->iw(), s->a26, 0xc);
    fn_801E2F40(s, s->a4c);
    s->a54 = (f32)s->a26 - 50.0f;
}
