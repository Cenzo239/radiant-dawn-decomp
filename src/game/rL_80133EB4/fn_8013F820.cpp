/* The route the player draws for the chosen unit, an arrow over the map, and the marks on the tiles two armies were
 * ordered to go to (the whole original file, 8013F820-80140BA4; names guessed). */
#include "game/rL_80133EB4/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on

/* The tiles of a route, from the unit's to the one of the cursor. Directions are 1 left, 2 right, 4 down, 8 up; 0x40
 * closes a list of them. */
struct Route {
    s8 x[0x40];     /* 0x00 */
    s8 y[0x40];     /* 0x40 */
    s8 move[0x40];  /* 0x80: movement left on the tile */
    s8 shape[0x40]; /* 0xC0: which of the 21 pictures of the arrow: 0-3 straight, 4-7 start, 8-11 head (each of them
                       down, left, right, up), 12-19 turns, 20 a route of one tile */
    s8 last;        /* 0x100: index of the last tile */
};

/* The map (struct Map of rH_80112B48/map.h). */
struct Map {
    s32 w;
    s32 h;
    u8 pad8[0x710E - 8];
    s16 cost[0x1000];  /* 0x710E: movement cost from the unit's tile, negative out of reach */
    u8 pad910E[0x918E - 0x910E];
    s16 cost2[0x1000]; /* 0x918E: the same from the end of the route */
    u8 padB18E[0x15190 - 0xB18E];
};

/* A model process started by name (struct ModelProc of rK_800CF8BC/fn_800E1E00.cpp). */
struct EffectData {
    u8 pad0[0x18];
    u32 flags; /* 0x18: 0x10 hidden */
};
struct Effect {
    u8 pad0[0x30];
    EffectData* d; /* 0x30 */
};

/* The units of an army. */
struct Army {
    void* first;
    void* last;
    u32 x8;
};

/* The order an army has (SideMark of rC2_8005259C/decls.h). */
struct Order {
    void* unit; /* 0x0 */
    u8 command; /* 0x4: 3 = go to the tile */
    u8 side;    /* 0x5 */
    s8 x, y;    /* 0x6 */
};

