/* AI: stealing (skill SID_STEAL): what is worth it, and whom the unit can reach. The original file is
 * 0x8016CB18..0x8016D070; fn_8016CDEC, which chooses the victim and sets the action, is in the file of its name. Names are
 * guesses. */
#include "game/rQ_80163178/common.h"
#include "game/rQ_80163178/u_8016CB18.h"
#pragma pool_strings on
#pragma readonly_strings on /* the string is .rodata (lbl_8036B268) */

extern "C" {

extern ListHdr lbl_803E7320[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
FE10_PROTO void fn_800CFC50(ListHdr*, int, int, u8, p32arg);
FE10_PROTO int fn_8011B77C(void*, p32arg);
#else
extern u32 lbl_804CA5C0;                       /* SID_STEAL */
void fn_800CFC50(ListHdr*, int, int, u8, int); /* add an entry: tile, unit, object */
int fn_8011B77C(void*, u32);                   /* has the unit the skill? */
#endif
void fn_800CFB34(ListHdr*);                    /* clear the list */
void fn_800398E0(void* visitor, int v);        /* visit the tiles in range */
void fn_800392FC(void* visitor, int x, int y); /* visit the units beside a tile */
u8** fn_80077064(const char* name);            /* table of the game data */
int fn_8011F0E0(Unit*, Inv*);                  /* can the unit take the item? */
int fn_80291188(const char*, u8*);             /* strcmp */
void fn_80114888(Map*, int);
void fn_80114B44(Map*, int, int);
void fn_80165F94(Unit*, int, int);

u8 fn_8016CDEC(Unit* u, Filter* f);
void fn_8016CF78(BesideVisitor* f, s8 x, s8 y);
void fn_8016CFFC(BesideVisitor* f, Unit* v);

extern VisitorVt lbl_80387790[1];

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* BesideVisitor: the units that the filter accepts, beside the tiles where the unit can go */
VisitorVt lbl_80387790[1] = {{0, 0, (VisitUnit)fn_8016CFFC, (VisitTile)fn_8016CF78}};
#endif

/* lists the units that the filter accepts and that `u` can reach */
void fn_8016CB18(Unit* u, Filter* filter) {
    BesideVisitor f(lbl_80387790, u, filter);
    ListHdr* l = lbl_803E7320;
    fn_800CFB34(l);
    fn_800398E0(&f, 0);
}

/* place of the item in the list of the things to steal, the best one first; -1 when it is not in it */
static inline int StealRank(Unit* u, Inv* p) {
    u8** t = fn_80077064("TBL_STEALITEMS");
    int i;
    if (!fn_8011F0E0(u, p)) {
        return -1;
    }
    for (i = 0; *t; t++, i++) {
        char* s = p->item ? *(char**)p->item : 0;
        if (!fn_80291188(s, *t)) {
            return i;
        }
    }
    return -1;
}

BOOL fn_8016CB60(Unit* u, Inv* p) {
    return StealRank(u, p) >= 0;
}

/* first slot of `v` with something to steal, or -1; its place in the list goes to `out` */
int fn_8016CC18(Unit* u, Unit* v, int* out) {
    Inv* p = v->inv;
    int res = -1;
    int i;
    *out = res;
    for (i = 0; i < 7; i++, p++) {
        if (p && p->item) {
            int r = StealRank(u, p);
            if (r >= 0) {
                *out = r;
                res = i;
                break;
            }
        }
    }
    return res;
}

/* steals: sets the range of the move first */
u8 fn_8016CD04(Unit* u, Filter* f) {
    Map* m = &lbl_803EC898;
    if (!fn_8011B77C(u->skills, lbl_804CA5C0)) {
        return 0;
    }
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        fn_80114B44(m, 6, -1);
        fn_80114888(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        fn_80165F94(u, 6, -1);
    }
    return fn_8016CDEC(u, f);
}

/* lbl_80387790::visitTile: a tile that is free or the unit's own */
void fn_8016CF78(BesideVisitor* f, s8 x, s8 y) {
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

/* lbl_80387790::visitUnit */
void fn_8016CFFC(BesideVisitor* f, Unit* v) {
    if (f->f->check(v)) {
        fn_800CFC50(lbl_803E7320, f->x, (s8)(u8)f->y, v->tid, 0);
    }
}

}
