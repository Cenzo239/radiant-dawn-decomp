/* AI: searches on the map for tiles and units, 0x8016D070..0x80172E6C: the data of the original file and its short
 * functions. The long ones are in the files of their names. Names are guesses. */
#include "game/rQ_80163178/common.h"
#include "game/rQ_80163178/u_8016D070.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036B2DC) */
#define ABS(a) ((a) < 0 ? -(a) : (a))

/* The visitors; u_8016D070.h says at their vtables what they look for */
struct ObjectVisitor { /* lbl_803877A0 */
    void* vt;
    Unit* u;
    u8 kind; /* of the map object */
};
struct LockVisitor { /* lbl_803877D0; fn_80171494.cpp makes it */
    void* vt;
    Unit* u;
    u8 locks; /* 1 chests, 2 doors */
};
struct PartVisitor { /* lbl_803877E0; fn_8016D5D4.cpp makes it */
    void* vt;
    bool intact;
};
struct ActionVisitor { /* lbl_80387800 */
    void* vt;
    u32 action;
};

extern "C" {

extern ListHdr lbl_803E7320[];
extern Side* lbl_804CB814;
extern u8 lbl_803CB770[]; /* the map objects */
extern u8 lbl_803CAB38[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E8;
FE10_PROTO extern void *lbl_804CA4EC;
FE10_PROTO extern void *lbl_804CA500;
FE10_PROTO extern void *lbl_804CA520;
FE10_PROTO extern void *lbl_804CA5E0;
FE10_PROTO extern void *lbl_804CA650;
FE10_PROTO int fn_8011B77C(void*, p32arg);
FE10_PROTO void fn_800CFC50(ListHdr*, int, int, u8, p32arg);
FE10_PROTO Unit* fn_8012CE54(p32arg);
FE10_PROTO void fn_8013BE90(p32arg, int);
#else
extern u32 lbl_804CA4E8;                       /* SID_ANIMALIZE */
extern u32 lbl_804CA4EC;                       /* SID_LYCANTHROPE */
extern u32 lbl_804CA500;                       /* SID_FLY */
extern u32 lbl_804CA520;                       /* SID_WARPMOVE */
extern u32 lbl_804CA5E0;                       /* SID_KING */
extern u32 lbl_804CA650;                       /* SID_HALFBEAST */
int fn_8011B77C(void*, u32);                   /* has the unit the skill? */
void fn_800CFC50(ListHdr*, int, int, u8, int); /* add an entry to the list: tile, unit, action or object */
Unit* fn_8012CE54(int);                        /* unit by its id */
void fn_8013BE90(int, int);
#endif
void fn_8013BED8(void);
u8* fn_80066130(u8*, int, int, int);           /* map object of a kind on a tile */
void* fn_8010B228(const char* id);             /* item by its id */
int fn_800A05B0(int action, int x, int y);     /* has the map an event for the action on the tile? */
int fn_8009FF74(void);                         /* has it a talk event for lbl_803CA870? */
void* fn_8009DA7C(int x, int y);               /* what the chest on the tile holds */
int fn_80129A8C(Unit*);                        /* free slot of the unit for an item, or -1 */
int fn_8011EF14(Unit*, Unit*);                 /* are both able to talk? */
s8 fn_801284C4(Unit*);                         /* gauge of the transformation */
void* fn_8013B9A8(void);                       /* the map model */
u8* fn_80135800(void*, int, int, u32, u32);    /* its part on a tile */
void fn_80116658(Map*, int, int);
int fn_80116A68(Map*, s8*, s8*, int, u8*);
s16 fn_80115CD8(Map*, int, int);               /* cost of a tile */
void fn_801151BC(Map*, Unit*);
void fn_800CFB34(ListHdr*);                    /* clear the list */
void fn_800392FC(void*, int, int);             /* visit the units beside a tile */
void fn_800394E0(void*, int, int);             /* visit the tiles beside it that can be reached from it */
void fn_80039708(void*, int, int);             /* visit all four */
void fn_800398E0(void*, int);                  /* visit the tiles in range */
int fn_8012BA20(Unit*, void*);
int fn_8012BB48(Unit*, void*);
u8 fn_80110DA8(Inv*);
u8 fn_801107A0(u8*, Unit*);
u8 fn_801107B8(u8*, Unit*);
u8 fn_801107C0(u8*, Unit*);
u8 fn_80110880(u8*, Unit*);
s8 fn_8012408C(Unit*);                         /* move of the unit */
int fn_8028DB44(int);                          /* abs */
void fn_80165F94(Unit*, int, int);

BOOL fn_8016D944(Unit* u, u32 fl, u32 k, s16* ox, s16* oy);
void fn_8016EFC8(Unit* u, int x, int y, u8 act, u32 thr, int fl, u8 f9, int rng);
void fn_8016F488(Unit* u, int x, int y, u8 act, u32 thr, int fl, u8 f9, int rng);
void fn_8016FEE8(Unit* u, int x, int y, Filter* f, int r, u8 act, u16 thr, int fl, u8 f9, int rng);
void fn_80170738(Unit*, u8, u8);
void fn_80170998(Unit*, u8, u8);
BOOL fn_80171494(Unit* u, u8 k, u32 fl, s16* ox, s16* oy);
int fn_80171E5C(Filter* f, Unit* u, int range, int useWpn, int fromPos, int all);
void fn_801727F8(ObjectVisitor* f, s8 x, s8 y);
void fn_801728C8(Filt* f, Unit* v);
void fn_8017293C(BesideVisitor* f, s8 x, s8 y);
void fn_801729C0(BesideVisitor* f, Unit* v);
void fn_80172B18(LockVisitor* f, s8 x, s8 y);
void fn_80172C10(PartVisitor* f, s8 x, s8 y);
void fn_80172D7C(void* f, s8 x, s8 y);
void fn_80172DF4(ActionVisitor* f, s8 x, s8 y);

#if !TARGET_PC /* the port takes the data objects from the dtk split */

extern const s16 lbl_8036B278[] = {
                               0, -3,
                     -1, -2,   0, -2,   1, -2,
           -2, -1,   -1, -1,   0, -1,   1, -1,   2, -1,
    -3, 0, -2, 0,    -1, 0,             1, 0,    2, 0,    3, 0,
           -2, 1,    -1, 1,    0, 1,    1, 1,    2, 1,
                     -1, 2,    0, 2,    1, 2,
                               0, 3,
    0x7FFF, 0x7FFF,
};

VisitorVt lbl_803877A0[1] = {{0, 0, fn_8003CA18, (VisitTile)fn_801727F8}};
VisitorVt lbl_803877B0[1] = {{0, 0, (VisitUnit)fn_801728C8, fn_8003CA1C}};
VisitorVt lbl_803877C0[1] = {{0, 0, (VisitUnit)fn_801729C0, (VisitTile)fn_8017293C}};
VisitorVt lbl_803877D0[1] = {{0, 0, fn_8003CA18, (VisitTile)fn_80172B18}};
VisitorVt lbl_803877E0[1] = {{0, 0, fn_8003CA18, (VisitTile)fn_80172C10}};
VisitorVt lbl_803877F0[1] = {{0, 0, fn_8003CA18, (VisitTile)fn_80172D7C}};
VisitorVt lbl_80387800[1] = {{0, 0, fn_8003CA18, (VisitTile)fn_80172DF4}};

#endif

/* the mode of the AI phase */
u32 fn_8016D070(void) {
    return (u16)(lbl_804183F0.flags & 1) != 0;
}

u32 fn_8016D090(void) {
    return (u16)(lbl_804183F0.flags & 0x10) != 0;
}

u32 fn_8016D0B0(Unit* u) {
    int side;
    if ((lbl_804183F0.flags & 8) == 0) {
        return 0;
    }
    side = u ? u->team[8] : lbl_803CAB38[0x11];
    switch (side) {
    case 1:
    case 2:
    case 4:
        return 0;
    }
    return 1;
}

int fn_8016D11C(Unit* u) {
    int v = lbl_804183F0.op;
    int r;
    switch (v) {
    case -1:
        r = u->hp;
        break;
    default:
        r = v;
        break;
    }
    return r;
}

/* slot of the strongest weapon, or -1 */
int fn_8016D144(Unit* u) {
    Inv* p = u->inv;
    int r = -1;
    u8 m = 0;
    int i;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (fn_8012BA20(u, p->item) && m < fn_80110DA8(p)) {
            m = fn_80110DA8(p);
            r = (s8)i;
        }
    }
    return r;
}

/* is there an event for the action on the tile, or with `beside` on one of the four tiles around it? */
u32 fn_8016D1DC(s8 x, s8 y, int action, int beside) {
    if (!beside) {
        return fn_800A05B0((u8)action, x, y);
    } else {
        ActionVisitor f;
        f.vt = lbl_80387800;
        fn_800CFB34(lbl_803E7320);
        f.action = action;
        fn_80039708(&f, x, y);
        return lbl_803E7320->n != 0;
    }
}

int fn_8016E29C(Unit* u, u32 fl, s16* ox, s16* oy) {
    return fn_8016D944(u, fl, 0x2D, ox, oy);
}

/* fn_8016EFC8 and fn_8016F488 after setting the range of the move */
void fn_8016F94C(Unit* u, int x, int y, u8 act, u32 thr, int fl, u8 f9, int rng) {
    fn_80165F94(u, 6, rng);
    fn_8016EFC8(u, x, y, act, thr, fl, f9, rng);
}

void fn_8016F9C0(Unit* u, int x, int y, u8 act, u32 thr, int fl, u8 f9, int rng) {
    fn_80165F94(u, 6, rng);
    fn_8016F488(u, x, y, act, thr, fl, f9, rng);
}

/* the same for fn_8016FEE8 */
void fn_801705A8(Unit* u, int x, int y, Filter* f, int r, u8 act, u16 thr, int fl, u8 f9, int rng) {
    fn_80165F94(u, 6, rng);
    fn_8016FEE8(u, x, y, f, r, act, thr, fl, f9, rng);
}

int fn_8017062C(int x, int y, int x2, int y2, int r) {
    return r >= ABS(x - x2) + ABS(y - y2);
}

/* are the two units close enough for `u` to use the item on `v` after both have moved? */
int fn_80170664(Unit* u, Unit* v, Inv* p) {
    int distance = fn_8028DB44(u->x - v->x) + fn_8028DB44(u->y - v->y);
    int reach = p->item ? fn_801107C0(p->item, u) : 0;
    int move = fn_8012408C(u) + fn_8012408C(v);
    reach += move;
    return distance <= reach;
}

void fn_80170910(Unit* u, Inv* p) {
    s8 a = p->item ? fn_801107A0(p->item, u) : 0;
    s8 b = p->item ? fn_801107C0(p->item, u) : 0;
    fn_80170738(u, a, b);
}

void fn_80170B70(Unit* u, Inv* p) {
    s8 a = p->item ? fn_801107B8(p->item, u) : 0;
    s8 b = p->item ? fn_80110880(p->item, u) : 0;
    fn_80170998(u, a, b);
}

/* is the unit of this id in play? */
int fn_80170BF8(int id) {
    Unit* u = fn_8012CE54(id);
    u32 fl;
    if (u == 0) {
        return 0;
    }
    fl = u->flags10C;
    if (fl & 4) {
        return 1;
    }
    return (fl & 0x98) == 0;
}

/* can one go from a tile to the one beside it? */
u16 fn_80170C48(int x, int y, int x2, int y2) {
    if (ABS(x - x2) + ABS(y - y2) > 1) {
        return 0;
    }
    if (y2 == y - 1) {
        return (lbl_803EC898.flags[(s8)x + (s8)y * 0x40] >> 3) & 1;
    }
    if (y2 == y + 1) {
        return (lbl_803EC898.flags[(s8)x + (s8)y * 0x40] >> 2) & 1;
    }
    if (x2 == x - 1) {
        return lbl_803EC898.flags[(s8)x + (s8)y * 0x40] & 1;
    }
    if (x2 == x + 1) {
        return (lbl_803EC898.flags[(s8)x + (s8)y * 0x40] >> 1) & 1;
    }
    return 0;
}

/* AI flags for the staves of the unit */
int fn_80170D64(Unit* u) {
    Inv* p = u->inv;
    int r = 0;
    int i;
    for (i = 0; i < 7; i++, p++) {
        u8 k;
        if (!p || !p->item) break;
        if (fn_8012BB48(u, p->item)) {
            r = 1;
            u->w3B4 |= 0x80;
            k = p->item ? p->item[0x14] : 0x13;
            switch (k) {
            case 0x81: u->w3B4 |= 0x100; break;
            case 0x84: u->w3B4 |= 0x200; break;
            case 0x83: u->w3B4 |= 0x400; break;
            }
        }
    }
    return r;
}

/* AI flags for its weapons: 0x800 for near ones, 0x1000 for far ones */
int fn_80170E60(Unit* u) {
    Inv* p = u->inv;
    int r = 0;
    int i;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (fn_8012BA20(u, p->item)) {
            if ((u8)(p->item ? fn_801107A0(p->item, u) : 0) == 1) {
                u->w3B4 |= 0x800;
            }
            if ((u8)(p->item ? fn_801107C0(p->item, u) : 0) > 1) {
                u->w3B4 |= 0x1000;
            }
            r = 1;
        }
    }
    return r;
}

