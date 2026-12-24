/* The tile list and the choice of a target, one original file (0x800CFB0C-0x800D0864): the list of the map tiles a
 * command can reach (lbl_803E7320, filled by the range functions of rB_8002E1C4) and the process "E_KouhoSelector"
 * (kouho: candidate), in which the player picks one of them. What a range does meanwhile is a class: Menu in types.h.
 *
 * The functions in front of fn_800CFB0C (fn_800CF8BC .. fn_800CFAD4) are in fn_800CF890.cpp, the messages behind
 * fn_800D0788 in fn_800D0BFC.cpp. */
#include "game/rK_800CF8BC/types.h"
#include "game/rH_80112B48/map.h"
#include "game/rH_80112B48/unit.h"

#pragma use_lmw_stmw on

/* The strings of the functions are one pool in .rodata (lbl_80366400), in the order of their first use. */
#pragma pool_strings on
#pragma readonly_strings on

extern Map lbl_803EC898;
extern u32 lbl_804CB700;
extern u8 lbl_804CB728;

struct Act {
    u8 pad0[4];
    Unit* unit;
    u8 pad8[0x13 - 8];
    s8 x;
    s8 y;
    u8 pad15[0x130 - 0x15];
};
extern Act lbl_803CA870;

struct Fl {
    u8 pad[0x92C];
    u8 b92C;
    u8 pad92D[0x934 - 0x92D];
    f32 f934;
    f32 f938;
    u8 pad93C[0x944 - 0x93C];
    f32 x;
    f32 y;
};
extern Fl lbl_803CAB38;

struct SelProc : MapSelProc {
    s8 b48; /* 0x48: tile of the cursor when the choice started */
    s8 b49;
};

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern TileList lbl_803E7320;
#else
TileList lbl_803E7320; /* the tiles of the current range */
#endif

