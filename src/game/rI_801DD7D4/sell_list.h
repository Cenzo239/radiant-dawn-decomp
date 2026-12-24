#ifndef RI_SELL_LIST_H
#define RI_SELL_LIST_H
/* The item list of the sell screen (0xFC bytes, eight categories, built by fn_80202344) with its tab header, as real
   C++ classes. Sibling of the lists of the two shops (fn_80206310.cpp, shop_lists.h).

   In a merged link unit every per-function file has a namespace of its own, so a class a file defines for itself has
   that namespace in its names (__vt__Q25tu_f112SellListBase). These classes need the plain ones, which
   fn_80202344.symbols.json gives to the labels, because the same unit defines the labels: the constructor of the
   category list is fn_80204454, and fn_80204348.cpp has the vtables lbl_8038E4E8, lbl_8038E518 and lbl_8038E548.
   The final class is here too, for the asm fallback: a label named in a class body of a .cpp (lbl_8038E4B0) counts as
   defined there, and the unit then gets the private .data of its asm functions, which nothing can place.
   Class and member names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/wg_list.h"

/* A category list (std::list, 0xC bytes). */
class SellCatList {
public:
    int size; void* prev; void* next;
    SellCatList();
    ~SellCatList();
};

/* Member pointers. In a namespace, because other sources of a merged unit declare or define them with other types. */
namespace sell_labels {
typedef void (HbWidget::*WidgetFn)();
extern "C" {
extern WidgetFn lbl_803741A8;                       /* null */
extern WgCall<SellCatList>::Fn lbl_8038E4A4;
extern WidgetFn lbl_8038E4B0;
void* memset(void*, int, u32);
void fn_801E2F40(void*, void*);
}
}

/* Tab header: vtables lbl_8038E518 and lbl_8038E4E8. */
class SellHeadBase : public HbWidget {
public:
    int a40; sell_labels::WidgetFn fn;
    virtual void v0();
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(sell_labels::WidgetFn);
    SellHeadBase(s16 x, s16 y, s16 w, s16 h, s16 z) : HbWidget(x, y, w, h, z, 0x10), a40(0), fn(sell_labels::lbl_803741A8) {}
};
class SellHead : public SellHeadBase {
public:
    virtual void v0();
    SellHead(s16 x, s16 y, s16 w, s16 h, s16 z) : SellHeadBase(x, y, w, h, z) {}
};
/* Base of the item list: vtable lbl_8038E548. */
class SellListBase : public WgList {
public:
    int a4c; u8 a50, a51, a52; f32 a54; s16 cur[8]; s16 top[8]; s16 a78; s16 a7a, a7c, a7e; f32 a80; s16 a84, a86;
    SellCatList ls[8]; u8 pe8[8]; int af0; u8 pf4[4];
    virtual void v0();
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(); virtual void v30(); virtual int v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual void v4C(void*, void*); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(f32);
    SellListBase(s16 x, s16 y, s16 w, s16 h, s16 z)
        : WgList(x, y, w, h, z, 0x10), a4c(0), a50(0), a51(1), a52(0), a54(2.0f), a7a(-0x8000), a7c(-0x8000), a7e(0), a80(0.0f), a84(0), a86(0), af0(0) {
        sell_labels::memset(cur, 0, sizeof(cur));
        sell_labels::memset(top, 0, sizeof(top));
        WgCall<SellCatList> g(sell_labels::lbl_8038E4A4); wgEach(ls, ls + 8, g);
    }
};
/* Item list: vtable lbl_8038CED8. */
class SellList : public SellListBase {
public:
    SellHead* af8;
    virtual void v0();
    void bindHead(sell_labels::WidgetFn f) { af8->v2C(f); }
    SellList() : SellListBase(0xe0, 0x63, 0x158, 0xc2, 500) {
        v2C();
        af8 = new SellHead(0, 0, 0x154, 0x20, a26);
        s16 px = -ix0;
        s16 py = 4 - af8->oh();
        af8->setXY(px, py);
        af8->x1 = af8->x0 + ow();
        af8->flags |= 0x10;
        bindHead(sell_labels::lbl_8038E4B0);
        sell_labels::fn_801E2F40(this, af8);
        tx = 0x12;
        ty = 8;
        a7e = 6;
    }
};
#endif
