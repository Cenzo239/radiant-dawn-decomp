#ifndef RI_HB_WIDGET_H
#define RI_HB_WIDGET_H
/* The widget base class (0x40 bytes, vtable lbl_8038CB1C) and the scroll bar with an arrow at each end (0xA4 bytes,
   vtables lbl_8038CD64 and lbl_8038CA88), as real C++ classes.

   They live here, once, because their vtables are in the DOL: in a merged link unit every per-function file has a
   namespace of its own, so a class a file defines for itself refers to a vtable name nothing defines
   (__vt__Q25tu_f88HbWidget). Callers map the compiler's names they use to the original labels with a .symbols.json:
     {"__vt__8HbWidget": "lbl_8038CB1C", "__vt__6SbBase": "lbl_8038CD64", "__vt__5SbBar": "lbl_8038CA88",
      "__nw__FUl": "fn_80079150"}
   Standalone: plain C types, so any region can include it next to its own types.h. Names are guesses. */

void* operator new(unsigned long);

class HbObj { public: virtual void v0(); };
class HbRc : public HbObj { public: int rc; virtual void v0(); HbRc() { rc = 0; } };

/* Widget: x0..y1 is the outer rectangle, ix0..iy1 the inner one, a26 the depth. */
class HbWidget : public HbRc {
public:
    short id; short x0, y0, x1, y1; short ix0, iy0, ix1, iy1;
    short a1a, a1c, tx, ty; unsigned char c[4]; short a26, a28; float sx, sy, sz; unsigned long flags; void* a3c;
    virtual void v0();
    /* from the corners */
    HbWidget(short x0_, short y0_, short x1_, short y1_, short ix1_, short iy1_, short a26_, int fl) {
        id = -1;
        x0 = x0_; y0 = y0_; x1 = x1_; y1 = y1_;
        ix0 = 0; iy0 = 0; ix1 = ix1_; iy1 = iy1_;
        a1a = 0; a1c = 0; tx = 0; ty = 0;
        c[0] = 0xff; c[1] = 0xff; c[2] = 0xff; c[3] = 0xff;
        a26 = a26_; a28 = 0;
        sx = 1.0f; sy = 1.0f; sz = 1.0f;
        flags = fl; a3c = 0;
    }
    /* from a position and a size */
    HbWidget(short x0_, short y0_, short w, short h, short a26_, int fl) {
        id = -1;
        x0 = x0_; y0 = y0_; x1 = x0_ + w; y1 = y0_ + h;
        ix0 = 0; iy0 = 0; ix1 = w; iy1 = h;
        a1a = 0; a1c = 0; tx = 0; ty = 0;
        c[0] = 0xff; c[1] = 0xff; c[2] = 0xff; c[3] = 0xff;
        a26 = a26_; a28 = 0;
        sx = 1.0f; sy = 1.0f; sz = 1.0f;
        flags = fl; a3c = 0;
    }
    /* outer and inner size, depth */
    short ow() { return x1 - x0; }
    short oh() { return y1 - y0; }
    short iw() { return ix1 - ix0; }
    short ih() { return iy1 - iy0; }
    short z() { return a26; }
    /* inner rectangle; position (keeps the size) */
    void setI(short a, short b, short c_, short d) { ix0 = a; iy0 = b; ix1 = c_; iy1 = d; }
    void setX(short x) { x1 = x + ow(); x0 = x; }
    void setY(short y) { y1 = y + oh(); y0 = y; }
    void setXY(short x, short y) { setX(x); setY(y); }
};

/* Virtual slots by vtable offset, for calls through the raw vtable pointer of an SbArrow. */
class SbSlots { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); };

struct SbColor {
    unsigned char r, g, b, a;
    SbColor() {}
    SbColor& operator=(const SbColor& o) { if (this != &o) { r = o.r; g = o.g; b = o.b; a = o.a; } return *this; }
};

/* The arrow's vtables. In a namespace, because other sources of a merged unit declare them with other types. */
namespace sb_labels { extern "C" { extern unsigned char lbl_8038C294[], lbl_8038CD98[]; } }

/* Scroll arrow (0x28 bytes): base vtable lbl_8038C294, final vtable lbl_8038CD98, both stored by hand. */
struct SbArrow {
    void* vt; int a4; int a8; unsigned char ac, ad; short x, y, a12, a14; unsigned char p16[2]; float a18, a1c; SbColor c; float a24;
    /* The arrow's address has to come back from an inline call to stay in its own register. */
    /* Device: returns this. Going through it changes the generated code only. */
    SbArrow* self() { return this; }
    SbSlots* slots() { return (SbSlots*)this; }
    void initBase(int kind) {
        vt = sb_labels::lbl_8038C294;
        a4 = 0;
        a8 = kind;
        ac = 1;
        ad = 1;
        a14 = 0;
        a18 = 1.0f;
        a1c = 1.0f;
        c.r = 0x80; c.g = 0x80; c.b = 0x80; c.a = 0xff;
        a24 = 0.0f;
        slots()->v0C();
    }
    void init(int kind) {
        initBase(kind);
        vt = sb_labels::lbl_8038CD98;
        ad = 0;
        {
            SbColor k;
            k.r = 0x40; k.g = 0x40; k.b = 0x80; k.a = 0xff;
            c = k;
        }
    }
    void setPos(short px, short py) { x = px; y = py; a12 = 0; }
};

/* Scroll bar: a widget with an arrow at each end. `inset` is how far left of x it starts (0, 0xc, 0x10 or 0x18). */
class SbBase : public HbWidget {
public:
    short a40, a42, a44; unsigned char a46; int a48, a4c, a50; SbArrow m1; SbArrow m2;
    virtual void v0();
    SbBase(short x, short y, short w, short h, short z, int inset)
        : HbWidget(x - inset, y, w, h, z - 5, 0x10), a40(0), a42(0), a44(0), a46(1), a48(1), a4c(0), a50(0)
    { m1.self()->init(2); m2.self()->init(3); }
};
class SbBar : public SbBase {
public:
    virtual void v0();
    /* `int h` (not short) fixes the register of the sign-extended x in x + w. */
    SbBar(int h, short x, short z, int inset) : SbBase(x, 0, 8, h, z, inset) { placeArrows(); }
    /* In a window with a title strip: starts at `top` and is `cut` shorter than h. Here h is a short, and the
       subtraction stays in the constructor: otherwise h and z swap registers (fn_802414C4). */
    SbBar(short h, short x, short z, int inset, short top, int cut) : SbBase(x, top, 8, h - cut, z, inset) { placeArrows(); }
    void placeArrows() {
        iy0 = 0x18;
        iy1 = (short)(y1 - y0) - 0x18;
        short cx = ((short)(ix1 - ix0) + 1) >> 1;
        short hh = (short)m2.slots()->v24() >> 1;
        m1.setPos(cx, -(hh + iy0));
        m2.setPos(cx, hh + (short)(iy1 - iy0) + (short)((short)(y1 - y0) - iy1));
    }
};
#endif
