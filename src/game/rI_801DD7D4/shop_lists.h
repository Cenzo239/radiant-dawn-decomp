#ifndef RI_SHOP_LISTS_H
#define RI_SHOP_LISTS_H
/* The item lists of the two shops with their tab headers, as real C++ classes: the item shop's (0xB0 bytes, three
   categories, built by fn_80206310) and the weapon shop's (0xE0 bytes, six categories, built by fn_8020B8C8). Siblings
   of the ones in sell_list.h and stock_list.h.

   They live in a header because their vtables and the constructors and destructors of the category lists are in the
   DOL: in a merged link unit every per-function file has a namespace of its own, so a class a file defines for itself
   has that namespace in its names (__vt__Q25tu_f312ItemShopList, __ct__Q25tu_f315ItemShopCatListFv). The unit that
   defines a label (the vtable lbl_8038CFA8, the destructors fn_801EDEE4 and fn_801EEEEC) uses the plain one, which
   fn_80206310.symbols.json and fn_8020B8C8.symbols.json give to it.
   Class and member names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/wg_list.h"

/* The category lists (std::list, 0xC bytes). Their constructors are functions of the same link unit, fn_802109C0 and
   fn_802109D8. */
class ItemShopCatList {
public:
    int size; void* prev; void* next;
    ItemShopCatList();
    ~ItemShopCatList();
    void clear();
};
class WeaponShopCatList {
public:
    int size; void* prev; void* next;
    WeaponShopCatList();
    ~WeaponShopCatList();
    void clear();
};

/* What a tab header calls when the player goes to another tab: a member function of the list it belongs to. */
class ItemShopListBase;
class WeaponShopListBase;
typedef void (ItemShopListBase::*ItemShopTabFn)(void* scene, int tab, int dir);
typedef void (WeaponShopListBase::*WeaponShopTabFn)(void* scene, int tab, int dir);

/* Member pointers; fn_80206310.cpp and fn_8020B8C8.cpp define the last two of each shop. In namespaces, because other
   sources declare lbl_803741A8, the null one, with another type. */
namespace shop_labels {
namespace item {
extern "C" {
extern ItemShopTabFn lbl_803741A8;
extern WgCall<ItemShopCatList>::Fn lbl_8038F428;
extern ItemShopTabFn lbl_8038F434;
}
}
namespace weapon {
extern "C" {
extern WeaponShopTabFn lbl_803741A8;
extern WgCall<WeaponShopCatList>::Fn lbl_8038F440;
extern WeaponShopTabFn lbl_8038F44C;
}
}
extern "C" {
void* memset(void*, int, u32);
void fn_801E2F40(void*, void*);
}
}

/* Item shop, tab header: vtables lbl_8038E7D8 and lbl_8038E7A8. */
class ItemShopHeadBase : public HbWidget {
public:
    int a40; ItemShopTabFn fn;
    virtual void v0();
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(ItemShopTabFn);
    ItemShopHeadBase(s16 x, s16 y, s16 w, s16 h, s16 z) : HbWidget(x, y, w, h, z, 0x10), a40(0), fn(shop_labels::item::lbl_803741A8) {}
};
class ItemShopHead : public ItemShopHeadBase {
public:
    virtual void v0();
    ItemShopHead(s16 x, s16 y, s16 w, s16 h, s16 z) : ItemShopHeadBase(x, y, w, h, z) {}
};
/* Item shop, item list by category: vtables lbl_8038E808 and lbl_8038CF3C. */
class ItemShopListBase : public WgList {
public:
    int a4c; u8 a50, a51, a52; f32 a54; s16 cur[3]; s16 top[3]; s16 a64; s16 a66, a68, a6a; f32 a6c; s16 a70, a72;
    ItemShopCatList ls[3]; u8 p98[8]; int aa0; u8 pa4[4];
    virtual void v0();
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(); virtual void v30(); virtual int v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual void v4C(void*, int); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(void* scene, int tab, int dir); virtual void v64(f32);
    ItemShopListBase(s16 x, s16 y, s16 w, s16 h, s16 z)
        : WgList(x, y, w, h, z, 0x10), a4c(0), a50(0), a51(1), a52(0), a54(2.0f), a66(-0x8000), a68(-0x8000), a6a(0), a6c(0.0f), a70(0), a72(0), aa0(0) {
        shop_labels::memset(cur, 0, sizeof(cur));
        shop_labels::memset(top, 0, sizeof(top));
        WgCall<ItemShopCatList> g(shop_labels::item::lbl_8038F428); wgEach(ls, ls + 3, g);
    }
};
class ItemShopList : public ItemShopListBase {
public:
    f32 aa8; ItemShopHead* aac;
    virtual void v0();
    void bindHead(ItemShopTabFn f) { aac->v2C(f); }
    ItemShopList() : ItemShopListBase(0xe0, 0x6c, 0x158, 0xda, 500), aa8(1.0f) {
        v2C();
        aac = new ItemShopHead(0, 0, 0x154, 0x20, a26);
        s16 px = -ix0;
        s16 py = 4 - aac->oh();
        aac->setXY(px, py);
        aac->x1 = aac->x0 + ow();
        aac->flags |= 0x10;
        bindHead(shop_labels::item::lbl_8038F434);
        shop_labels::fn_801E2F40(this, aac);
        tx = 0x12;
        ty = 8;
        a6a = 7;
    }
};

