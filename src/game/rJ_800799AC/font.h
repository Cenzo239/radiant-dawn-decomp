#ifndef RJ_800799AC_FONT_H
#define RJ_800799AC_FONT_H

#include "game/rJ_800799AC/types.h"

/* Fonts (0x80077348..0x80077F98): glyphs by Shift-JIS code. The types and the variables of the translation unit, defined
 * once so that a merged source has one copy, in address order: .bss 0x803CD848-0x803CD868, .sbss 0x804CB598,
 * .sdata 0x804CA3B0. For C and C++. */

/* An entry of the glyph table, sorted by code */
typedef struct Glyph {
    u16 code; /* 0x00 Shift-JIS */
    u16 cell; /* 0x02 number of its picture */
    u16 w;    /* 0x04 */
    u16 h;    /* 0x06 */
    u8 p08[4];
    s8 adv;   /* 0x0C distance to the next character */
    u8 p0D[3];
} Glyph;

/* The font file (.cms) */
typedef struct FontHdr {
    u8 p00[0x8];
    u16 v08;      /* 0x08 v08 + v0A is the height of a line */
    u16 v0A;
    u16 v0C;      /* 0x0C width of a full-size character */
    u8 p0E[2];
    u16 v10;      /* 0x10 v08 + v0A, stored when the file is loaded */
    u16 v12;      /* 0x12 the same */
    u32 cellSize; /* 0x14 bytes of a picture */
    u8 p18[0x22 - 0x18];
    u16 glyphs;   /* 0x22 offset of the glyph table */
    u32 pixels;   /* 0x24 offset of the pictures */
} FontHdr;

typedef struct Font {
    int v0;       /* 0x00 not 0: the file is a heap block of the font, freed with it */
    FontHdr* hdr; /* 0x04 */
    int count;    /* 0x08 number of glyphs */
    Glyph* cur;   /* 0x0C the glyph found last */
} Font;

/* Record of an object with a destructor, for __register_global_object */
typedef struct DtorRecord {
    struct DtorRecord* next;
    void* dtor;
    void* object;
} DtorRecord;

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern DtorRecord lbl_803CD848;
extern Font lbl_803CD858;
extern Font* lbl_804CB598;
extern int lbl_804CA3B0;
#else
DtorRecord lbl_803CD848;   /* of the system font, registered by the static initialiser fn_80077F68 */
Font lbl_803CD858;         /* the system font */
Font* lbl_804CB598;        /* the current font, set with fn_80077DB0 */
int lbl_804CA3B0 = 0x8199; /* code shown for a character that the font does not have: a white star */
#endif
#ifdef __cplusplus
}
#endif

#endif