/* number of units within three steps of the tile that the filter accepts */
int fn_80171378(s16 x, s16 y, Filter* f) {
    int n = 0;
    const s16* d;
    for (d = lbl_8036B278; *d != 0x7FFF; d += 2) {
        BOOL out;
        int px, py;
        px = x + d[0];
        out = 0;
        py = y + d[1];
        if (px < lbl_803EC898.x0 || lbl_803EC898.x1 - 1 < px || py < lbl_803EC898.y0 || lbl_803EC898.y1 - 1 < py) {
            out = 1;
        }
        if (!out) {
            if (lbl_803EC898.ter[0][(s8)px + (s8)py * 0x40] && f->check(UnitGet(lbl_803EC898.ter[0][(s8)px + (s8)py * 0x40]))) {
                n++;
            }
        }
    }
    return n;
}

/* what the item opens: 1 chests, 2 doors, 0x80 both */
u8 fn_801718FC(void* item) {
    u8 r = 0;
    if (item == fn_8010B228("IID_TREASUREKEY")) {
        r = 1;
    } else if (item == fn_8010B228("IID_DOORKEY")) {
        r = 2;
    } else if (item == fn_8010B228("IID_ROBBERSKEY")) {
        r = 0x80;
    }
    return r;
}

/* nearest door */
int fn_80171988(Unit* u, u32 fl, s16* ox, s16* oy) {
    return fn_80171494(u, 2, fl, ox, oy);
}

