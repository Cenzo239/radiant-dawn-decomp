#ifndef RL_U_80134140_H
#define RL_U_80134140_H
/* The data the files of link unit 80133EB4-8013BC74 (the map model and its display settings) share, each section in
 * DOL order: the string pool, the constant vectors and the variables. It defines the data, so only files whose
 * functions are all in that unit include it. Names are guesses. */
#include "game/rL_80133EB4/types.h"

struct MapModel; /* map3d.h */

struct Color { u8 r, g, b, a; };

/* The strings of the code, which the compiler pools into one object (.rodata lbl_803694D4, 0x1D5 bytes). Use the
 * macros, so that the pool belongs to the source like in the original. The names in Shift-JIS are map data keywords. */
#pragma pool_strings on
#pragma readonly_strings on

/* Weather names (fn_80134624), in the order of the weather numbers. */
#define STR_CLEAR "\x90\xb0\x82\xea"                      /* 0x000 clear */
#define STR_CLOUDY "\x93\xdc\x82\xe8"                     /* 0x005 cloudy */
#define STR_CLOUDY_LOW "\x93\xdc\x82\xe8(\x92\xe1)"       /* 0x00A cloudy (low) */
#define STR_CLOUDY_CLEAR "\x93\xdc\x82\xe8(\x90\xb0)"     /* 0x013 cloudy (clear) */
#define STR_RAIN "\x89J"                                  /* 0x01C rain */
#define STR_LIGHT_RAIN "\x8f\xac\x89J"                    /* 0x01F light rain */
#define STR_HEAVY_RAIN "\x8d\x8b\x89J"                    /* 0x024 heavy rain */
#define STR_SNOW "\x90\xe1"                               /* 0x029 snow */
#define STR_LIGHT_SNOW "\x8f\xac\x90\xe1"                 /* 0x02C light snow */
#define STR_BLIZZARD "\x90\x81\x90\xe1"                   /* 0x031 blizzard */
#define STR_DESERT "\x8d\xbb\x94\x99"                     /* 0x036 desert */
#define STR_SANDSTORM "\x8d\xbb\x97\x92"                  /* 0x03B sandstorm */
#define STR_HOT_SAND "\x94M\x8d\xbb"                      /* 0x040 hot sand */
#define STR_STORM "\x97\x92"                              /* 0x045 storm */
#define STR_WAVES "\x94g"                                 /* 0x048 waves */
#define STR_MIST "\x96\xb6"                               /* 0x04B fog */
#define STR_NIGHT "\x96\xe9"                              /* 0x04E night */
#define STR_SUNSET "\x97[\x93\xfa"                        /* 0x051 evening sun */
#define STR_SUNRISE "\x92\xa9\x93\xfa"                    /* 0x056 morning sun */
#define STR_SPARKS "\x89\xce\x82\xcc\x95\xb2"             /* 0x05B sparks */
#define STR_LAVA "\x97n\x8a\xe2"                          /* 0x062 lava */
#define STR_INDOORS "\x8e\xba\x93\xe0"                    /* 0x067 indoors */
#define STR_NO_WEATHER "\x82\xc8\x82\xb5"                 /* 0x06C none */

/* Names of the fog of war modes (lbl_804CB830), of a function like fn_80134624 that the link dropped. */
#define STR_FOW_BLACK "\x8d\xf5\x93G\x81" "F\x8d\x95"         /* 0x071 "search: black" */
#define STR_FOW_WHITE "\x8d\xf5\x93G\x81" "F\x94\x92"         /* 0x07A "search: white" */
#define STR_FOW_EDGE "\x8d\xf5\x93G\x81" "F\x8aO\x8e\xfc"     /* 0x083 "search: outer edge" */
#define STR_FOW_NONE "\x8d\xf5\x93G\x81" "F\x82\xc8\x82\xb5"  /* 0x08E "search: none" */