extern "C" {
u8 fn_80118130(Map*, int, int);
void fn_80114B44(Map*, int, int);
void fn_8013F1C4();
void fn_8013F204();
void fn_80131DE4();
void fn_800620A8(Fl*, f32, f32);
void fn_80253EE4(const char*, f32);
void fn_80133034();
SelProc* fn_80081194(void*, void*);
#if TARGET_PC
FE10_PROTO SelProc* fn_80081050(void*, p32arg);
#else
SelProc* fn_80081050(void*, int);
#endif
f32 fn_8017F68C(int, f32, f32, f32, f32);
void fn_80083DC4(void*, int);

Unit* fn_800CFB0C(TileEntry* e) {
    int u = e->unit;
    if (u) {
        return &lbl_804CB810[u - 1];
    }
    return 0;
}

void fn_800CFB34(TileList* l) {
    l->n = 0;
    l->cur = 0;
    l->e[0].x = -1;
}

static inline TileEntry* ListGet(TileList* l, int i) {
    if (i >= l->n) {
        return 0;
    }
    return &l->e[i];
}

int fn_800CFB4C(TileList* l) {
    int r = 0;
    int i;
    for (i = 0; i < l->n; i++) {
        int t = fn_80118130(&lbl_803EC898, ListGet(l, i)->x, (s8)*(u8*)&ListGet(l, i)->y);
        if (r == 0) {
            r = t;
        } else if (r != t) {
            break;
        }
    }
    return r;
}

TileEntry* fn_800CFBFC(TileList* l) {
    TileEntry* e = &l->e[l->n++];
    e->x = 0;
    e->y = 0;
    e->unit = 0;
    e->p4 = 0;
    e->p8 = 0;
    e->pC = 0;
    e->p10 = 0;
    l->e[l->n].x = -1;
    return e;
}

TileEntry* fn_800CFC50(TileList* l, s8 x, s8 y, u8 unit, void* p) {
    TileEntry* e = &l->e[l->n++];
    e->x = 0;
    e->y = 0;
    e->unit = 0;
    e->p4 = 0;
    e->p8 = 0;
    e->pC = 0;
    e->p10 = 0;
    l->e[l->n].x = -1;
    e->x = x;
    e->y = y;
    e->unit = unit;
    e->p4 = p;
    return e;
}

TileEntry* fn_800CFCB4(TileList* l, s8 x, s8 y) {
    int i;
    for (i = 0; i < l->n; i++) {
        if (x == l->e[i].x && y == l->e[i].y) {
            return &l->e[i];
        }
    }
    return 0;
}

TileEntry* fn_800CFD18(TileList* l, int i) {
    if (i >= l->n) {
        return 0;
    }
    return &l->e[i];
}

TileEntry* fn_800CFD3C(TileList* l) {
    int i = l->cur;
    if (i >= l->n) {
        return 0;
    }
    return &l->e[i];
}

void fn_800CFD64(TileList* l) { l->cur++; }
void fn_800CFD74(TileList* l) { l->n = l->cur; }

/* ---- the base class of the ranges */

void fn_800CFD80(Menu*, MapSelProc*) {
    int i;
    fn_80114B44(&lbl_803EC898, 6, -1);
    fn_80114B44(&lbl_803EC898, 9, 0);
    for (i = 0; i < lbl_803E7320.n; i++) {
        TileEntry* e = ListGet(&lbl_803E7320, i);
        lbl_803EC898.g4[e->x + (e->y << 6)] = 1;
    }
    fn_8013F1C4();
}

void fn_800CFE3C(Menu*, MapSelProc*) { fn_8013F204(); }

int fn_800CFE40(Menu*, MapSelProc* p) {
    TileEntry* e = p->e40;
    if (e == 0) {
        return 0x10;
    }
    s8 x = e->x;
    s8 y = e->y;
    lbl_803CA870.x = x;
    lbl_803CA870.y = y;
    if (e->unit) {
        lbl_803CA870.unit = fn_800CFB0C(e);
    }
    return 5;
}

int fn_800CFEA8(Menu*, MapSelProc*) {
    lbl_803CAB38.b92C = 0xF;
    return 9;
}

static inline void SetPos(MapSelProc* p, f32 x, f32 y) {
    p->px = p->x;
    p->py = p->y;
    p->fx = x;
    p->fy = y;
    p->x = (int)p->fx;
    p->y = (int)p->fy;
    if (p->px != p->x || p->py != p->y) {
        TileEntry* e = fn_800CFCB4(&lbl_803E7320, p->x, p->y);
        p->e40 = e;
        if (e) {
            p->e44 = e;
        }
    }
}

static inline BOOL Moved(MapSelProc* p) {
    return p->x != p->px || p->y != p->py;
}

void fn_800CFEC0(Menu* m, MapSelProc* p) {
    if ((lbl_804CB5B8->v34() & 0xF) == 0) {
        fn_80131DE4();
        f32 y = lbl_803CAB38.y;
        f32 x = lbl_803CAB38.x;
        SetPos(p, x, y);
    } else {
        TileEntry* n = 0;
        TileEntry* cur = p->e44;
        if (lbl_804CB5B8->v3C() & 9) {
            n = cur->left;
        }
        if (lbl_804CB5B8->v3C() & 6) {
            n = cur->right;
        }
        if (n == 0 || n == cur) {
            return;
        }
        s8 ix = n->x;
        s8 iy = n->y;
        SetPos(p, 0.5f + ix, 0.5f + iy);
        fn_800620A8(&lbl_803CAB38, n->x, n->y);
        fn_80253EE4("SFX_SYS_CURSOR_MAP_MOVE1", 0.0f);
        p->e40 = n;
        if (n) {
            p->e44 = n;
        }
    }
    if (Moved(p)) {
        m->v1C(p);
    }
}

void fn_800D0258(Menu*, MapSelProc*) { fn_80133034(); }

/* ---- the process */

void fn_800D025C(MapSelProc* p) {
    u8 r = 0;
    if (p->e40 == 0) {
        p->menu->count = 0;
    } else {
        p->menu->count++;
    }
    if (lbl_804CB700 & 0x80) {
        p->menu->v28(p);
    } else {
        p->menu->v24(p);
        p->menu->v28(p);
        if (lbl_804CB5B8->v48() & 0x400) {
            r = p->menu->v14(p);
        } else if (lbl_804CB5B8->v48() & 0x800) {
            r = p->menu->v18(p);
        }
    }
    lbl_804CB728 = r;
    if (r & 4) {
        fn_80253EE4(p->menu->v30(), 0.0f);
    }
    if (r & 8) {
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
    }
    if (r & 0x10) {
        fn_80253EE4("SFX_SYS_MISS1", 0.0f);
    }
    if (r & 1) {
        fn_80083DC4(p, 0x63);
    }
}

int fn_800D03FC(MapSelProc* p) { return p->menu->v10(p); }
int fn_800D0414(MapSelProc* p) { return p->menu->v2C(p); }

static inline TileEntry* First() {
    if (0 >= lbl_803E7320.n) {
        return 0;
    }
    return &lbl_803E7320.e[0];
}

/* Links every tile with its neighbours in the list, the last one with the first. An inline with its own locals. */
static inline void LinkRing(TileList* l) {
    int i;
    for (i = 0; i < l->n; i++) {
        int n = l->n;
        int pv = (i + n - 1) % n;
        int nx = (i + 1) % n;
        l->e[i].left = &l->e[pv];
        l->e[i].right = &l->e[nx];
    }
}

#if TARGET_PC
extern u8 lbl_80383AC8[];
#else
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own */
void* lbl_80383AC8[10] = {
    (void*)0x2003, (void*)"E_KouhoSelector",
    (void*)0x2005, (void*)fn_800D0414, /* every frame: draws the window about the target */
    (void*)0x201A, (void*)fn_800D025C, /* every frame, until label 0x63: the cursor and the buttons */
    (void*)0x631001,                   /* label 0x63 */
    (void*)0x200F, (void*)fn_800D03FC, /* takes the tiles of the range away */
    0,
};
#pragma pop
#endif

SelProc* fn_800D042C(Menu* m, void* parent) {
    SelProc* p;
    if (parent) {
        p = fn_80081194(lbl_80383AC8, parent);
    } else {
        p = fn_80081050(lbl_80383AC8, 3);
    }
    p->b48 = (int)lbl_803CAB38.f934;
    p->b49 = (int)lbl_803CAB38.f938;
    LinkRing(&lbl_803E7320);
    p->menu = m;
    {
        TileEntry* e = First();
        p->e40 = e;
        if (e) {
            p->e44 = e;
        }
    }
    {
        TileEntry* a = First();
        TileEntry* b = First();
        s8 ix = a->x;
        s8 iy = b->y;
        SetPos(p, 0.5f + ix, 0.5f + iy);
    }
    fn_800620A8(&lbl_803CAB38, First()->x, First()->y);
    m->v0C(p);
    m->count = 0;
    m->v1C(p);
    lbl_803CAB38.b92C = 0x10;
    return p;
}

#if !TARGET_PC
/* Class table of Menu (types.h), a range without a window: two zero words (no RTTI), then the virtual functions, named
 * after their offset. It is written out, because the objects are made in another file: the ranges, with the tables of the
 * derived classes (RangeStateVt of rB_8002E1C4/statefn.h) and the two objects of the base class itself
 * (rB_8002E1C4/fn_8003F7A0.cpp), which name it lbl_80383AF0. The four functions at 0x80042AD0 are inline in the original,
 * their code stands there too. */
struct RangeVt {
    void* rtti;
    int offset;
    void (*v08)(Menu*, int* x, int* y, int* alpha); /* place and opacity of the window */
    void (*v0C)(Menu*, MapSelProc*);                /* the choice starts: shows the tiles of the range */
    void (*v10)(Menu*, MapSelProc*);                /* the choice ends */
    int (*v14)(Menu*, MapSelProc*);                 /* A button: takes the target */
    int (*v18)(Menu*, MapSelProc*);                 /* B button. Both return flags: 1 end, 4 sound v30, 8 and 0x10 others */
    void (*v1C)(Menu*, MapSelProc*);                /* the cursor has moved to another tile */
    void (*v20)(Menu*, MapSelProc*);
    void (*v24)(Menu*, MapSelProc*);                /* moves the cursor */
    void (*v28)(Menu*, MapSelProc*);                /* draws the cursor */
    void (*v2C)(Menu*, MapSelProc*);                /* draws the window about the target */
    const char* (*v30)(Menu*);                      /* the sound of the A button */
};

void fn_80042AE0(Menu*, MapSelProc*); /* these three are empty */
void fn_80042ADC(Menu*, MapSelProc*);
void fn_80042AE4(Menu*, MapSelProc*);
const char* fn_80042AD0(Menu*); /* "SFX_SYS_SELECT4" */

void fn_800D0788(Menu*, int* x, int* y, int* alpha);

RangeVt lbl_80383AF0 = {
    0, 0,
    fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80042AE4, fn_80042AD0,
};
#endif

/* Place and opacity of the window about the target: it moves in during the first 8 frames. */
void fn_800D0788(Menu* m, int* x, int* y, int* alpha) {
    int t;
    *y = 0;
    t = m->count;
    t += 1;
    if (t > 8) {
        t = 8;
    }
    *x = fn_8017F68C(6, -64.0f, 0.0f, t, 8.0f);
    *alpha = fn_8017F68C(0, 0.0f, 255.0f, t, 8.0f);
}
}
