/* The window graphics (original file 0x801D5DC4..0x801DD7D4): the sprite sheets window/base*.cms and their companions
 * (loaded by fn_801D5DFC, released by fn_801D607C), the functions that draw one sprite (fn_801D60D0..fn_801D6F1C) and the
 * frames, plates and bars built from them.
 *
 * Shared by the per-function files of this original file, C and C++: its types, its variables (.bss from 0x8041EF60 and
 * .sbss from 0x804CBA88; the order of the definitions is their order in memory, and the statics of fn_801D7574 follow in
 * both) and its tables of file names (.data 0x8038C1F0..0x8038C260, the names in .rodata from 0x8036EAE8). It defines
 * data, so only files whose functions are all in this unit include it. Names are guesses. */
#ifndef RR_U_801D5DC4_H
#define RR_U_801D5DC4_H

#ifdef __cplusplus
#include "game/rR_80175E5C/types.h"
#else /* a C file includes game/auto/m2c_prelude.h first; Rect, RW and RH as in types.h */
typedef struct Rect {
    s16 x0, y0, x1, y1;
} Rect;
#define RW(r) ((s16)((r).x1 - (r).x0))
#define RH(r) ((s16)((r).y1 - (r).y0))
#endif

/* A texture and a palette as the graphics library keeps them (fn_80006A64 and fn_80006B84 make them from a sheet). */
typedef struct GXTexObj {
    u32 data[8];
} GXTexObj;
typedef struct GXTlutObj {
    u32 data[3];
} GXTlutObj;

#if TARGET_PC /* the port takes the data objects from the dtk split */
#define U801D5DC4_DATA extern
#else
#define U801D5DC4_DATA
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The sprite that is being drawn. */
U801D5DC4_DATA GXTexObj lbl_8041EF60;
U801D5DC4_DATA GXTlutObj lbl_8041EF80;

/* The rectangle of each sprite in its texture, filled in by the static initialiser fn_801DCE18. The number is that of the
 * sprite in the sheet; "-": no function of this file draws it. */