/* nearest chest */
int fn_801719A4(Unit* u, u32 fl, s16* ox, s16* oy) {
    int r;
    fn_8013BE90(0, 9);
    r = fn_80171494(u, 1, fl, ox, oy);
    fn_8013BED8();
    return r;
}

int fn_80171A20(Unit* u, u32 fl, s16* ox, s16* oy) {
    return fn_8016D944(u, fl, 0x26, ox, oy);
}

/* fn_80171E5C with a part of the unit's move as the range */
int fn_801723A8(Filter* f, Unit* u, int useWpn, int fromPos, int all, f32 scale) {
    f32 move = fn_8012408C(u);
    return fn_80171E5C(f, u, move * scale, useWpn, fromPos, all);
}

/* lists the units beside the tiles in range that `u` can shove */
void fn_8017244C(Unit* u, Filter* filter) {
    BesideVisitor f(lbl_803877C0, u, filter);
    ListHdr* l = lbl_803E7320;
    fn_800CFB34(l);
    fn_800398E0(&f, 0);
}

/* lists the units beside a tile that `u` can talk to; -1 for the tile where it stands */
void fn_80172494(Unit* u, int x, int y) {
    Filt f;
    Filt* pf = &f;
    f.vt = lbl_803877B0;
    fn_800CFB34(lbl_803E7320);
    pf->u = u;
    if (y < 0) {
        y = u->y;
    }
    fn_800392FC(pf, (s8)(x < 0 ? x = u->x : x), (s8)y);
}

