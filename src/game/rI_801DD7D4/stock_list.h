#ifndef RI_STOCK_LIST_H
#define RI_STOCK_LIST_H
/* The widgets of the item screens that fn_801F2954, fn_801F4850 and fn_801F9030 build: the stock list (0x13C bytes,
   twelve categories) with its header row, the title strip and the item detail box, as real C++ classes. Siblings of
   the ones in shop_lists.h and sell_list.h.

   They live in a header because their vtables and the constructor and destructor of the category lists are in the
   DOL: in a merged link unit every per-function file has a namespace of its own, so a class a file defines for itself
   refers to names nothing defines (__vt__Q25tu_f79StockInfo). Callers map the compiler's names to the original labels
   with a .symbols.json (fn_801F9030.symbols.json has all of them). fn_801FFCBC.cpp defines the vtables as data; the
   constructor and destructor of StockCatList are fn_801FDAE0 (fn_801F9938.cpp) and fn_801FDAF8 (fn_80200E50.cpp).
   Class and member names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/wg_list.h"

/* A category list (std::list, 0xC bytes). */
class StockCatList {
public:
    int size; void* prev; void* next;
    StockCatList();
    ~StockCatList();
};

/* Member pointers. In a namespace, because other sources of a merged unit declare or define them with other types. */
namespace stock_labels {
typedef void (HbWidget::*WidgetFn)();
extern "C" {
extern WidgetFn lbl_803741A8;                       /* null */
extern WgCall<StockCatList>::Fn lbl_8038D72C;
extern WidgetFn lbl_8038D738;
void* memset(void*, int, u32);
void fn_801E2F40(void*, void*);
}
}

/* Header row with the category icons: vtables lbl_8038DCA0 and lbl_8038DC70. */
class StockHeadBase : public HbWidget {
public:
    int a40; stock_labels::WidgetFn fn;
    virtual void v0();
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(stock_labels::WidgetFn);
    StockHeadBase(s16 x, s16 y, s16 w, s16 h, s16 z) : HbWidget(x, y, w, h, z, 0x10), a40(0), fn(stock_labels::lbl_803741A8) {}
};
class StockHead : public StockHeadBase {
public:
    virtual void v0();
    StockHead(s16 x, s16 y, s16 w, s16 h, s16 z) : StockHeadBase(x, y, w, h, z) {}
};
/* Item list: vtables lbl_8038DD34 and lbl_8038DCD0. */
class StockListBase : public WgList {
public:
    int a4c; u8 a50, a51, a52; f32 a54; s16 top[12]; s16 cur[12]; s16 a88; s16 a8a, a8c, a8e; f32 a90; s16 a94, a96;
    StockCatList ls[12]; u8 p128[8]; void* a130; void* a134;
    virtual void v0();
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(); virtual void v30(); virtual int v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual void v4C(void*, void*); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60();
    StockListBase(s16 x, s16 y, s16 w, s16 h, s16 z)
        : WgList(x, y, w, h, z, 0x10), a4c(0), a50(0), a51(1), a52(0), a54(2.0f), a8a(-0x8000), a8c(-0x8000), a8e(0), a90(0.0f), a94(0), a96(0), a130(0) {
        stock_labels::memset(top, 0, sizeof(top));
        stock_labels::memset(cur, 0, sizeof(cur));
        WgCall<StockCatList> g(stock_labels::lbl_8038D72C); wgEach(ls, ls + 12, g);
    }
};
class StockList : public StockListBase {
public:
    StockHead* head;
    virtual void v0();
    void bindHead(stock_labels::WidgetFn f) { head->v2C(f); }
    StockList() : StockListBase(0x189, 0x64, 0x110, 0xda, 0x1ea) {
        v2C();
        head = new StockHead(0, 0, 0x11c, 0x20, a26);
        s16 px = -ix0;
        s16 py = 4 - head->oh();
        head->setXY(px, py);
        head->x1 = head->x0 + ow();
        head->flags |= 0x10;
        bindHead(stock_labels::lbl_8038D738);
        stock_labels::fn_801E2F40(this, head);
        tx = 0x12;
        ty = 8;
        a8e = 7;
    }
};

/* Title strip (0x40 bytes, vtable lbl_8038DC10). */
class StockTitle : public HbWidget {
public:
    virtual void v0();
    StockTitle(s16 x, s16 y, s16 w, s16 h, s16 z) : HbWidget(x, y, w, h, z, 0x10) { setI(0, 0, ow(), oh()); }
};
/* Item detail box (0x48 bytes, vtable lbl_8038DC40): the item and the unit that holds it (null in the convoy). */
class StockInfo : public HbWidget {
public:
    void* owner; void* item;
    virtual void v0();
    StockInfo(s16 x, s16 y, s16 w, s16 h, s16 z) : HbWidget(x, y, w, h, z, 0x10), owner(0) { setI(0, 0, ow(), oh()); }
    void setItem(void* it) { item = it; if (!item) owner = 0; }
};
#endif
