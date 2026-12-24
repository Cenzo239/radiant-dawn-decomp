#ifndef RK_SPRITESHEET_H
#define RK_SPRITESHEET_H

#include "game/rK_800CF8BC/types.h"

/* Sprite sheets: one texture of a file, cut into equal cells that are drawn by number (1 is the first, 0 draws
 * nothing). The game has two, both from "window/icon.cms": lbl_803E7290 (24x24 icons) and lbl_803E72D8 (32x32).
 * The methods are defined under their symbols.txt names (fn_800CE04C.cpp, fn_800CF890.cpp); the symbol map of
 * fn_800CF890.cpp, which makes the vtables, ties the names of the classes to them. All names are guesses. */

struct Colr {
    u8 r, g, b, a;
};

struct SheetData {
    void* file;       /* 0x00 loaded file, 0 if none */
    u8 tex[0x20];     /* 0x04 GXTexObj */
    u8 tlut[0xC];     /* 0x24 GXTlutObj of the file's palette */
    u8 tintTlut[0xC]; /* 0x30 GXTlutObj of `tint` */
    u16* tint;        /* 0x3C copy of the palette, for drawTint */
    u8 hasTlut;       /* 0x40 */
};

class SpriteSheet : public SheetData { /* vptr at 0x44 */
public:
    virtual void request();                                       /* 0x08 fn_800CE018: starts the read of the file */
    virtual void load();                                          /* 0x0C fn_800CE04C */
    virtual void reload();                                        /* 0x10 fn_800CE168 */
    virtual void free();                                          /* 0x14 fn_800CE1B4 */
    virtual void draw(int x, int y, int cell);                    /* 0x18 fn_800CE208 */
    virtual void blink(int x, int y, int cell, int on, u32 bright, int period); /* 0x1C fn_800CE240 */
    virtual void drawTint(int x, int y, int cell, Colr add);      /* 0x20 fn_800CE3C4 */
    virtual void drawAlpha(f32 x, f32 y, int alpha, int cell);    /* 0x24 fn_800CE6C8 */
    virtual void drawAt(f32 x, f32 y, f32 z, int alpha, int layer, int cell); /* 0x28 fn_800CE8D0 */
    virtual const char* fileName() = 0;                           /* 0x2C */
    virtual int texture() = 0;                                    /* 0x30 index of the texture in the file */
    virtual int width() = 0;                                      /* 0x34 */
    virtual int height() = 0;                                     /* 0x38 */
    virtual int columns() = 0;                                    /* 0x3C */
    virtual int rows() = 0;                                       /* 0x40 */
    virtual int cellW() = 0;                                      /* 0x44 */
    virtual int cellH() = 0;                                      /* 0x48 */
    virtual int drawW() = 0;                                      /* 0x4C */
    virtual int drawH() = 0;                                      /* 0x50 */
};

/* In the original the methods of the two sheets are written inside the classes: their code lies behind the static
 * initialiser, and each class has its own, writable copy of the file names. Here they are declared inline, so that the
 * compiler makes the vtable where a sheet is constructed, and defined one by one in fn_800CF890.cpp. On a wide screen
 * (fn_801D09F0) the widths are 0.76 of the normal ones. */
extern "C" int fn_801D09F0();

class IconSheet24 : public SpriteSheet {
public:
    const char* iconFile() { return fn_801D09F0() ? "window/icon_wide.cms" : "window/icon.cms"; }
    virtual inline const char* fileName(); /* fn_800CFAD4 */
    virtual inline int texture();          /* fn_800CF8BC */
    virtual inline int width();            /* fn_800CF96C */
    virtual inline int height();           /* fn_800CF964 */
    virtual inline int columns();          /* fn_800CF8C4 */
    virtual inline int rows();             /* fn_800CF95C */
    virtual inline int cellW();            /* fn_800CF91C */
    virtual inline int cellH();            /* fn_800CF914 */
    virtual inline int drawW();            /* fn_800CF8CC */
    virtual inline int drawH();            /* fn_800CF90C */
};

class IconSheet32 : public SpriteSheet {
public:
    const char* iconFile() { return fn_801D09F0() ? "window/icon_wide.cms" : "window/icon.cms"; }
    virtual inline const char* fileName(); /* fn_800CFA9C */
    virtual inline int texture();          /* fn_800CFA94 */
    virtual inline int width();            /* fn_800CFA54 */
    virtual inline int height();           /* fn_800CFA4C */
    virtual inline int columns();          /* fn_800CFA44 */
    virtual inline int rows();             /* fn_800CFA3C */
    virtual inline int cellW();            /* fn_800CF9FC */
    virtual inline int cellH();            /* fn_800CF9F4 */
    virtual inline int drawW();            /* fn_800CF9B4 */
    virtual inline int drawH();            /* fn_800CF9AC */
};

#endif