/* lists the tiles beside a tile where `u` can put a map object */
void fn_8017252C(Unit* u, u8 kind, s8 x, s8 y) {
    ObjectVisitor f;
    f.u = u;
    f.vt = lbl_803877A0;
    f.kind = kind;
    fn_800CFB34(lbl_803E7320);
    fn_801151BC(&lbl_803EC898, f.u);
    fn_800394E0(&f, x, y);
}

/* move of the unit, or that of the slowest one of its group */
int fn_801725A0(Unit* u) {
    if (!*(int*)((u8*)u + 0x3C0)) {
        return (u8)fn_8012408C(u);
    } else {
        Unit* nx;
        u8 r = 0xFF;
        Unit* v;
        for (v = lbl_804CB814[u->team[8]].head; v; v = nx) {
            nx = v->next;
            if (!(v->flags & 8) && ((u8*)v)[0x117] == ((u8*)u)[0x117] && r >= fn_8012408C(v)) {
                r = fn_8012408C(v);
            }
        }
        return r;
    }
}

s32 fn_80172664(Unit* u, s8* ox, s8* oy) {
    AiAct* act = &lbl_803CA870;
    int s = fn_8011B77C(u->skills, lbl_804CA500);
    *ox = u->x;
    *oy = u->y;
    if (u->m3D0[0] == 0x40) {
        if (fn_8011B77C(u->skills, lbl_804CA520)) {
            return 0;
        }
        fn_80165F94(u, 6, -1);
        fn_80116658(&lbl_803EC898, act->x, (s8)*(u8*)&act->y);
        return fn_80116A68(&lbl_803EC898, ox, oy, s, 0);
    }
    return fn_80116A68(&lbl_803EC898, ox, oy, s, u->m3D0);
}