/* Weapon shop, tab header: vtables lbl_8038E8A0 and lbl_8038E870. */
class WeaponShopHeadBase : public HbWidget {
public:
    int a40; WeaponShopTabFn fn;
    virtual void v0();
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(WeaponShopTabFn);
    WeaponShopHeadBase(s16 x, s16 y, s16 w, s16 h, s16 z) : HbWidget(x, y, w, h, z, 0x10), a40(0), fn(shop_labels::weapon::lbl_803741A8) {}
};
class WeaponShopHead : public WeaponShopHeadBase {
public:
    virtual void v0();
    WeaponShopHead(s16 x, s16 y, s16 w, s16 h, s16 z) : WeaponShopHeadBase(x, y, w, h, z) {}
};
/* Weapon shop, item list by category: vtables lbl_8038E8D0 and lbl_8038CFA8. */
class WeaponShopListBase : public WgList {
public:
    int a4c; u8 a50, a51, a52; f32 a54; s16 cur[6]; s16 top[6]; s16 a70; s16 a72, a74, a76; f32 a78; s16 a7c, a7e;
    WeaponShopCatList ls[6]; u8 pc8[8]; int ad0; u8 pd4[4];
    virtual void v0();
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2C(); virtual void v30(); virtual int v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual void v4C(void*, int); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(void* scene, int tab, int dir); virtual void v64(f32);
    WeaponShopListBase(s16 x, s16 y, s16 w, s16 h, s16 z)
        : WgList(x, y, w, h, z, 0x10), a4c(0), a50(0), a51(1), a52(0), a54(2.0f), a72(-0x8000), a74(-0x8000), a76(0), a78(0.0f), a7c(0), a7e(0), ad0(0) {
        shop_labels::memset(cur, 0, sizeof(cur));
        shop_labels::memset(top, 0, sizeof(top));
        WgCall<WeaponShopCatList> g(shop_labels::weapon::lbl_8038F440); wgEach(ls, ls + 6, g);
    }
};
class WeaponShopList : public WeaponShopListBase {
public:
    f32 ad8; WeaponShopHead* adc;
    virtual void v0();
    void bindHead(WeaponShopTabFn f) { adc->v2C(f); }
    WeaponShopList() : WeaponShopListBase(0xe0, 0x6c, 0x158, 0xda, 500), ad8(1.0f) {
        v2C();
        adc = new WeaponShopHead(0, 0, 0x154, 0x20, a26);
        s16 px = -ix0;
        s16 py = 4 - adc->oh();
        adc->setXY(px, py);
        adc->x1 = adc->x0 + ow();
        adc->flags |= 0x10;
        bindHead(shop_labels::weapon::lbl_8038F44C);
        shop_labels::fn_801E2F40(this, adc);
        tx = 0x12;
        ty = 8;
        a76 = 7;
    }
};
#endif
