/* fn_802286A4 (0x25C): answer to the yes/no question of the item page (sibling of fn_80227528). On "yes" (0x81) it
 * deactivates the item list (0x82), slides the item panel (0x87) and panel 0x83 out, builds the unit panel (0x86,
 * 0x4C bytes, vtable lbl_8038FB98) for the unit in lbl_803CA870 with the chosen item, slides it in and goes to the
 * next state; on "no" (0x80) it goes to state 0xd. Names and fields are guesses.
 *
 * Exact, from wip/r13b/fn_802286A4.cpp (39 words, registers only: the zero stored in `active` and shared with the
 * constructor wants r31 and got r27; it moves to r31 when two more temporaries are live in its range). Lever: the
 * kept y of each slide is read through a `const` member accessor, `s16 y() const`. With it the position can be built
 * in the call, in a slide inline or from a local; with `w->y0`, a non-const accessor or a free inline in the same
 * places the zero stays in r27.
 * Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__9UnitPanel = lbl_8038FB98; __nw__FUl = fn_80079150.
 * UnitPanel comes from a header: its vtable is in the DOL, so a merged unit needs its global name. */
#include "game/rI_801DD7D4/unit_panel.h"
#pragma auto_inline off

struct Point {
    s16 x, y;
    Point(s16 x_, s16 y_) { x = x_; y = y_; }
};

/* Any widget, with its position. */
class Widget : public HbWidget {
public:
    s16 y() const { return y0; }
};

/* Item list (id 0x82). */
class ItemList : public HbWidget {
public:
    u8 p40[0xc]; u8 active;
};

extern "C" {
void fn_801E5448(void*, void*);                    /* adds a child widget */
void fn_801E459C(void*, void*, const Point&, int); /* slides a child in */
void fn_801E495C(void*, void*, const Point&, int); /* slides a child out */
void* fn_801E5640(void*, int, int);                /* child widget by id */
void fn_80083B78(void*);                           /* next state */
void fn_80083DC4(void*, int);                      /* goes to a state */
void* fn_8010B22C(int);                            /* item by index */
int fn_8011B8A4(void*);
extern u8 lbl_803CA870[0x130];                     /* 0x0 unit, 0xc answer, 0x18 item index */
}

static inline ItemList* List(void* s) { return (ItemList*)fn_801E5640(s, 0x82, 0); }

static inline void ShowUnit(void* s, void* item) {
    UnitPanel* o = new UnitPanel();
    o->id = 0x86;
    o->a28 = 8;
    {
        void* unit = *(void**)lbl_803CA870;
        f32 n;
        o->unit = unit;
        n = unit != NULL ? (f32)fn_8011B8A4((u8*)unit + 0x12c) : -1.0f;
        o->used = n;
    }
    o->item = item;
    fn_801E5448(s, o);
    fn_801E459C(s, o, Point(0x13d, ((Widget*)o)->y()), 1);
}

extern "C" void fn_802286A4(void* s) {
    u8* g;
    void* item;
    Widget* a;
    Widget* b;

    g = lbl_803CA870;
    item = fn_8010B22C(*(int*)(g + 0x18));
    a = (Widget*)fn_801E5640(s, 0x83, 0);
    b = (Widget*)fn_801E5640(s, 0x87, 0);
    switch (g[0xc]) {
    case 0x81:
        List(s)->active = 0;
        fn_801E495C(s, b, Point(0x191, b->y()), 0);
        fn_801E495C(s, a, Point(0x1a4, a->y()), 0);
        ShowUnit(s, item);
        fn_80083B78(s);
        break;
    case 0x80:
        fn_80083DC4(s, 0xd);
        break;
    }
}
