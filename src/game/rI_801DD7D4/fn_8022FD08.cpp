/* fn_8022FD08 (0x580): input handler of the forge "confirm" sub-menu (list widget at +0x70). Shows the price
 * (base price * rate + forge surcharge) in widget 4; A on entry 5 buys (or reports "not enough gold"), A on
 * entry 6 closes the sub-menu, clears the forged mark of the item and returns to the item list; key 0x4000 selects
 * entry 5; the rest is the common help-popup handling. Names are guesses.
 * Levers:
 *  - the return to the item list is fn_8022F064 inlined (toList), and the price is its own inline;
 *  - the points' stack slots follow the inline depth: moveTo is one level deeper than slideTo;
 *  - `Depth depth = CHILDREN;` in toList: an enum local is not folded by the front end, which gives the original
 *    `li r5,0` before `li r4,1` in this one call (a literal or an int local gives the other order). A guess at the
 *    source: the standalone fn_8022F064 has the literal's order in the same call.
 *  - split() stands for a virtual method that returns the 4-byte point by value (as mk() in fn_80225DB4.cpp). */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/forge_shop.h"
#pragma auto_inline off

struct Point { s16 x, y; };
/* Item slot (0x28 bytes); `forged` marks an item with its own name and bonuses. */
struct Item { void* def; u8 b4; u8 f0 : 2; u8 forged : 1; u8 f3 : 5; u8 p6[0x22]; };
/* Any child widget: only the position is used here. */
struct Widget { u8 p0[0xa]; s16 x, y; };
/* Price window (widget 4) and help bar (widget -0x1000). */
struct Price { u8 p0[0x44]; int value; };
struct HelpBar { u8 p0[0x64]; const char* text; };
/* The confirm list (ref-counted). */
class Menu {
public:
    virtual void destroy(int);    /* +0x08 */
    virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C();
    virtual int select(int);      /* +0x30 */
    virtual int selected();       /* +0x34 */
    virtual int activate(int);    /* +0x38 */
    virtual int v3C(); virtual int v40(); virtual int v44();
    virtual const char* helpId(); /* +0x48 */
    virtual u32 helpPos();        /* +0x4C, a Point in r3 */
    int rc; s16 id; s16 x, y; u8 pe[0x62]; Item* item;
};
struct Data { u8 p0[0x10]; void* a10; u8 p14[0x4c]; void* a60; u8 p64[0x28]; const char* a8c; u8 p90[0x14]; const char* aa4; };
struct Shop { u8 p0[0x40]; Item item; u8 p68[4]; Widget* list; Menu* confirm; u8 p74[0x10]; f32 rate; Data* data; };
/* Help popup. */
struct Popup { u32 flags; u8 p4[0x100]; };
enum Depth { CHILDREN, DESCENDANTS };

extern "C" {
extern Popup lbl_8041EB20;
extern VO0N* lbl_804CB5B8;
extern u8 lbl_803CAB38[];

void* fn_801E5640(void*, int, int);
void fn_801E5448(void*, void*);
void fn_801E5734(void*, void*);
void fn_801E5954(void*);
void fn_801E459C(void*, void*, const Point*, int);
void fn_801E495C(void*, void*, const Point*, int);
int fn_801A2224(Popup*);
void fn_801A1DCC(Popup*, const char*, f32, f32);
void fn_801A1AC4(Popup*, void*, const char*, f32, f32);
void fn_801A1CFC(Popup*);
void fn_80253EE4(const char*, f32);
void fn_8014C2AC(void*);
void fn_80083B78(void*);
void fn_80083DC4(void*, int);
int fn_80111074(Item*);
int fn_80112364(Item*, s8, s8, s8, s8);
int fn_800626E0(void*);
Item* fn_80217ABC(void*);
void fn_80110BB4(Item*, Item*);
}

static inline void sound(const char* name) { fn_80253EE4(name, 0.0f); }
static inline void setHelp(void* s, const char* text) {
    HelpBar* h = (HelpBar*)fn_801E5640(s, -0x1000, 0);
    if (h != NULL) h->text = text;
}