/* Files of a map (the %s is its name, or its directory). */
#define STR_MAPDESC "%s:mapdesc"         /* 0x099 */
#define STR_MAPINST "%s:mapinst"         /* 0x0A4 */
#define STR_MAPDATA "%s:mapdata"         /* 0x0AF */
#define STR_MAPLIGHT "%s:maplight"       /* 0x0BA */
#define STR_MAPFOG "%s:mapfog"           /* 0x0C6 */
#define STR_MAPSHADER "%s:mapshader"     /* 0x0D0 */
#define STR_MAPLINK "%s:maplink"         /* 0x0DD */
#define STR_MAPLINK_AT "%s:maplinkAt"    /* 0x0E8 */
#define STR_MAPLINK_ABS "%s:maplinkAbs"  /* 0x0F5 */
#define STR_NO_NAME ""                   /* 0x103: name of the allocations */
#define STR_UNIQUEPANEL "%s:uniquepanel" /* 0x104 */
#define STR_PANELINDEX "%s:panelindex"   /* 0x113 */
#define STR_BASEPANEL "%s:basepanel"     /* 0x121 */
#define STR_BASEINDEX "%s:baseindex"     /* 0x12E */
#define STR_ROOFPANEL "%s:roofpanel"     /* 0x13B */
#define STR_ROOFINDEX "%s:roofindex"     /* 0x148 */
#define STR_ZMAP_DIR "zmap/"             /* 0x155: battle maps */
#define STR_ZMAP_FILE "map"              /* 0x15B */
#define STR_ZBG_DIR "zbg/"               /* 0x15F: backgrounds */
#define STR_ZBG_FILE "bf"                /* 0x164 */
#define STR_MODEL_DIR "%s%s/"            /* 0x167 */
#define STR_CMP ".cmp"                   /* 0x16D */
#define STR_PAK ".pak"                   /* 0x172 */
#define STR_MAP_BIN "map.bin"            /* 0x177 */
#define STR_COMMON_CMP "zmap/common.cmp" /* 0x17F */
#define STR_COMMON_TPL "zmap/common.tpl" /* 0x18F */

/* Sound tables and their keys. */
#define STR_SND_ENV_DATA "SND_ENV_DATA"         /* 0x19F */
#define STR_SFX_ENV_FIRE "SFX_ENV_FIRE_"        /* 0x1AC */
#define STR_SND_MAP_DATA "SND_MAP_DATA"         /* 0x1BA */
#define STR_SND_MAP "\x83}\x83" "b\x83v"        /* 0x1C7 "map" */
#define STR_SND_BATTLE "\x83o\x83g\x83\x8b"     /* 0x1CE "battle" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
extern "C" void MapModelStrPool(const char** p) {
    p[0] = STR_CLEAR;
    p[1] = STR_CLOUDY;
    p[2] = STR_CLOUDY_LOW;
    p[3] = STR_CLOUDY_CLEAR;
    p[4] = STR_RAIN;
    p[5] = STR_LIGHT_RAIN;
    p[6] = STR_HEAVY_RAIN;
    p[7] = STR_SNOW;
    p[8] = STR_LIGHT_SNOW;
    p[9] = STR_BLIZZARD;
    p[10] = STR_DESERT;
    p[11] = STR_SANDSTORM;
    p[12] = STR_HOT_SAND;
    p[13] = STR_STORM;
    p[14] = STR_WAVES;
    p[15] = STR_MIST;
    p[16] = STR_NIGHT;
    p[17] = STR_SUNSET;
    p[18] = STR_SUNRISE;
    p[19] = STR_SPARKS;
    p[20] = STR_LAVA;
    p[21] = STR_INDOORS;
    p[22] = STR_NO_WEATHER;
    p[23] = STR_FOW_BLACK;
    p[24] = STR_FOW_WHITE;
    p[25] = STR_FOW_EDGE;
    p[26] = STR_FOW_NONE;
    p[27] = STR_MAPDESC;
    p[28] = STR_MAPINST;
    p[29] = STR_MAPDATA;
    p[30] = STR_MAPLIGHT;
    p[31] = STR_MAPFOG;
    p[32] = STR_MAPSHADER;
    p[33] = STR_MAPLINK;
    p[34] = STR_MAPLINK_AT;
    p[35] = STR_MAPLINK_ABS;
    p[36] = STR_NO_NAME;
    p[37] = STR_UNIQUEPANEL;
    p[38] = STR_PANELINDEX;
    p[39] = STR_BASEPANEL;
    p[40] = STR_BASEINDEX;
    p[41] = STR_ROOFPANEL;
    p[42] = STR_ROOFINDEX;
    p[43] = STR_ZMAP_DIR;
    p[44] = STR_ZMAP_FILE;
    p[45] = STR_ZBG_DIR;
    p[46] = STR_ZBG_FILE;
    p[47] = STR_MODEL_DIR;
    p[48] = STR_CMP;
    p[49] = STR_PAK;
    p[50] = STR_MAP_BIN;
    p[51] = STR_COMMON_CMP;
    p[52] = STR_COMMON_TPL;
    p[53] = STR_SND_ENV_DATA;
    p[54] = STR_SFX_ENV_FIRE;
    p[55] = STR_SND_MAP_DATA;
    p[56] = STR_SND_MAP;
    p[57] = STR_SND_BATTLE;
}
#endif

/* The constant vectors, .rodata 0x80369450-0x803694C8. */

