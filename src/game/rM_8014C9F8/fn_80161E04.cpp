/* AI: the target filters, 80161E04..80163010, their vtables, and the AI state lbl_804183F0 with the functions that save it
 * and put it back, 80163010..80163178. A filter is a small object that the caller of a search makes on its stack: vtable,
 * the unit that looks for a target, and what the test compares. */
#include "game/rM_8014C9F8/ai.h"

struct F {
    void* vt;
    Unit* u;   /* 0x4 */
    char** s;  /* 0x8 */
    u8 k;      /* 0xC */
};

struct G {
    void* vt;
    Unit* u;   /* 0x4 */
    u8 k;      /* 0x8 */
};

extern "C" {

extern int fn_8010E398(void*, void*);
extern int fn_80291188(const char*, const char*);
extern u8 lbl_803CAB38[];

static inline BOOL Same(Unit* a, Unit* b, int w) {
    return (u8)fn_8010E398(a->team, b->team) == w;
}

/* the tests, in this file and in the files of their names */
int fn_80161E04(void);
int fn_80161E0C(void);
BOOL fn_80161E14(const F* f, Unit* v);
int fn_80161E4C(const F* f, Unit* v);
BOOL fn_80161ED8(const F* f, Unit* v);
int fn_80161F14(const void* f, Unit* v);
int fn_80161FA4(const F* f, Unit* v);
int fn_801620A0(const F* f, Unit* v);
BOOL fn_8016219C(const F* f, Unit* v);
BOOL fn_801622AC(const F* f, Unit* v);
BOOL fn_801623C4(const F* f, Unit* v);
BOOL fn_801624D4(const F* f, Unit* v);
int fn_801625EC(const G* f, Unit* v);
BOOL fn_801626D4(const void* f, Unit* v);
BOOL fn_8016281C(const void* f, Unit* v);
BOOL fn_801629B4(const void* f, Unit* v);
BOOL fn_80162B54(const void* f, Unit* v);
int fn_80162D24(const G* f, Unit* v);
int fn_80162E1C(const G* f, Unit* v);
BOOL fn_80162F04(const void* f, Unit* unused, int x, int y);
BOOL fn_80162F88(const void* f, Unit* unused, int x, int y);
BOOL fn_80162FDC(void* f, Unit* unused, int x, int y);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The vtables, in the reverse order of their classes. The last one is that of the base class, which takes every unit and
 * every tile; each of the others has one test of its own. The comments say what passes; "listed" is in the filter's list
 * of names, "last target" the target of the unit's last action. Most of the tests also ask for a side (F::k, G::k). */
FilterVt lbl_803871F8[1] = {{0, 0, (FilterCheck)fn_80161E04, (FilterAt)fn_80162FDC}}; /* the tile of the action so far */
FilterVt lbl_80387208[1] = {{0, 0, (FilterCheck)fn_80161E04, (FilterAt)fn_80162F88}}; /* more than r tiles away */
FilterVt lbl_80387218[1] = {{0, 0, (FilterCheck)fn_80161E04, (FilterAt)fn_80162F04}}; /* within r tiles of the leader */
FilterVt lbl_80387228[1] = {{0, 0, (FilterCheck)fn_80162E1C, (FilterAt)fn_80161E0C}}; /* a boss */
FilterVt lbl_80387238[1] = {{0, 0, (FilterCheck)fn_80162D24, (FilterAt)fn_80161E0C}}; /* the target of the order */
FilterVt lbl_80387248[1] = {{0, 0, (FilterCheck)fn_80162B54, (FilterAt)fn_80161E0C}}; /* one that the unit can hurt */
FilterVt lbl_80387258[1] = {{0, 0, (FilterCheck)fn_801629B4, (FilterAt)fn_80161E0C}}; /* near last target, not listed */
FilterVt lbl_80387268[1] = {{0, 0, (FilterCheck)fn_8016281C, (FilterAt)fn_80161E0C}}; /* near last target, listed */
FilterVt lbl_80387278[1] = {{0, 0, (FilterCheck)fn_801626D4, (FilterAt)fn_80161E0C}}; /* near last target */
FilterVt lbl_80387288[1] = {{0, 0, (FilterCheck)fn_801625EC, (FilterAt)fn_80161E0C}}; /* last target */
FilterVt lbl_80387298[1] = {{0, 0, (FilterCheck)fn_801624D4, (FilterAt)fn_80161E0C}}; /* class not listed */
FilterVt lbl_803872A8[1] = {{0, 0, (FilterCheck)fn_801623C4, (FilterAt)fn_80161E0C}}; /* class listed */
FilterVt lbl_803872B8[1] = {{0, 0, (FilterCheck)fn_801622AC, (FilterAt)fn_80161E0C}}; /* name not listed */
FilterVt lbl_803872C8[1] = {{0, 0, (FilterCheck)fn_8016219C, (FilterAt)fn_80161E0C}}; /* name listed */
FilterVt lbl_803872D8[1] = {{0, 0, (FilterCheck)fn_801620A0, (FilterAt)fn_80161E0C}}; /* another name */
FilterVt lbl_803872E8[1] = {{0, 0, (FilterCheck)fn_80161FA4, (FilterAt)fn_80161E0C}}; /* the name */
FilterVt lbl_803872F8[1] = {{0, 0, (FilterCheck)fn_80161F14, (FilterAt)fn_80161E0C}}; /* an enemy, see fn_80161F14 */
FilterVt lbl_80387308[1] = {{0, 0, (FilterCheck)fn_80161ED8, (FilterAt)fn_80161E0C}}; /* an enemy */
FilterVt lbl_80387318[1] = {{0, 0, (FilterCheck)fn_80161E4C, (FilterAt)fn_80161E0C}}; /* no enemy */
FilterVt lbl_80387328[1] = {{0, 0, (FilterCheck)fn_80161E14, (FilterAt)fn_80161E0C}}; /* of the same side */
FilterVt lbl_80387338[1] = {{0, 0, (FilterCheck)fn_80161E04, (FilterAt)fn_80161E0C}}; /* anyone, from anywhere */
#endif

#pragma use_lmw_stmw off
int fn_80161E04(void) { return 1; }
#pragma use_lmw_stmw off
int fn_80161E0C(void) { return 1; }

#pragma use_lmw_stmw off
BOOL fn_80161E14(const F* f, Unit* v) {
    return (u8)fn_8010E398(f->u->team, v->team) == 0;
}

#pragma use_lmw_stmw off
int fn_80161E4C(const F* f, Unit* v) {
    int r = 1;
    if (!Same(f->u, v, 0) && !Same(f->u, v, 2)) {
        r = 0;
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL fn_80161ED8(const F* f, Unit* v) {
    return (u8)fn_8010E398(f->u->team, v->team) == 1;
}

static inline BOOL SideB(u8 k, Unit* me, Unit* v) {
    BOOL r = 0;
    switch (k) {
    case 0:
        r = (u8)fn_8010E398(me->team, v->team) == 0;
        break;
    case 1:
        r = (u8)fn_8010E398(me->team, v->team) == 1;
        break;
    case 2:
        r = (u8)fn_8010E398(me->team, v->team) == 2;
        break;
    case 3:
        r = 1;
        break;
    }
    return r;
}

static inline BOOL SideTest(Unit* me, u8 k, Unit* v) {
    BOOL r = 0;
    switch (k) {
    case 0:
        r = (u8)fn_8010E398(me->team, v->team) == 0;
        break;
    case 1:
        r = (u8)fn_8010E398(me->team, v->team) == 1;
        break;
    case 2:
        r = (u8)fn_8010E398(me->team, v->team) == 2;
        break;
    case 3:
        r = 1;
        break;
    }
    return r;
}

#pragma use_lmw_stmw off
int fn_80161FA4(const F* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && fn_80291188((char*)f->s, *(char**)v->person) == 0) {
        r = 1;
    }
    return r;
}

#pragma use_lmw_stmw off
int fn_801620A0(const F* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && fn_80291188((char*)f->s, *(char**)v->person) != 0) {
        r = 1;
    }
    return r;
}

static inline u32 NameEq(const char* a, const char* b) {
    return fn_80291188(a, b) == 0;
}

static inline u32 NameIn(const char* n, char** s) {
    u32 r = 0;
    while (*s != NULL) {
        r = NameEq(*s++, n);
        if (r == 1) {
            break;
        }
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL fn_8016219C(const F* f, Unit* v) {
    BOOL r = SideB(f->k, f->u, v);
    if (r != 0) {
        r = NameIn(*(char**)v->person, f->s);
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL fn_801622AC(const F* f, Unit* v) {
    BOOL r = SideB(f->k, f->u, v);
    if (r != 0) {
        r = NameIn(*(char**)v->person, f->s) == 0;
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL fn_801623C4(const F* f, Unit* v) {
    BOOL r = SideB(f->k, f->u, v);
    if (r != 0) {
        r = NameIn(*(char**)v->job, f->s);
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL fn_801624D4(const F* f, Unit* v) {
    BOOL r = SideB(f->k, f->u, v);
    if (r != 0) {
        r = NameIn(*(char**)v->job, f->s) == 0;
    }
    return r;
}

#pragma use_lmw_stmw off
int fn_801625EC(const G* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && v == *(Unit**)((u8*)f->u + 0x3C4)) {
        r = 1;
    }
    return r;
}

extern int fn_80121DEC(Unit*);

#pragma use_lmw_stmw off
int fn_80162D24(const G* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && v == fn_80106F54(f->u->ai)) {
        r = 1;
    }
    return r;
}

#pragma use_lmw_stmw off
int fn_80162E1C(const G* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && fn_80121DEC(v) != 0) {
        r = 1;
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL fn_80162FDC(void* f, Unit* unused, int x, int y) {
    BOOL r = 0;
    if (x == lbl_803CA870.x && y == lbl_803CA870.y) {
        r = 1;
    }
    return r;
}

#pragma use_lmw_stmw off
void fn_80163010(void) {}

#pragma use_lmw_stmw off
void fn_80163014(AiCfg* s, Unit* u) {
    s->saveB1 = lbl_804183F0.b1;
    s->save394[0] = *(u32*)((u8*)u + 0x394);
    s->save394[1] = *(u32*)((u8*)u + 0x398);
    s->save394[2] = *(u32*)((u8*)u + 0x39C);
    s->save394[3] = *(u32*)((u8*)u + 0x3A0);
    s->save394[4] = *(u32*)((u8*)u + 0x3A4);
    s->save3B4 = u->w3B4;
    s->save3B8 = *(u16*)((u8*)u + 0x3B8);
    s->save3B0[0] = ((u8*)u)[0x3B0];
    s->save3B0[1] = ((u8*)u)[0x3B1];
    s->save3B0[2] = ((u8*)u)[0x3B2];
    s->save3B0[3] = ((u8*)u)[0x3B3];
}

#if TARGET_PC
extern FE10_PROTO void fn_801293F0(Unit*, p32arg);
extern FE10_PROTO void fn_80129438(Unit*, p32arg);
extern FE10_PROTO void fn_80129480(Unit*, p32arg);
extern FE10_PROTO void fn_801294C8(Unit*, p32arg);
extern FE10_PROTO void fn_80129510(Unit*, p32arg);
#else
extern void fn_801293F0(Unit*, u32);
extern void fn_80129438(Unit*, u32);
extern void fn_80129480(Unit*, u32);
extern void fn_801294C8(Unit*, u32);
extern void fn_80129510(Unit*, u32);
#endif

#pragma use_lmw_stmw off
void fn_80163080(AiCfg* s, Unit* u) {
    if (u != NULL) {
        lbl_804183F0.b1 = s->saveB1;
        fn_801293F0(u, s->save394[0]);
        fn_80129438(u, s->save394[1]);
        fn_80129480(u, s->save394[2]);
        fn_801294C8(u, s->save394[3]);
        fn_80129510(u, s->save394[4]);
        u->w3B4 = s->save3B4;
        *(u16*)((u8*)u + 0x3B8) = s->save3B8;
        ((u8*)u)[0x3B0] = s->save3B0[0];
        ((u8*)u)[0x3B1] = s->save3B0[1];
        ((u8*)u)[0x3B2] = s->save3B0[2];
        ((u8*)u)[0x3B3] = s->save3B0[3];
    }
    s->saveB1 = 0;
    s->save394[4] = 0;
    s->save394[3] = 0;
    s->save394[2] = 0;
    s->save394[1] = 0;
    s->save394[0] = 0;
    s->save3B0[3] = 0;
    s->save3B0[2] = 0;
    s->save3B0[1] = 0;
    s->save3B0[0] = 0;
}

#if !TARGET_PC
AiCfg lbl_804183F0;
#endif

/* Static initialiser of the original file (.ctors): the constructor of the AI state clears it. */
void fn_80163164(void) { memset(&lbl_804183F0, 0, sizeof(lbl_804183F0)); }

}