extern "C" {

extern Map lbl_803EC898;
extern u8 lbl_803CAB38[];   /* the state of the map */
extern void* lbl_804CB580;  /* window/route.tpl; picture 0 is the arrow */
extern Army* lbl_804CB814;

extern Route lbl_80413C48;   /* the route of the chosen unit */
extern Effect* lbl_804CB868; /* the marks: army 0 */
extern Effect* lbl_804CB86C; /* army 3 */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
Route lbl_80413C48;
Effect* lbl_804CB868;
Effect* lbl_804CB86C;
#endif

extern s16 fn_80115CD8(void*, int x, int y);                  /* movement cost of a tile */
extern int fn_80116DB8(void*, int x0, int y0, int x1, int y1); /* can a unit step from one tile to the other? */
extern void fn_80114888(void*, int grid);                     /* the grid the next functions use: 6 cost, 7 cost2 */
extern void fn_80115764(void*, int x, int y, u16 move);       /* fill it from a tile */
extern u8* fn_80116658(void*, int x, int y);                  /* directions from that tile to another one */
extern u8 fn_801147E4(void*, int x, int y);                   /* is the tile flat? */
extern f32 fn_80113F00(void*, f32 x, f32 y);                  /* height of a point */
extern f32 fn_80114728(void*, int x, int y);                  /* height of the middle of a tile */
extern f32 fn_801146A8(void*, int x, int y, int corner);      /* height of a corner */
extern int fn_80060780(void*);                                /* have the armies orders in this chapter? */
extern Order* fn_80062A9C(void*, int army);
extern int fn_8010E2F4(Army*);                                /* number of units */
extern void fn_80010788(int layer, int priority, void* draw, void* arg); /* queue a draw function */
extern void fn_80081A90(void* proc);                          /* end a process */
extern Effect* fn_800E4060(const char* name, void* parent);
extern void fn_800E48AC(Effect*, f32 x, f32 y, f32 z);
extern void fn_80006A64(void* tpl, void* tex, int i);

/* GX, most of it through the wrappers of rA_800068A0/fn_80021754.c */
extern void fn_803031CC(void);                                   /* GXClearVtxDesc */
extern void fn_80302B80(int attr, int type);                     /* GXSetVtxDesc */
extern void fn_80303200(int fmt, int attr, int cnt, int type, int frac); /* GXSetVtxAttrFmt */
extern void fn_80304314(int prim, int fmt, int n);               /* GXBegin */
extern void fn_80307E48(void* mtx, int id);                      /* GXLoadPosMtxImm */
extern void fn_80307F10(void* mtx, int id, int type);            /* GXLoadTexMtxImm */
extern void fn_80312378(void*, void*, void*);                    /* PSMTXConcat */
extern void fn_803128AC(void*, f32, f32, f32);                   /* PSMTXTrans */
extern void fn_8031292C(void*, f32, f32, f32);                   /* PSMTXScale */
extern void* fn_8000FB88(void);                                  /* view matrix */
extern void fn_80011838(int);                                    /* with -1: apply the drawing mode again */
extern void fn_80021784(int);
extern void fn_80021A08(int, int, int, int, int, int, int);
extern void fn_80021B2C(int);
extern void fn_80021B68(int);
extern void fn_80021BA4(int, int, int, int);
extern void fn_80021BF4(int);
extern void fn_80021C34(int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021EF8(int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_80022254(void* tex, int map);

static inline u8 Dir(s8 x0, s8 y0, s8 x1, s8 y1) {
    if (x0 < x1) return 2;
    if (x0 > x1) return 1;
    if (y0 < y1) return 4;
    if (y0 > y1) return 8;
    return 0x40;
}

/* Adds a tile to the end of the route and chooses all the pictures again. */
void fn_8013F820(Route* p, s8 x, s8 y) {
    int i;
    u32 d;
    p->last++;
    p->x[p->last] = x;
    p->y[p->last] = y;
    {
        s8 n = p->last;
        s16 c = fn_80115CD8(&lbl_803EC898, x, y);
        p->move[n] = p->move[n - 1] - c;
    }
    d = Dir(p->x[0], p->y[0], p->x[1], p->y[1]);
    switch (d) {
    case 8: p->shape[0] = 7; break;
    case 4: p->shape[0] = 4; break;
    case 1: p->shape[0] = 5; break;
    case 2: p->shape[0] = 6; break;
    }
    for (i = 1; i < p->last; i++) {
        s8 cx = p->x[i];
        s8 cy = p->y[i];
        u8 a = Dir(p->x[i - 1], p->y[i - 1], cx, cy);
        switch (a * 0x10 + Dir(cx, cy, p->x[i + 1], p->y[i + 1])) {
        case 0x88: p->shape[i] = 3; break;
        case 0x44: p->shape[i] = 0; break;
        case 0x11: p->shape[i] = 1; break;
        case 0x22: p->shape[i] = 2; break;
        case 0x82: p->shape[i] = 13; break;
        case 0x14: p->shape[i] = 12; break;
        case 0x81: p->shape[i] = 15; break;
        case 0x24: p->shape[i] = 14; break;
        case 0x42: p->shape[i] = 16; break;
        case 0x18: p->shape[i] = 17; break;
        case 0x41: p->shape[i] = 18; break;
        case 0x28: p->shape[i] = 19; break;
        }
    }
    d = Dir(p->x[i - 1], p->y[i - 1], p->x[i], p->y[i]);
    switch (d) {
    case 8: p->shape[i] = 11; break;
    case 4: p->shape[i] = 8; break;
    case 1: p->shape[i] = 9; break;
    case 2: p->shape[i] = 10; break;
    }
}

/* The unit has another movement now: the route ends where it is used up, with a head in the direction of its shape. */
void fn_8013FC20(Route* p, s8 move) {
    s8 d = move - p->move[0];
    for (p->last = 0; p->last < 0x40; p->last++) {
        p->move[p->last] += d;
        switch (p->shape[p->last]) {
        case 8:
        case 9:
        case 10:
        case 11:
            goto out;
        }
        if (p->move[p->last] <= 0) break;
    }
out:
    {
        u8 v = p->shape[p->last];
        switch (v) {
        case 0:
        case 16:
        case 18:
            v = 8;
            break;
        case 3:
        case 13:
        case 15:
            v = 11;
            break;
        case 1:
        case 12:
        case 17:
            v = 9;
            break;
        case 2:
        case 14:
        case 19:
            v = 10;
            break;
        }
        p->shape[p->last] = v;
    }
}

#define ABS(a) ((a) < 0 ? -(a) : (a))

static inline int FindTile(Route* p, int x, int y) {
    int i;
    for (i = 0; i < p->last; i++) {
        if (x == p->x[i] && y == p->y[i]) return (s8)i;
    }
    return -1;
}

/* Fills the chosen grid from the end of the route, with the movement left there. */
static inline void FillFrom(Map* m, Route* p, int i) {
    u8 x = p->x[i];
    u8 y = p->y[i];
    fn_80115764(m, (s8)x, (s8)y, p->move[i]);
}

/* Does the route cross itself? */
static inline BOOL HasLoop(Route* p) {
    int i;
    for (i = p->last; i >= 0; i--) {
        int j;
        for (j = i - 1; j >= 0; j--) {
            if (p->x[i] == p->x[j] && p->y[i] == p->y[j]) return 1;
        }
    }
    return 0;
}

/* Starts the route again: the shortest one to the tile. */
static inline void ShortestTo(Route* p, int x, int y) {
    u8* q;
    p->last = 0;
    fn_80114888(&lbl_803EC898, 7);
    FillFrom(&lbl_803EC898, p, p->last);
    q = fn_80116658(&lbl_803EC898, (s8)x, (s8)y);
    fn_80114888(&lbl_803EC898, 6);
    {
        s8 cx = p->x[p->last];
        s8 cy = p->y[p->last];
        for (;;) {
            switch (*q++) {
            case 8: cy--; break;
            case 4: cy++; break;
            case 1: cx--; break;
            case 2: cx++; break;
            case 0x40: goto end;
            }
            fn_8013F820(p, cx, cy);
        }
    }
end:;
}

/* The cursor moved: brings the end of the route to its tile, if the unit can reach it. Back to a tile of the route it is
 * cut there; to a neighbour it grows by one tile; otherwise it goes on from its end, or is the shortest one when that
 * is too far or crosses itself. */
void fn_8013FCE8(Route* p, int x, int y) {
    int k;
    int idx;
    if ((s8)x == p->x[p->last] && (s8)y == p->y[p->last]) return;
    {
    k = (s8)x + (s8)y * 0x40;
    if (lbl_803EC898.cost[k] < 0) return;
    idx = FindTile(p, (s8)x, (s8)y);
    if (idx >= 0) {
        p->last = idx - 1;
        if ((s8)p->last < 0) {
            p->x[0] = x;
            p->y[0] = y;
            p->shape[0] = 20;
            p->last = 0;
        } else {
            fn_8013F820(p, (s8)x, (s8)y);
        }
        return;
    }
    {
        s16 c = fn_80115CD8(&lbl_803EC898, (s8)x, (s8)y);
        if (p->move[p->last] >= c && ABS((s8)x - p->x[p->last]) + ABS((s8)y - p->y[p->last]) == 1 &&
            fn_80116DB8(&lbl_803EC898, (s8)x, (s8)y, p->x[p->last], p->y[p->last])) {
            fn_8013F820(p, (s8)x, (s8)y);
            return;
        }
    }
    fn_80114888(&lbl_803EC898, 7);
    FillFrom(&lbl_803EC898, p, p->last);
    fn_80114888(&lbl_803EC898, 6);
    if (lbl_803EC898.cost2[k] < 0) {
        ShortestTo(p, x, y);
        return;
    } else {
        {
        s8 cx;
        s8 cy;
        u8* q;
        fn_80114888(&lbl_803EC898, 7);
        q = fn_80116658(&lbl_803EC898, (s8)x, (s8)y);
        fn_80114888(&lbl_803EC898, 6);
        cx = p->x[p->last];
        cy = p->y[p->last];
        for (;;) {
            switch (*q++) {
            case 8: cy--; break;
            case 4: cy++; break;
            case 1: cx--; break;
            case 2: cx++; break;
            case 0x40: goto done;
            }
            fn_8013F820(p, cx, cy);
        }
        }
    done:
        if (HasLoop(p)) ShortestTo(p, x, y);
    }
    }
}

/* Writes the route as directions. */
void fn_8014021C(Route* p, u8* out) {
    int i;
    for (i = 0; i < p->last; i++) {
        s8 dx = p->x[i + 1] - p->x[i];
        s8 dy = p->y[i + 1] - p->y[i];
        if (dx < 0) {
            *out++ = 1;
        } else if (dx > 0) {
            *out++ = 2;
        } else if (dy < 0) {
            *out++ = 8;
        } else if (dy > 0) {
            *out++ = 4;
        }
    }
    *out = 0x40;
}

#define FIFO (*(volatile f32*)0xCC008000)

/* Draws the route. */
void fn_801402B8(Route* p) {
    u8 tex[0x20];
    u8 m2[0x30];
    u8 m1[0x30];
    fn_80006A64(lbl_804CB580, tex, 0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    fn_80021B2C(1);
    fn_80021A08(4, 0, 0, 0, 0, 0, 2);
    fn_80021BF4(1);
    fn_80021EF8(0, 3);
    fn_80021CB4(0, 0, 0, 0xFF);
    fn_80021C34(1);
    fn_80021F7C(0, 1, 4, 0x1E);
    fn_8031292C(m2, 0.04761905f, 1.0f, 1.0f); /* 1 / 21 */
    fn_80307F10(m2, 0x1E, 1);
    fn_80021B68(0);
    fn_80022254(tex, 0);
    fn_803128AC(m1, 0.0f, 0.0f, -0.03f);
    fn_80312378(fn_8000FB88(), m1, m1);
    fn_80307E48(m1, 0);
    fn_80021784(0);
    fn_80021BA4(1, 4, 5, 0);
    s8 x;
    s8 y;
    int i;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 e = 0.025f; /* leaves out the edges of the picture */
    for (i = 0; i <= p->last; i++) {
        x = p->x[i];
        y = p->y[i];
        x0 = x;
        y0 = y;
        x1 = 1.0f + x0;
        y1 = 1.0f + y0;
        if (fn_801147E4(&lbl_803EC898, x, y)) {
            fn_80304314(0x98, 0, 4);
            f32 z = fn_801146A8(&lbl_803EC898, x, y, 0);
            FIFO = x0; FIFO = y0; FIFO = z; FIFO = e + p->shape[i]; FIFO = e;
            z = fn_801146A8(&lbl_803EC898, x, y, 1);
            FIFO = x1; FIFO = y0; FIFO = z; FIFO = (p->shape[i] + 1) - e; FIFO = e;
            z = fn_801146A8(&lbl_803EC898, x, y, 2);
            FIFO = x0; FIFO = y1; FIFO = z; FIFO = e + p->shape[i]; FIFO = 1.0f - e;
            z = fn_801146A8(&lbl_803EC898, x, y, 3);
            FIFO = x1; FIFO = y1; FIFO = z; FIFO = (p->shape[i] + 1) - e; FIFO = 1.0f - e;
        } else {
            fn_80304314(0xA0, 0, 6);
            f32 z = fn_80114728(&lbl_803EC898, x, y);
            FIFO = 0.5f + x0; FIFO = 0.5f + y0; FIFO = z; FIFO = 0.5f + p->shape[i]; FIFO = 0.5f;
            z = fn_801146A8(&lbl_803EC898, x, y, 0);
            FIFO = x0; FIFO = y0; FIFO = z; FIFO = e + p->shape[i]; FIFO = e;
            z = fn_801146A8(&lbl_803EC898, x, y, 1);
            FIFO = x1; FIFO = y0; FIFO = z; FIFO = (p->shape[i] + 1) - e; FIFO = e;
            z = fn_801146A8(&lbl_803EC898, x, y, 3);
            FIFO = x1; FIFO = y1; FIFO = z; FIFO = (p->shape[i] + 1) - e; FIFO = 1.0f - e;
            z = fn_801146A8(&lbl_803EC898, x, y, 2);
            FIFO = x0; FIFO = y1; FIFO = z; FIFO = e + p->shape[i]; FIFO = 1.0f - e;
            z = fn_801146A8(&lbl_803EC898, x, y, 0);
            FIFO = x0; FIFO = y0; FIFO = z; FIFO = e + p->shape[i]; FIFO = e;
        }
    }
    fn_80011838(-1);
}

/* The route of the chosen unit starts on its tile. */
void fn_8014083C(u8 x, u8 y, u8 move) {
    lbl_80413C48.x[0] = x;
    lbl_80413C48.y[0] = y;
    lbl_80413C48.move[0] = move;
    lbl_80413C48.shape[0] = 20;
    lbl_80413C48.last = 0;
}

void fn_80140864(s8 x, s8 y) { fn_8013FCE8(&lbl_80413C48, x, y); }

void fn_80140880(void) { fn_80010788(3, 0x92, fn_801402B8, &lbl_80413C48); }

#if TARGET_PC /* fn_8005386C passes a 32-bit pointer */
void fn_8014089C(int out) { fn_8014021C(&lbl_80413C48, (u8*)(u64)(u32)out); }
#else
void fn_8014089C(u8* out) { fn_8014021C(&lbl_80413C48, out); }
#endif

void fn_801408AC(s8 move) { fn_8013FC20(&lbl_80413C48, move); }

/* Makes the marks, hidden. */
void fn_801408C0(void* parent) {
    if (fn_80060780(lbl_803CAB38)) {
        lbl_804CB868 = fn_800E4060("EID_MARKING1", parent);
        lbl_804CB86C = fn_800E4060("EID_MARKING2", parent);
        lbl_804CB868->d->flags |= 0x64;
        lbl_804CB86C->d->flags |= 0x64;
    }
}

static inline void PlaceMark(Effect* e, Army* army, Order* p) {
    e->d->flags |= 0x10;
    if (p->command == 3 && fn_8010E2F4(army)) {
        e->d->flags &= ~0x10;
        f32 x = 0.5f + (f32)p->x;
        f32 y = 0.5f + (f32)p->y;
        fn_800E48AC(e, x, y, fn_80113F00(&lbl_803EC898, x, y) - 0.1f);
    }
}

/* Every frame: shows each mark on the tile its army was ordered to. */
void fn_80140954(void) {
    if (fn_80060780(lbl_803CAB38)) {
        Effect* e = lbl_804CB868;
        if (e) {
            Order* p = fn_80062A9C(lbl_803CAB38, 0);
            PlaceMark(e, lbl_804CB814, p);
        }
        e = lbl_804CB86C;
        if (e) {
            Order* p = fn_80062A9C(lbl_803CAB38, 3);
            PlaceMark(e, lbl_804CB814 + 3, p);
        }
    }
}

/* Deletes the marks. */
void fn_80140B58(void) {
    if (lbl_804CB868) {
        fn_80081A90(lbl_804CB868);
        lbl_804CB868 = 0;
    }
    if (lbl_804CB86C) {
        fn_80081A90(lbl_804CB86C);
        lbl_804CB86C = 0;
    }
}

} /* extern "C" */
