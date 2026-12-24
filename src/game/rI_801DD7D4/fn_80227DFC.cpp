/* fn_80227DFC (0x31C): brings up the item page of the trade/convoy style window: deactivates the item list (0x82),
 * moves its cursor to the nearest valid slot, shows the item detail panel (0x87, 0x4C bytes, vtable lbl_8038FBD0;
 * built here if it isn't there yet) for the item under the cursor, slides the panels 0x87, 0x88 and 0x83 to their
 * places and sets the caption (0x80) and the help text. Names and fields are guesses.
 *
 * Exact, from wip/r15b/fn_80227DFC.cpp (3 instructions off since round 13: the null of `item` was folded into the
 * zero stored in `active`, so the `b; li r31,0` else arm disappeared). Lever: the lookup must not be one plain
 * `c ? *f() : NULL`. The compiler turns that into a conditional expression, which shares its constant arm with
 * earlier code of the block; with the slot read through an accessor (SlotItem), the inline's own parameter keeps
 * the two arms as real blocks and the null stays in its arm. */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E5734(void*, void*);
void fn_801E41E4(void*, void*, void*, int);
extern char lbl_80371E1C[];
extern u8 lbl_8038FBD0[];

struct XY { s16 x, y; };
struct Slot { void* item; u32 flags; };

/* Any widget: position only. */
struct Wy { void* vt; int rc; s16 id; s16 x, y; };
/* Item list (id 0x82). */
struct ItemList { WF w; u8 p40[0xc]; u8 active; u8 p4d[3]; s16 cursor; };
/* Item detail panel (id 0x87). */
struct ItemPanel { WF w; void* item; void* a44; void* a48; };
struct Caption { WF w; const char* text; };
struct HelpBar { u8 p[0x64]; const char* text; };
/* The window: the panels it keeps between pages. */
struct Win { u8 p[0x48]; Wy* a48; u8 p4c[0xc]; Wy* a58; };

s16 fn_802225E8(ItemList*, s16);      /* nearest valid slot at or before n, or -1 */
Slot* fn_8022291C(ItemList*);         /* slot under the cursor, or NULL */

static inline Slot* CurSlot(ItemList* l) { return fn_8022291C(l); }
static inline void* SlotItem(Slot* p) { return p->item; }
static inline void* CurItem(ItemList* l) { return CurSlot(l) != NULL ? SlotItem(CurSlot(l)) : NULL; }
static inline s16 NotNegative(s16 v) { return v < 0 ? 0 : v; }

static inline void MoveNew(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E459C(s, w, &p, f); }
static inline void MoveOld(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E41E4(s, w, &p, f); }
static inline void SetHelp(void* s, const char* const& str) {
    HelpBar* h = (HelpBar*)fn_801E5640(s, -0x1000, 0);
    if (h != NULL) h->text = str;
}

void fn_80227DFC(Win* s) {
    ItemList* list;
    Wy* w;
    void* item;
    Wy* old;

    list = (ItemList*)fn_801E5640(s, 0x82, 0);
    list->active = 0;
    list->cursor = NotNegative(fn_802225E8(list, list->cursor));
    item = CurItem(list);

    w = (Wy*)fn_801E5640(s, 0x87, 0);
    if (w == NULL) {
        ItemPanel* o = (ItemPanel*)fn_80079150(0x4c);
        w = (Wy*)o;
        if (o != NULL) {
            wfInit(&o->w, 0x191, 0x45, 0x297, 0x10b, 0x106, 0xc6, 0x1cc, 0x10);
            o->w.vt = lbl_8038FBD0;
            o->item = NULL;
            ((VO0N*)o)->v2C();
        }
        ((ItemPanel*)w)->w.id = 0x87;
        ((ItemPanel*)w)->w.a28 = 8;
        ((ItemPanel*)w)->item = item;
        fn_801E5448(s, w);
    }
    if (w->x != 0x13d) MoveNew(s, w, 0x13d, w->y, 1);

    w = (Wy*)fn_801E5640(s, 0x88, 0);
    if (w == NULL) {
        w = s->a58;
        fn_801E5448(s, w);
    }
    if (w->x != 0x144) MoveNew(s, w, 0x144, w->y, 1);

    old = (Wy*)fn_801E5640(s, 0x83, 0);
    if (old == NULL) {
        w = s->a48;
        fn_801E5448(s, w);
        if (w->x != 0x150 || w->y != 0x112) MoveNew(s, w, 0x150, 0x112, 0);
    } else {
        if (old->x != 0x150 || old->y != 0x112) MoveOld(s, old, 0x150, 0x112, 0);
    }
    {
        Caption* t = (Caption*)fn_801E5640(s, 0x80, 0);
        const char* text = lbl_80371E1C;
        t->text = text + 0x8a;
        fn_801E5734(s, list);
        SetHelp(s, text + 0x76);
    }
}
}
