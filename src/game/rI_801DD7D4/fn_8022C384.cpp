/* fn_8022C384 (0x618): (re)builds the children of the name entry window: the scroll bar on the right edge (0xA4 bytes),
 * the text line above the list (0x80 bytes, id 0x80) and one centred, ref-counted character grid (0x60 bytes, id 0x81).
 * Field names are guesses. Exact, from equiv/fn_8022C384.cpp (87 real words). Levers:
 *  - the widgets are real C++ classes (hb_widget.h, name_entry.h). That alone fixes both constructor blocks up to one
 *    register pair;
 *  - the text line's z comes from the accessor z() (`s->a26` directly swaps r26/r27 between the new widget and z);
 *  - the grid's id and a28 are literals inside the one-iteration loop, so 0x81 and 4 are hoisted into r31/r30;
 *  - setXY takes s16 (int parameters swap r5/r6 in the centring block).
 * Compiler vtables: __vt__8HbWidget = lbl_8038CB1C, __vt__6SbBase = lbl_8038CD64, __vt__5SbBar = lbl_8038CA88,
 * __vt__5Tab80 = lbl_80390468; __nw__FUl = fn_80079150. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#include "game/rI_801DD7D4/name_entry.h"
#pragma auto_inline off
#pragma inline_max_size(20000)

/* The character grid (0x60 bytes, vtable lbl_80390258). fn_8022A5F8 is its constructor: `new Label(0, 0, 0, z)` gives
 * the same code, but would rename that function (__ct__5LabelFisss) for the unit that defines it. */
class Label : public HbWidget {
public:
    int a40; s16 a44[6]; s16 a50, a52; u8 p54[8]; f32 a5c;
    virtual void v0();
};
extern "C" Label* fn_8022A5F8(Label*, int, s16, s16, s16);

/* The window. a7c is a ref-counted pointer (released in the destructor, fn_8022C2D8). */
class Sc2 : public HbWidget {
public:
    u8 p40[0x14]; s16 a54; u8 p56[0x1e]; SbBar* a74; Tab80* a78; Label* a7c;
    virtual void v0C(void*, int);
    virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24();
    virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
};

extern "C" void fn_801E2F40(void*, void*);

extern "C" void fn_8022C384(Sc2* s) {
    s->setI(4, 4, s->ow() - 4, s->oh() - 4);
    s->tx = 0;
    s->ty = 0;
    s->a54 = 0x1c;

    if (s->a74 != NULL) s->v0C(s->a74, 0);
    s->a74 = new SbBar(s->ih(), s->iw(), s->z(), 0x10);
    fn_801E2F40(s, s->a74);

    if (s->a78 != NULL) s->v0C(s->a78, 0);
    s->a78 = new Tab80(s->z());
    s->a78->id = 0x80;
    fn_801E2F40(s, s->a78);

    for (int i = 0; i < 1; i++) {
        Label* r = (Label*)operator new(sizeof(Label));
        if (r != NULL) r = fn_8022A5F8(r, 0, 0, 0, s->z() - 4);
        s->a7c = r;
        if (r != NULL) r->rc++;
        s->a7c->id = 0x81;
        s->a7c->a28 = 4;
        s->a7c->setXY((s->iw() - s->a7c->ow()) >> 1, (s->ih() - s->a7c->oh()) >> 1);
        if (i == (s16)s->v34()) fn_801E2F40(s, s->a7c);
        else s->a7c->sy = 0.0f;
    }
}