/* how a laguz in human form can transform now: 0 fully, 1 as a halfbeast, -1 not at all */
s8 fn_80172748(Unit* u) {
    s8 r = -1;
    if (fn_8011B77C(u->skills, lbl_804CA4E8) && !fn_8011B77C(u->skills, lbl_804CA4EC)) {
        if (fn_8011B77C(u->skills, lbl_804CA5E0)) {
            r = 0;
        } else if (fn_801284C4(u) >= 30) {
            r = 0;
        } else if (fn_8011B77C(u->skills, lbl_804CA650)) {
            r = 1;
        }
    }
    return r;
}

/* lbl_803877A0::visitTile */
void fn_801727F8(ObjectVisitor* f, s8 x, s8 y) {
    int i = x + y * 0x40;
    if (lbl_803EC898.ter[0][i] == 0 && !(lbl_803EC898.ter[3][i] & 1) && fn_80115CD8(&lbl_803EC898, x, y) <= 30000 &&
        fn_80066130(lbl_803CB770, x, y, f->kind) == 0 && lbl_803EC898.b5S[i] == 0) {
        fn_800CFC50(lbl_803E7320, x, y, 0, f->kind);
    }
}

/* lbl_803877B0::visitUnit */
void fn_801728C8(Filt* f, Unit* v) {
    if (fn_8011EF14(f->u, v)) {
        lbl_803CA870.unit2 = v;
        if (fn_8009FF74()) {
            fn_800CFC50(lbl_803E7320, v->x, (s8)*(u8*)&v->y, v->tid, 0);
        }
    }
}

/* lbl_803877C0::visitTile: a tile that is free or the unit's own; its visitUnit is fn_801729C0 */
void fn_8017293C(BesideVisitor* f, s8 x, s8 y) {
    int i = x + y * 0x40;
    Map* m = &lbl_803EC898;
    u8 t;
    if (m->b5S[i]) {
        return;
    }
    if ((f->u->w3B4 & 0x20000) && (m->ter[3][i] & 2)) {
        return;
    }
    f->x = x;
    f->y = y;
    t = m->ter[0][i];
    if (t == 0 || t == f->u->tid) {
        fn_800392FC(f, x, y);
    }
}

/* has the chest on the tile something in it, and the unit room for it? */
static inline BOOL CanEmpty(Unit* u, s8 x, s8 y) {
    if (fn_8009DA7C(x, y)) {
        return fn_80129A8C(u) >= 0;
    }
    return 0;
}

/* lbl_803877D0::visitTile */
void fn_80172B18(LockVisitor* f, s8 x, s8 y) {
    if ((f->locks & 2) && fn_800A05B0(0xB, x, y)) {
        fn_800CFC50(lbl_803E7320, x, y, 0, 0xB);
    }
    if ((f->locks & 1) && fn_800A05B0(0xC, x, y)) {
        if (CanEmpty(f->u, x, y)) {
            fn_800CFC50(lbl_803E7320, x, y, 0, 0xC);
        }
    }
}

/* lbl_803877E0::visitTile: the part of the map model on the tile names the tile that counts. A map object of the kind 6 or
 * 0xF there tells that the part is not intact any more. */
void fn_80172C10(PartVisitor* f, s8 x, s8 y) {
    int action = 0x3B;
    void* model;
    if (f->intact) {
        action = 0x37;
    }
    if (fn_800A05B0(action, x, y)) {
        model = fn_8013B9A8();
        if (model) {
            u8* part = fn_80135800(model, x, y, 0x10000000, 0);
            if (part) {
                x = part[1];
                y = part[2];
            }
        }
        if (f->intact) {
            if (!fn_80066130(lbl_803CB770, x, y, 6) && !fn_80066130(lbl_803CB770, x, y, 0xF)) {
                fn_800CFC50(lbl_803E7320, x, y, 0, action);
            }
        } else if (fn_80066130(lbl_803CB770, x, y, 6) || fn_80066130(lbl_803CB770, x, y, 0xF)) {
            fn_800CFC50(lbl_803E7320, x, y, 0, action);
        }
    }
}

/* lbl_803877F0::visitTile */
void fn_80172D7C(void* f, s8 x, s8 y) {
    u8* p = fn_80066130(lbl_803CB770, x, y, 4);
    if (p && p[4]) {
        fn_800CFC50(lbl_803E7320, x, y, 0, p[4]);
    }
}

/* lbl_80387800::visitTile */
void fn_80172DF4(ActionVisitor* f, s8 x, s8 y) {
    if (fn_800A05B0((u8)f->action, x, y)) {
        fn_800CFC50(lbl_803E7320, x, y, 0, f->action);
    }
}

}
