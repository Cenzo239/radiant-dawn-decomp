/* fn_801EC414: rebuilds the scroll bar (0xA4 widget with two arrows) along the right edge of a list widget.
   Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__6SbBase = lbl_8038CD64, __vt__5SbBar = lbl_8038CA88;
   __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#pragma auto_inline off
#pragma inline_max_size(20000)

class SbOwner : public HbWidget {
public:
    u8 p[0xc]; SbBar* a4c;
    virtual int v0C(SbBar*, int);
};
extern "C" void fn_801E2F40(void*, void*);
#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* .data 0x8038CF3C: virtual table of the item list of the item shop, with three pages (ItemShopList in shop_lists.h;
   fn_80206310 builds it). Same slots as in fn_801EBF00.cpp and two more. Only the addresses of the functions matter. */
extern "C" {
void fn_801E2424(void); void fn_801E2924(void); void fn_801E30C8(void); void fn_801E31D4(void); void fn_801EBB6C(void);
void fn_801EBBC4(void); void fn_801EBDE8(void); void fn_801EBDF0(void); void fn_801EBDF8(void); void fn_801EC334(void);
void fn_801EC3DC(void); void fn_801EC3E8(void); void fn_801EC3FC(void); void fn_801EC40C(void); void fn_801EC7D0(void);
void fn_801ECEC0(void); void fn_801EDF9C(void); void fn_801EE018(void); void fn_801EE0F0(void); void fn_801EE214(void);
void fn_801EE298(void); void fn_801EE904(void); void fn_801EEC20(void); void fn_801EEE44(void);
void fn_801EC414(SbOwner* s);
void* lbl_8038CF3C[27] = {
    0, 0,
    (void*)fn_801EC7D0, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801EE298, (void*)fn_801EE904, (void*)fn_801EEC20, (void*)fn_801EEE44, (void*)fn_801EC414,
    (void*)fn_801EC3FC, (void*)fn_801EC3DC, (void*)fn_801EC3E8, (void*)fn_801EBDF8, (void*)fn_801EBDF0,
    (void*)fn_801ECEC0, (void*)fn_801EDF9C, (void*)fn_801EE018, (void*)fn_801EE0F0, (void*)fn_801EBBC4,
    (void*)fn_801EE214, (void*)fn_801EBB6C, (void*)fn_801EC334,
    (void*)fn_801EC40C, /* 64, 68: set and get the factor of the prices */
    (void*)fn_801EBDE8,
};
}
#endif
extern "C" void fn_801EC414(SbOwner* s) {
    s->setI(4, 4, s->ow() - 4, s->oh() - 4);
    if (s->a4c != NULL) s->v0C(s->a4c, 0);
    s->a4c = new SbBar(s->ih(), s->iw(), s->a26, 0xc);
    fn_801E2F40(s, s->a4c);
}