U801D5DC4_DATA Rect lbl_804CBA88; /* 0x00 */
U801D5DC4_DATA Rect lbl_804CBA90; /* 0x01..0x05: the window of fn_801D7014, its corner */
U801D5DC4_DATA Rect lbl_804CBA98; /* 0x02 side */
U801D5DC4_DATA Rect lbl_804CBAA0; /* 0x03 top and bottom */
U801D5DC4_DATA Rect lbl_804CBAA8; /* 0x04 inside, middle */
U801D5DC4_DATA Rect lbl_804CBAB0; /* 0x05 inside, top and bottom */
U801D5DC4_DATA Rect lbl_804CBAB8; /* 0x04 inside, corner */
U801D5DC4_DATA Rect lbl_804CBAC0; /* 0x06 */
U801D5DC4_DATA Rect lbl_804CBAC8; /* 0x07 */
U801D5DC4_DATA Rect lbl_804CBAD0; /* 0x08 */
U801D5DC4_DATA Rect lbl_804CBAD8; /* 0x09 */
U801D5DC4_DATA Rect lbl_804CBAE0; /* 0x0A frame of an icon */
U801D5DC4_DATA Rect lbl_804CBAE8; /* the icon itself (fn_801D820C) */
U801D5DC4_DATA Rect lbl_804CBAF0; /* 0x19 */
U801D5DC4_DATA Rect lbl_804CBAF8; /* 0x1A */
U801D5DC4_DATA Rect lbl_804CBB00; /* 0x1B */
U801D5DC4_DATA Rect lbl_804CBB08; /* 0x1C */
U801D5DC4_DATA Rect lbl_804CBB10; /* 0x1D */
U801D5DC4_DATA Rect lbl_804CBB18; /* 0x1E */
U801D5DC4_DATA Rect lbl_804CBB20; /* 0x1F */
U801D5DC4_DATA Rect lbl_804CBB28; /* 0x20 */
U801D5DC4_DATA Rect lbl_804CBB30; /* - */
U801D5DC4_DATA Rect lbl_804CBB38; /* 0x21 */
U801D5DC4_DATA Rect lbl_804CBB40; /* 0x22 */
U801D5DC4_DATA Rect lbl_804CBB48; /* - */
U801D5DC4_DATA Rect lbl_804CBB50; /* 0x24 */
U801D5DC4_DATA Rect lbl_804CBB58; /* 0x25 */
U801D5DC4_DATA Rect lbl_804CBB60; /* 0x26 */
U801D5DC4_DATA Rect lbl_804CBB68; /* 0x27 */
U801D5DC4_DATA Rect lbl_804CBB70; /* 0x28 */
U801D5DC4_DATA Rect lbl_804CBB78; /* 0x29 */
U801D5DC4_DATA Rect lbl_804CBB80; /* 0x2A */
U801D5DC4_DATA Rect lbl_804CBB88; /* 0x2B */
U801D5DC4_DATA Rect lbl_804CBB90; /* 0x2C */
U801D5DC4_DATA Rect lbl_804CBB98; /* 0x2D */
U801D5DC4_DATA Rect lbl_804CBBA0; /* 0x2E */
U801D5DC4_DATA Rect lbl_804CBBA8; /* 0x2F */
U801D5DC4_DATA Rect lbl_804CBBB0; /* 0x30 */
U801D5DC4_DATA Rect lbl_804CBBB8; /* 0x31 */
U801D5DC4_DATA Rect lbl_804CBBC0; /* - */
U801D5DC4_DATA Rect lbl_804CBBC8; /* 0x33 */
U801D5DC4_DATA Rect lbl_804CBBD0; /* 0x34 */
U801D5DC4_DATA Rect lbl_804CBBD8; /* 0x35 */
U801D5DC4_DATA Rect lbl_804CBBE0; /* 0x36 */
U801D5DC4_DATA Rect lbl_804CBBE8; /* 0x37 */
U801D5DC4_DATA Rect lbl_804CBBF0; /* 0x38 */
U801D5DC4_DATA Rect lbl_804CBBF8; /* 0x39 */
U801D5DC4_DATA Rect lbl_804CBC00; /* 0x3A */
U801D5DC4_DATA Rect lbl_804CBC08; /* - */
U801D5DC4_DATA Rect lbl_804CBC10; /* - */
U801D5DC4_DATA Rect lbl_804CBC18; /* - */
U801D5DC4_DATA Rect lbl_804CBC20; /* 0x3E */
U801D5DC4_DATA Rect lbl_804CBC28; /* 0x3F */
U801D5DC4_DATA Rect lbl_804CBC30; /* 0x40 */
U801D5DC4_DATA Rect lbl_804CBC38; /* 0x41 */
U801D5DC4_DATA Rect lbl_804CBC40; /* 0x42 (symbols.txt has a label for each of its fields) */
U801D5DC4_DATA Rect lbl_804CBC48; /* 0x43..0x4A: the bar of fn_801DB3F4 */
U801D5DC4_DATA Rect lbl_804CBC50; /* 0x44 */
U801D5DC4_DATA Rect lbl_804CBC58; /* 0x45 */
U801D5DC4_DATA Rect lbl_804CBC60; /* 0x46 */
U801D5DC4_DATA Rect lbl_804CBC68; /* 0x47 */
U801D5DC4_DATA Rect lbl_804CBC70; /* 0x48 */
U801D5DC4_DATA Rect lbl_804CBC78; /* 0x49 */
U801D5DC4_DATA Rect lbl_804CBC80; /* 0x4A */
U801D5DC4_DATA Rect lbl_804CBC88; /* 0x4B */
U801D5DC4_DATA Rect lbl_804CBC90; /* 0x4C */
U801D5DC4_DATA Rect lbl_804CBC98; /* 0x4D */
U801D5DC4_DATA Rect lbl_804CBCA0; /* 0x4E */
U801D5DC4_DATA Rect lbl_804CBCA8; /* 0x4F */
U801D5DC4_DATA Rect lbl_804CBCB0; /* 0x50 */
U801D5DC4_DATA Rect lbl_804CBCB8; /* 0x51..0x5C */
U801D5DC4_DATA Rect lbl_804CBCC0; /* 0x5D */
U801D5DC4_DATA Rect lbl_804CBCC8; /* 0x5E */
U801D5DC4_DATA Rect lbl_804CBCD0; /* 0x62 */
U801D5DC4_DATA Rect lbl_804CBCD8; /* 0x5F..0x61: the frame of a chosen entry (fn_801D9E24), its corner */
U801D5DC4_DATA Rect lbl_804CBCE0; /* 0x60 top and bottom */
U801D5DC4_DATA Rect lbl_804CBCE8; /* 0x61 side */
U801D5DC4_DATA Rect lbl_804CBCF0; /* - */
U801D5DC4_DATA Rect lbl_804CBCF8; /* - */
U801D5DC4_DATA Rect lbl_804CBD00; /* 0x6E..0x71: the window of fn_801DB770, its corner */
U801D5DC4_DATA Rect lbl_804CBD08; /* 0x6F top and bottom */
U801D5DC4_DATA Rect lbl_804CBD10; /* 0x70 side */
U801D5DC4_DATA Rect lbl_804CBD18; /* 0x71 inside */
U801D5DC4_DATA Rect lbl_804CBD20; /* 0x72 */
U801D5DC4_DATA Rect lbl_804CBD28; /* 0x73 */
U801D5DC4_DATA Rect lbl_804CBD30; /* 0x74..0x76: the frame of fn_801DBDF0, its corner */
U801D5DC4_DATA Rect lbl_804CBD38; /* 0x75 top and bottom */
U801D5DC4_DATA Rect lbl_804CBD40; /* 0x76 side */
U801D5DC4_DATA Rect lbl_804CBD48; /* - */
U801D5DC4_DATA Rect lbl_804CBD50; /* 0x78..0x7B: the inner window of fn_801DAEF4 and fn_801DC2B0, its corner */
U801D5DC4_DATA Rect lbl_804CBD58; /* 0x79 top and bottom */
U801D5DC4_DATA Rect lbl_804CBD60; /* 0x7A side */
U801D5DC4_DATA Rect lbl_804CBD68; /* 0x7B inside */
U801D5DC4_DATA Rect lbl_804CBD70; /* 0x7E */
U801D5DC4_DATA Rect lbl_804CBD78; /* 0x7F, 0x80: the frame of fn_801DAEF4, fn_801DC2B0 and fn_801DC7B0, top and bottom */
U801D5DC4_DATA Rect lbl_804CBD80; /* 0x80 side */
U801D5DC4_DATA Rect lbl_804CBD88; /* 0x81..0x84: the shadow of fn_801DBA68, its corner */
U801D5DC4_DATA Rect lbl_804CBD90; /* 0x82 top and bottom */
U801D5DC4_DATA Rect lbl_804CBD98; /* 0x83 side */
U801D5DC4_DATA Rect lbl_804CBDA0; /* 0x84 inside */
U801D5DC4_DATA Rect lbl_804CBDA8; /* 0x85 */
U801D5DC4_DATA Rect lbl_804CBDB0; /* 0x86 */
U801D5DC4_DATA Rect lbl_804CBDB8; /* 0x87 */
U801D5DC4_DATA Rect lbl_804CBDC0; /* 0x88 */
U801D5DC4_DATA Rect lbl_804CBDC8; /* 0x89 */
U801D5DC4_DATA Rect lbl_804CBDD0; /* - */
U801D5DC4_DATA Rect lbl_804CBDD8; /* the scroll bar of fn_801D7D38, sheet lbl_804CBE08: 0 end of the handle */
U801D5DC4_DATA Rect lbl_804CBDE0; /* 1 middle of the handle */
U801D5DC4_DATA Rect lbl_804CBDE8; /* 2 end of the bar */
U801D5DC4_DATA Rect lbl_804CBDF0; /* 3 middle of the bar */