/* Empty bounds: the minimum starts at the top, the maximum at the bottom (fn_80133EB4, fn_8013826C). */
extern "C" {
extern Vec lbl_80369450;
extern Vec lbl_8036945C;
#if !TARGET_PC /* the port takes the data objects from the dtk split */
__declspec(section ".rodata") Vec lbl_80369450 = {10000.0f, 10000.0f, 10000.0f};
__declspec(section ".rodata") Vec lbl_8036945C = {-10000.0f, -10000.0f, -10000.0f};
#endif
}

/* fn_80134F90: the middle of the screen and the whole screen (minimum, maximum). */
static const Vec sMidMin = {-0.25f, -0.25f, 0.0f};
static const Vec sMidMax = {0.25f, 0.25f, 0.0f};
static const Vec sScreenMin = {-1.0f, -1.0f, 0.0f};
static const Vec sScreenMax = {1.0f, 1.0f, 0.0f};

/* fn_80137BC8: the tile edges that leave two opposite corners (z is filled in there). */
static const Vec sEdgeRight = {1.0f, 0.0f, 0.0f};
static const Vec sEdgeUp = {0.0f, 1.0f, 0.0f};
static const Vec sEdgeLeft = {-1.0f, 0.0f, 0.0f};
static const Vec sEdgeDown = {0.0f, -1.0f, 0.0f};

/* The map seen from above, drawn into a texture (created by fn_80138A78). */
struct MiniMap {
    f32 x, y;           /* 0x00: centre, in tiles */
    f32 w, h;           /* 0x08: size, in tiles */
    f32 texW, texH;     /* 0x10: size of the texture */
    u8 pad18[4];
    void* tex;          /* 0x1C */
};

/* The variables, .sbss 0x804CB830-0x804CB868 and .bss 0x80413BE8-0x80413C48. fn_80134814 sets the display settings to
 * their defaults, fn_8013498C and fn_80134B80 save and load them. */
extern "C" {
extern u8 lbl_804CB830;         /* fog of war mode: 1 black, 2 white, 3 only the outer edge, 0 none */
extern u8 lbl_804CB834[4];      /* [0]: weather, a number for fn_80134624 */
extern u8 lbl_804CB838;         /* flags, most of them for the map camera */
extern u8 lbl_804CB839;         /* fog type */
extern s8 lbl_804CB83A;         /* fog start */
extern s8 lbl_804CB83B;         /* fog end */
extern Color lbl_804CB83C;      /* fog colour */
extern s16 lbl_804CB840;        /* light direction x, y, z */
extern s16 lbl_804CB842;
extern s16 lbl_804CB844;
extern s8 lbl_804CB846;         /* id of the saved camera node, -1 for none */
extern s16 lbl_804CB848;        /* its x, y, in 1/64 */
extern s16 lbl_804CB84A;
extern u8 lbl_804CB84C;         /* wrapped scrolling on */
extern s8 lbl_804CB84D;         /* map origin x, y */
extern s8 lbl_804CB84E;
extern s8 lbl_804CB84F;         /* scrolling step x, y */
extern s8 lbl_804CB850;
extern u8 lbl_804CB851;         /* length and frame counter of the step */
extern u8 lbl_804CB852;
extern f32 lbl_804CB854;        /* map origin x, y as a part of the map size (fn_8013531C) */
extern f32 lbl_804CB858;
extern MiniMap* lbl_804CB85C;   /* the minimap */
extern MapModel* lbl_804CB860;  /* the map model */
extern Color lbl_80413BE8[4];   /* direct light colours */
extern Color lbl_80413BF8[4];   /* ambient light colours */
extern u8 lbl_80413C08[0x40];   /* the settings saved by fn_80134DB0 */

#if !TARGET_PC /* the port takes the data objects from the dtk split */
u8 lbl_804CB830;
u8 lbl_804CB834[4];
u8 lbl_804CB838;
u8 lbl_804CB839;
s8 lbl_804CB83A;
s8 lbl_804CB83B;
Color lbl_804CB83C;
s16 lbl_804CB840;
s16 lbl_804CB842;
s16 lbl_804CB844;
s8 lbl_804CB846;
s16 lbl_804CB848;
s16 lbl_804CB84A;
u8 lbl_804CB84C;
s8 lbl_804CB84D;
s8 lbl_804CB84E;
s8 lbl_804CB84F;
s8 lbl_804CB850;
u8 lbl_804CB851;
u8 lbl_804CB852;
f32 lbl_804CB854;
f32 lbl_804CB858;
MiniMap* lbl_804CB85C;
MapModel* lbl_804CB860;
Color lbl_80413BE8[4];
Color lbl_80413BF8[4];
u8 lbl_80413C08[0x40];
#endif
}

#endif
