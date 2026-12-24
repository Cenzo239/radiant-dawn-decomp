#ifndef RG_TEXTFONT_H
#define RG_TEXTFONT_H

/* The fonts of the game's texts and the icons inside the texts: the original file 0x800C9770-0x800CD204. Its functions
 * are in fn_800C9918.cpp (icon sheets), fn_800C9EC0.cpp, fn_800C9FA4.cpp and fn_800CA0A4.cpp (fonts), fn_800CA1B4.cpp,
 * fn_800CA3DC.cpp, fn_800CA7A4.cpp, fn_800CABA0.cpp, fn_800CB69C.cpp and fn_800CC71C.cpp (measuring and drawing texts) and
 * fn_800CCEEC.cpp (static initialiser, the two kinds of icon sheet). All names are guesses. */
#include "game/rG_800A3D88/types.h"

struct TextRgba {
    u8 r, g, b, a;
};

struct FileRef;
extern "C" {
void fn_800068A0(FileRef* f, const char* name); /* reads a file */
void fn_80006A2C(FileRef* f);                   /* frees it */
void fn_8023F1A0(const char* name, int flags);  /* starts the read of a file that is needed soon */
int fn_801D09F0();                              /* wide screen? */
}

/* A loaded file */
struct FileRef {
    void* p; /* NULL if there is none */

    FileRef() { p = NULL; }
    void free() {
        if (p != NULL) {
            fn_80006A2C(this);
        }
    }
};

/* The icons of the texts (#Pnnn): one texture of a file, cut into equal cells that are drawn by number. The methods are
 * defined under their symbols.txt names; the symbol map of fn_800CCEEC.cpp, where the vtables are, ties the names of the
 * classes to them. `begin` is the only method declared without inline, so that the compiler leaves the vtable of this class
 * to that file. */
class TextIcons { /* vtable lbl_80383024 */
public:
    void preload() { fn_8023F1A0(fileName(), 0x400); }
    void load() {
        if (file.p == NULL) {
            fn_800068A0(&file, fileName());
        }
    }
    void free() { file.free(); }
    virtual inline ~TextIcons() = 0;                                     /* 0x08 */
    virtual void begin();                                                /* 0x0C fn_800C9770: the icons' TEV stage */
    virtual inline void end();                                           /* 0x10 fn_800C97C0: that of the glyphs */
    virtual inline void loadTexture();                                   /* 0x14 fn_800C986C */
    virtual inline void loadMatrix();                                    /* 0x18 fn_800C9918 */
    virtual inline void draw(int cell, const TextRgba* col, f32 x, f32 y, f32 z); /* 0x1C fn_800C99DC */
    virtual const char* fileName() = 0;                                  /* 0x20 */
    virtual inline int texture();                                        /* 0x24 fn_800C9D58: its index in the file */
    virtual inline int palette();                                        /* 0x28 fn_800C9D60: TLUT to load it into */
    virtual inline int texW();                                           /* 0x2C fn_800C9D68 */
    virtual inline int texH();                                           /* 0x30 fn_800C9DB4 */
    virtual inline int columns();                                        /* 0x34 fn_800C9E00 */
    virtual inline int rows();                                           /* 0x38 fn_800C9E5C */
    virtual int cellW() = 0;                                             /* 0x3C size in the texture */
    virtual int cellH() = 0;                                             /* 0x40 */
    virtual int drawW() = 0;                                             /* 0x44 size on the screen */
    virtual int drawH() = 0;                                             /* 0x48 */

    FileRef file; /* 0x04 (behind the vptr, which stands where the first virtual does) */
};

inline TextIcons::~TextIcons() {
    file.free();
}

/* In the original the methods of the two kinds are written inside the classes: their code lies behind the static
 * initialiser, and each class has its own, writable copy of the file names. On a wide screen the cells are narrower. */
class TextIcons24 : public TextIcons { /* vtable lbl_803830BC: texture 0, cells of 24 x 24 */
public:
    const char* iconFile() { return fn_801D09F0() ? "window/icon_wide.cms" : "window/icon.cms"; }
    virtual inline ~TextIcons24();         /* fn_800CCF84 */
    virtual inline const char* fileName(); /* fn_800CD1CC */
    virtual inline int cellW();            /* fn_800CD18C */
    virtual inline int cellH();            /* fn_800CD184 */
    virtual inline int drawW();            /* fn_800CD144 */
    virtual inline int drawH();            /* fn_800CD13C */
};

class TextIcons32 : public TextIcons { /* vtable lbl_80383070: texture 1, cells of 32 x 32 */
public:
    const char* iconFile() { return fn_801D09F0() ? "window/icon_wide.cms" : "window/icon.cms"; }
    virtual inline ~TextIcons32();         /* fn_800CCFF8 */
    virtual inline const char* fileName(); /* fn_800CD104 */
    virtual inline int texture();          /* fn_800CD0FC */
    virtual inline int cellW();            /* fn_800CD0BC */
    virtual inline int cellH();            /* fn_800CD0B4 */
    virtual inline int drawW();            /* fn_800CD074 */
    virtual inline int drawH();            /* fn_800CD06C */
};

struct Font; /* 0x10 bytes, methods in rJ_800799AC/fn_80077360.cpp */

/* The variables of the original file, defined in fn_800C9EC0.cpp (the two sheets as plain memory, see there) */
extern "C" {
extern const char* lbl_80382A20[6][2]; /* the font files, by wide screen */
extern TextIcons24 lbl_804CB6E0;
extern TextIcons32 lbl_804CB6E8;
extern TextIcons* lbl_804CB6F0;        /* the icons in use; #K and #k in a text switch them */
extern int lbl_804CB6F4;               /* the system font is loaded */
extern Font* lbl_803E7260[6];          /* 0 system, 1 fe_font, 2 talk, 3 bigkana, 4 alpha, 5 ruby */
}

extern "C" Font* fn_80077DB0(Font* f); /* sets the font of the glyph functions and returns the one before */

/* #K and #k: the icons in use from here on, by default the small ones */
static inline void UseIcons(TextIcons* t) {
    lbl_804CB6F0 = t != NULL ? t : &lbl_804CB6E0;
}

/* Font n for the glyph functions; returns the number of the one before, -1 if it is none of the six. */
static inline int UseFont(int n) {
    Font* old = fn_80077DB0(lbl_803E7260[n]);
    int i;
    for (i = 0; i < 6; i++) {
        if (lbl_803E7260[i] == old) return i;
    }
    return -1;
}

#endif
