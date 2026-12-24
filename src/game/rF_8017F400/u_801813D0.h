/* The world map of the event scenes (process "E_GMapDisp", 0x801813D0..0x801846D0): the types, the variables, the table
 * of maps and the string pool that the per-function files of this original file share. The table and the variables are
 * defined in fn_801813D0.cpp, the process script in fn_80184398.cpp. Names are guesses. */
#ifndef RF_8017F400_U_801813D0_H
#define RF_8017F400_U_801813D0_H
#include "game/rF_8017F400/types.h"

extern "C" {

/* Pictures of the map, gmap/tpl/gmap_<name>.cms (fn_80183FE8) */
enum {
    GMAP_ZENTAI,     /* the whole continent */
    GMAP_DAYNE,      /* Daein */
    GMAP_CRIMEA,     /* Crimea */
    GMAP_TOKASAKUSEN /* the river crossing */
};

/* A map that the event scripts can open: record of lbl_80387D10 */
typedef struct GMapInfo {
    const char* id;   /* 0x0: its name in the scripts, "GID_<chapter>" */
    u16 map;          /* 0x4: GMAP_xxx */
    const char* mess; /* 0x8: message file mess/e_<mess>.m, or NULL */
    const char* rect; /* 0xC: file gmap/rect/<rect>.bin, or NULL */
} GMapInfo;

/* gmap/curve/linedefine<1..8>.bin: size of a kind of line. The two doubles are little-endian in the file; fn_80181470
 * swaps them in place the first time. */
typedef struct GMapLineDef {
    f64 width;   /* 0x00 */
    f64 length;  /* 0x08: of the texture along the line */
    u32 swapped; /* 0x10 */
} GMapLineDef;

/* gmap/curve/<name>.bin: a route */
typedef struct GMapCurveData {
    u8 pad0[4];
    char name[0x18]; /* 0x04 */
    s32 count;       /* 0x1C: length in steps */
    s32 keyCount;    /* 0x20 */
    s32 line;        /* 0x24: kind of line: index into lbl_8041C9D8 and tile of the texture */
    s32 color;       /* 0x28: colours of the line (fn_80182D24) */
    void* points;    /* 0x2C: the keys, fixed up to point at +0x30 */
} GMapCurveData;

/* A route on the map */
typedef struct GMapCurve {
    s16 growing;         /* 0x0: 1 = the line gets one step longer every frame */
    s16 unk2;            /* 0x2 */
    u16 flags;           /* 0x4: 1 = in use, 2 = visible, 4 = dark */
    u16 steps;           /* 0x6: how much of the line is drawn */
    s16 alpha;           /* 0x8: up to 0xAA */
    s16 bright;          /* 0xA: percent */
    GMapCurveData* data; /* 0xC */
} GMapCurve;

/* A mark on the map ("EID_POINT_APP") */
typedef struct GMapEntA {
    s8 state;   /* 0x0: 0 free, 1 fades in, 3 shown, 5 fades out */
    u8 alpha;   /* 0x1 */
    u8 pad2[2];
    void* proc; /* 0x4 */
} GMapEntA;

/* An effect on the map */
typedef struct GMapEntB {
    u8 unk0;     /* 0x0 */
    s8 state;    /* 0x1: 0 free, 1 shown, 2 fades out */
    u8 unk2;     /* 0x2 */
    u8 alpha;    /* 0x3 */
    u8 pad4[4];
    void* model; /* 0x8 */
} GMapEntB;

/* The name of a country on the map */
typedef struct GMapEntC {
    u8 flags;   /* 0x0: 1 = without its plate and text */
    s8 state;   /* 0x1: 0 off, 1 fades in, 2 shown, 3 fades out */
    s16 x;      /* 0x2 */
    s16 y;      /* 0x4 */
    s8 country; /* 0x6: 0..8, in the order of the names in fn_801820CC */
    u8 alpha;   /* 0x7 */
} GMapEntC;

/* The process that owns a map */
typedef struct GMapProc {
    u8 pad[0x30];
    u8 idx; /* 0x30: index into lbl_804CB908 */
} GMapProc;

typedef struct GMap {
    void* tpl;           /* 0x000: names of the countries and textures of the lines, gmap/tpl/gmap.tpl */
    void* tpl2;          /* 0x004: the picture, tplName */
    int unk8;            /* 0x008 */
    u8 idx;              /* 0x00C: index into lbl_804CB908 */
    u8 padD[3];
    f32 view[4];         /* 0x010: x, y, scale of x, scale of y */
    f32 width;           /* 0x020: size of the picture */
    f32 height;          /* 0x024 */
    u8 alpha;            /* 0x028 */
    u8 pad29[3];
    u32 unk2C;           /* 0x02C: how view moves (mode of fn_8017F68C) */
    GMapInfo* info;      /* 0x030 */
    GMapEntA a[20];      /* 0x034 */
    GMapEntB b[10];      /* 0x0D4 */
    GMapEntC c[9];       /* 0x14C */
    GMapCurve curves[8]; /* 0x194 */
    s16 fadeOn;          /* 0x214: the haze over the map */
    s16 fadeTimer;       /* 0x216 */
    s16 fadeDur;         /* 0x218 */
    s16 fadeAlpha;       /* 0x21A */
    void* proc21C;       /* 0x21C: "EID_GMAP_HAZE" */
    char tplName[0x20];  /* 0x220 */
    u32 timer;           /* 0x240: milliseconds, 0..2999 */
    f32 z;               /* 0x244 */
    GMapProc* proc;      /* 0x248 */
    s16 alphaTimer;      /* 0x24C */
    s16 alphaDur;        /* 0x24E */
    u8 alphaFrom;        /* 0x250 */
    u8 alphaTo;          /* 0x251 */
    s16 viewTimer;       /* 0x252 */
    s16 viewDur;         /* 0x254 */
    u8 pad256[2];
    f32 viewLerp[4][2];  /* 0x258: {from, to} */
} GMap;                  /* 0x278 */

extern GMapInfo lbl_80387D10[];      /* the maps; the last record is empty */
extern GMap* lbl_804CB908[2];        /* the open maps */
extern GMapLineDef* lbl_8041C9D8[8]; /* the kinds of line */

extern int fn_80290DDC(char* buf, const char* fmt, ...); /* sprintf */
extern int fn_80291188(const char* a, const char* b);    /* strcmp */
extern void* fn_8023F1A4(const char* path, int arg);     /* load file */
#if TARGET_PC
extern FE10_PROTO void fn_8023F1A8(ptr32<const void>);   /* free file */
#else
extern void fn_8023F1A8(void* file);                     /* free file */
#endif

/* The string pool of the original file, lbl_8036BA4C, in the order in which its functions first use the strings.
 * GMapStringPool is scaffolding: it gives each string its pool offset in every file that includes this header and is
 * not game code (dead-stripped at link time). */
#if !TARGET_PC
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
void GMapStringPool(const char** p) {
    p[0] = "gmap/tpl/gmap.tpl";                /* 0x000 */
    p[1] = "gmap/tpl/gmap_w.tpl";              /* 0x012 */
    p[2] = "mess/e_%s.m";                      /* 0x026 */
    p[3] = "GID_0105";                         /* 0x032 */
    p[4] = "gmap/rect/%s_w.bin";               /* 0x03B */
    p[5] = "gmap/rect/%s.bin";                 /* 0x04E */
    p[6] = "gmap/curve/linedefine%d.bin";      /* 0x05F */
    p[7] = "gmap/curve/%s.bin";                /* 0x07B */
    p[8] = "EID_POINT_APP";                    /* 0x08D */
    p[9] = "gmap/tpl/gmap_zentai.cms";         /* 0x09B */
    p[10] = "gmap/tpl/gmap_zentai_w.cms";      /* 0x0B4 */
    p[11] = "EID_GMAP_HAZE";                   /* 0x0CF */
    p[12] = "gmap/tpl/gmap_dayne.cms";         /* 0x0DD */
    p[13] = "gmap/tpl/gmap_dayne_w.cms";       /* 0x0F5 */
    p[14] = "EID_GMAP_HAZE_RU";                /* 0x10F */
    p[15] = "gmap/tpl/gmap_crimea.cms";        /* 0x120 */
    p[16] = "gmap/tpl/gmap_crimea_w.cms";      /* 0x139 */
    p[17] = "EID_GMAP_HAZE_LU";                /* 0x154 */
    p[18] = "gmap/tpl/gmap_tokasakusen.cms";   /* 0x165 */
    p[19] = "gmap/tpl/gmap_tokasakusen_w.cms"; /* 0x183 */
    p[20] = "";                                /* 0x1A3 */
}
#pragma pop
#endif

}

#endif