static inline void moveTo(void* s, Widget* w, s16 x, s16 y, int block) {
    Point p;
    p.x = x;
    p.y = y;
    fn_801E459C(s, w, &p, block);
}
static inline void moveX(void* s, Widget* w, s16 x, int block) { moveTo(s, w, x, w->y, block); }
/* The same with fn_801E495C; the widget is a field of the shop and is read again after the point is built. */
template <class T> static inline void slideTo(void* s, T*& w, s16 x) {
    Point p;
    s16 y = w->y;
    p.x = x;
    p.y = y;
    fn_801E495C(s, w, &p, 0);
}
template <class T> static inline void slideX(void* s, T*& w, s16 x) { slideTo(s, w, x); }

/* fn_8022F064, inlined: back to the item list. */
static inline void toList(Shop* s) {
    Depth depth = CHILDREN;
    Widget* list = (Widget*)fn_801E5640(s, 1, depth);
    if (list == NULL) {
        list = s->list;
        fn_801E5448(s, list);
    }
    if (list->x != 0xe0) moveX(s, list, 0xe0, 1);
    {
        Item* it = fn_80217ABC(list);
        Price* price = (Price*)fn_801E5640(s, 4, 0);
        if (it != NULL) {
            fn_80110BB4(&s->item, it);
            price->value = s->rate * (f32)fn_80111074(&s->item);
        }
    }
    fn_801E5734(s, list);
    fn_8014C2AC(s->data->a10);
    setHelp(s, s->data->a8c);
}

static inline Point split(u32 r) { Point p; p.x = r >> 16; p.y = r; return p; }
static inline void showHelp(Shop* s) {
    Point p = split(s->confirm->helpPos());
    const char* id = s->confirm->helpId();
    f32 x = p.x;
    f32 y = p.y;
    fn_801A1DCC(&lbl_8041EB20, id, x, y);
}
static inline void openHelp(Shop* s) {
    Point p = split(s->confirm->helpPos());
    const char* id = s->confirm->helpId();
    f32 x = p.x;
    f32 y = p.y;
    fn_801A1AC4(&lbl_8041EB20, s, id, x, y);
    lbl_8041EB20.flags |= 2;
}

/* Price at the shop's rate plus the forge surcharge. */
static inline int priceOf(Shop* s, Item* it) {
    int base = (int)(s->rate * (f32)fn_80111074(it));
    return base + fn_80112364(it, -1, -1, -1, -1);
}

extern "C" void fn_8022FD08(Shop* s) {
    Price* w;
    int old;
    Item* it;
    int keys;
    int price;
    w = (Price*)fn_801E5640(s, 4, 0);
    old = s->confirm->selected();
    it = s->confirm->item;
    s->confirm->activate(1);
    fn_801E5954(s);
    if ((s16)old != (s16)s->confirm->selected()) {
        s->confirm->selected();
        if (fn_801A2224(&lbl_8041EB20) != 0) showHelp(s);
    }
    price = priceOf(s, it);
    w->value = price;
    if (inputBlocked()) return;
    keys = lbl_804CB5B8->v48();
    if ((keys & 0x400) && fn_801A2224(&lbl_8041EB20) == 0) {
        switch ((s16)s->confirm->selected()) {
        case 5:
            if (price > fn_800626E0(lbl_803CAB38)) {
                sound("SFX_SYS_MISS1");
                fn_8014C2AC(s->data->a60);
                setHelp(s, s->data->aa4);
                fn_80083DC4(s, 0x2a);
            } else {
                slideX(s, s->confirm, 0x134);
                sound("SFX_SYS_SELECT1");
                fn_80083B78(s);
            }
            break;
        case 6:
            sound("SFX_SYS_CANCEL1");
            slideX(s, s->confirm, 0x134);
            {
                Menu* m = s->confirm;
                if (m != NULL) {
                    if (--m->rc == 0 && m != NULL) m->destroy(1);
                    s->confirm = NULL;
                }
            }
            it->forged = 0;
            toList(s);
            fn_80083DC4(s, 0xa);
            break;
        }
    } else if ((keys & 0x4000) && fn_801A2224(&lbl_8041EB20) == 0) {
        s->confirm->select(5);
        sound("SFX_SYS_SELECT1");
    } else if ((keys & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0) {
        openHelp(s);
    } else if ((keys & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    }
}
