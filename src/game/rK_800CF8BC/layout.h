#ifndef RK_800CF8BC_LAYOUT_H
#define RK_800CF8BC_LAYOUT_H

#include "game/rK_800CF8BC/types.h"

/* Layouts: screens and windows made of parts, from the data files (the ids are "RID_..."; in the game's own names a
 * layout is a "rect"). The process "E_Rect" shows one. All names but those of the processes are guesses.
 *
 * In the file a part is a record: a type, room for the size and the class table, then what belongs to the type.
 * fn_800D43B8 makes an object of it where it lies. The classes declare their methods inline, so that the compiler makes
 * the class tables there, in reverse order of these declarations (.data 0x80383E58-0x80383ED0; that of LayPart itself is
 * not in the DOL). The methods are defined under their symbols.txt names in fn_800D2690.cpp; its symbol map ties the names
 * of the classes to them. */

struct LayColor {
    u8 r, g, b, a;
};

struct LayRecord {
    u8 type; /* 0x00 */
    u8 size; /* 0x01 of the object, set by fn_800D43B8 */
    s16 z;   /* 0x02 */
};

class LayPart : public LayRecord { /* vptr at 0x04 */
public:
    virtual void load(int wide) = 0; /* 0x08 the layout opens; wide is Layout::wide */
    virtual void draw(int alpha);    /* 0x0C fn_800D4534: nothing */
    virtual void free();             /* 0x10 fn_800D4530: nothing */
};

/* Type 1: a picture of a texture file */
class LayPic : public LayPart {
public:
    char* path; /* 0x08 */
    void* tex;  /* 0x0C the loaded file */
    u8 flags;   /* 0x10 1, 4, 8, 0x10: ways to load it; 2: it has a palette; 0x80: it is loaded */
    u8 tlut;    /* 0x11 */
    u8 image;   /* 0x12 number of the picture in the file */
    u8 alpha;   /* 0x13 */
    s16 x0, y0, x1, y1; /* 0x14 place on the screen; x1 = x0: as wide as in the file, the same for y */
    u16 u0, v0, u1, v1; /* 0x1C place in the picture */

    virtual inline void load(int wide);  /* fn_800D28D8 */
    virtual inline void draw(int alpha); /* fn_800D29C8 */
    virtual inline void free();          /* fn_800D2980 */
};

/* Type 6: a picture with a colour in each corner */
class LayPicGrad : public LayPic {
public:
    LayColor c[4]; /* 0x24 */

    virtual inline void draw(int alpha); /* fn_800D2BD0 */
};

/* Type 3: a line of text */
class LayText : public LayPart {
public:
    char* msg; /* 0x08 id of the message */
    s16 x;     /* 0x0C */
    s16 y;     /* 0x0E */
    u8 b10;    /* 0x10 for fn_80080ABC */
    u8 b11;    /* 0x11 for fn_80080B70 */
    u8 color;  /* 0x12 number of a colour of fn_800CD204 */
    u8 pad13;
    s8 align;  /* 0x14 x is the left end (-1), the middle (0) or the right end (1) */

    virtual inline void load(int wide);  /* fn_800D452C: nothing */
    virtual inline void draw(int alpha); /* fn_800D2E48 */
};

/* Type 4: the places of the talking faces, which it puts into lbl_803E50F0 */
struct LayPlace {
    s16 x, y;
    u8 kind; /* 0, others are left out */
    u8 pad5;
    u8 flags; /* of the face */
    u8 pad7;
};
class LayPlaces : public LayPart {
public:
    s16 n;         /* 0x08 */
    LayPlace e[1]; /* 0x0A */

    virtual inline void load(int wide); /* fn_800D3008 */
};

/* Type 5: a rectangle with a colour in each corner */
class LayRect : public LayPart {
public:
    s16 x0, y0, x1, y1; /* 0x08 */
    LayColor c[4];      /* 0x10 */

    virtual inline void load(int wide);  /* fn_800D4528: nothing */
    virtual inline void draw(int alpha); /* fn_800D306C */
};

/* Type 7: a THP movie */
class LayMovie : public LayPart {
public:
    char* path; /* 0x08 */
    s16 x;      /* 0x0C */
    s16 y;      /* 0x0E */
    u32 flags;  /* 0x10 1: the whole file in memory, 2: starts again at the end */
    void* buf;  /* 0x14 work memory of the player */
    int w;      /* 0x18 THPVideoInfo */
    int h;      /* 0x1C */
    int videoType; /* 0x20 */

    virtual inline void load(int wide);  /* fn_800D2768 */
    virtual inline void draw(int alpha); /* fn_800D27E0 */
    virtual inline void free();          /* fn_800D2890 */
};

/* Type 2: the window of a conversation. Its class belongs to the talk window: TalkPart of rL_80133EB4/u_80148604.h, with
 * the table lbl_80386B50. */
struct LayTalk {
    LayRecord r;
    void* vt;
    u8 pad8[0x24 - 8];
    s16 z; /* 0x24 that of the layout */
    u8 pad26[0x30 - 0x26];
};

struct Layout {
    char* name;       /* 0x00 id */
    u8 n;             /* 0x04 number of parts */
    u8 mode;          /* 0x05 0: all parts at once; 1: one after the other; 2: the same, each fades into the next */
    u16 z;            /* 0x06 */
    f32 time;         /* 0x08 seconds for all parts, one after the other */
    u8 bright;        /* 0x0C 0 and 0xFF: as they are */
    u8 bD;            /* 0x0D for the caller (fn_800D3CF4) */
    u8 effect;        /* 0x0E behind the parts: 1 snow, 2 particles, 3 and 4 fog */
    u8 wide;          /* 0x0F bits 0-2: how it is fitted to a wide screen (fn_8007E84C); 0x80: a fence on both sides */
    u8 pad10[4];
    LayPart* parts[1]; /* 0x14 */
};

/* E_Rect */
struct LayProc {
    u8 proc[0x28];
    s16 sleep;   /* 0x28 frames that its script waits */
    u8 pad2A[6];
    Layout* l;   /* 0x30 */
    f32 frames;  /* 0x34 number of parts that come one after the other */
    f32 rate;    /* 0x38 how many of them in a frame */
    f32 cur;     /* 0x3C the current one */
    f32 x;       /* 0x40 */
    f32 y;       /* 0x44 */
    f32 z;       /* 0x48 */
    f32 w;       /* 0x4C half the size of the first picture: the point about which it is scaled and turned */
    f32 h;       /* 0x50 */
    f32 sx;      /* 0x54 */
    f32 sy;      /* 0x58 */
    f32 rot;     /* 0x5C */
    void* fence; /* 0x60 "/window/fence.tpl" */
    u8 alpha;    /* 0x64 */
    u8 bright;   /* 0x65 0x80: as they are */
};

#endif