/* The sheets, and how many processes use them. */
U801D5DC4_DATA void* lbl_804CBDF8; /* window/base*.cms, by language and screen width */
U801D5DC4_DATA void* lbl_804CBDFC; /* window/base_card.tpl */
U801D5DC4_DATA void* lbl_804CBE00; /* window/talk.tpl */
U801D5DC4_DATA void* lbl_804CBE04; /* window/base_talk*.tpl, by language */
U801D5DC4_DATA void* lbl_804CBE08; /* window/scrollbar.cms */
U801D5DC4_DATA int lbl_804CBE0C;

/* What fn_8024BC94 returns. The language is an index into the tables below: Japanese, English, German, French, Spanish,
 * Italian and English once more. It starts as 1 in this version (fn_80244D88); fn_80245A74 reads it from saved data. */
typedef struct SysInfo {
    u8 pad0[0x1BC8];
    u8 lang; /* read as an s8 */
} SysInfo;
SysInfo* fn_8024BC94(void);

/* The files that differ by language. */
#if TARGET_PC
extern const char* lbl_8038C1F0[7][2];
extern const char* lbl_8038C228[7];
extern const char* lbl_8038C244[7];
#else
#pragma push
#pragma pool_strings off /* each name is an object of its own (.rodata 0x8036EAE8..0x8036ECF8) */
#pragma readonly_strings on
/* The window sheet lbl_804CBDF8, for a normal and for a wide screen (fn_801D09F0). */
const char* lbl_8038C1F0[7][2] = {
    { "window/base.cms", "window/base.cms" },
    { "window/base_en.cms", "window/base_en_w.cms" },
    { "window/base_de.cms", "window/base_de_w.cms" },
    { "window/base_fr.cms", "window/base_fr_w.cms" },
    { "window/base_es.cms", "window/base_es_w.cms" },
    { "window/base_it.cms", "window/base_it_w.cms" },
    { "window/base_en.cms", "window/base_en_w.cms" },
};
/* The sheet lbl_804CBE04. */
const char* lbl_8038C228[7] = {
    "window/base_talk.tpl",
    "window/base_talk_en.tpl",
    "window/base_talk_de.tpl",
    "window/base_talk_fr.tpl",
    "window/base_talk_es.tpl",
    "window/base_talk_it.tpl",
    "window/base_talk_en.tpl",
};
/* The table of rectangles that fn_801D5DC4 names. */
const char* lbl_8038C244[7] = {
    "window/RectBase.bin",
    "window/RectBase_en.bin",
    "window/RectBase_de.bin",
    "window/RectBase_fr.bin",
    "window/RectBase_es.bin",
    "window/RectBase_it.bin",
    "window/RectBase_en.bin",
};
#pragma pop
#endif

#ifdef __cplusplus
}
#endif

/* Makes sprite i of the window sheet (SPR) or of the scroll bar's (SPRB) the current one. (The name in parentheses: the
 * files declare the function themselves too, and a lookup by argument type would find two of it when they are joined.) */
#define SPR(i) (fn_80006A64)(lbl_804CBDF8, &lbl_8041EF60, i)
#define SPRB(i) (fn_80006A64)(lbl_804CBE08, &lbl_8041EF60, i)

#endif
