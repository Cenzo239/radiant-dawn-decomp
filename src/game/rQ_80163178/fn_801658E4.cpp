/* AI: skill item actions, retreat, phase helpers. */
#include "game/rQ_80163178/common.h"
struct WW { u32 v; };
extern "C" {
extern u8 lbl_803CB770[];
int fn_8011EE3C(Unit*, Unit*);
void fn_801151BC(Map*, Unit*);
s16 fn_80115CD8(Map*, int, int);
int fn_80116DB8(Map*, int, int, int, int);
void* fn_80066130(u8*, int, int, int);
#if TARGET_PC
FE10_PROTO void fn_800CFC50(ListHdr*, int, int, u8, p32arg);
#else
void fn_800CFC50(ListHdr*, int, int, u8, int);
#endif
void fn_80165F94(Unit*, int, int);
extern ListHdr lbl_803E7320[];
extern u8 lbl_803CAB38[];
extern u8 lbl_80387308[];
extern u8 lbl_80387338[];
extern u8 lbl_803EC898_[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA514;
#else
extern u32 lbl_804CA514;
#endif
struct SkA { char* name; u8* item; int (*func)(Unit*, int); };
extern SkA lbl_80387380[];
extern SkillAct lbl_80387690[];
int fn_8012BC2C(Unit*, u8*);
int fn_8012BB48(Unit*, u8*);
u8 fn_801718FC(u8*);
int fn_8012C794(Unit*, int);
#if TARGET_PC
FE10_PROTO int fn_8011B77C(void*, p32arg);
#else
int fn_8011B77C(void*, u32);
#endif
int fn_80171988(Unit*, int, s16*, s16*);
int fn_801719A4(Unit*, int, s16*, s16*);
int fn_8016D11C(Unit*);
void fn_8016F94C(Unit*, int, int, int, u16, int, int, int);
s8* fn_800CFD18(ListHdr*, int);
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
int fn_80165240(Unit*, s8);
u8* fn_80158C98(void);
int fn_800A05B0(int, int, int);
int fn_80170C48(int, int, int, int);
#if TARGET_PC
FE10_PROTO void * fn_80079150(int);
FE10_PROTO void fn_80079210(p32arg);
FE10_PROTO void fn_8013BE90(p32arg, int);
#else
u32 fn_80079150(int);
void fn_80079210(u32);
void fn_8013BE90(int, int);
#endif
void fn_8013BED8(void);
u8* fn_80116294(Map*, u32, int, int, int);
int fn_8016510C(Unit*, u8*, s16*, s16*);
void fn_80045120(AiAct*, Unit*);

int fn_801658E4(Unit* u, s8 x, s8 y) {
    u8* s;
    int r;
    if (!u || u->team[8] != 2) {
        return 0;
    }
    s = fn_80158C98();
    if (s && (*(u32*)(s + 0x14) & 0x800)) {
        return 0;
    }
    if (lbl_803EC898.ter[4][x + y * 0x40] == 0) {
        return 0;
    }
    r = 0;
    if (fn_800A05B0(0xD, x, y) || fn_800A05B0(0x2A, x, y) || fn_800A05B0(0xE, x, y) || fn_800A05B0(9, x, y)) {
        r = 1;
    }
    return r;
}

u8 fn_80165528(Unit* u, s8 a) {
    s16 x, y;
    if (!(u->w3B4 & 0x10000000)) {
        return 0;
    }
    if (!fn_80171988(u, 0, &x, &y)) {
        return 0;
    }
    fn_8016F94C(u, x, y, 1, fn_8016D11C(u), 0, 0, -1);
    if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
        s8 p0 = *fn_800CFD18(lbl_803E7320, 0);
        u8* q = (u8*)fn_800CFD18(lbl_803E7320, 0);
        fn_80160610(0xB, lbl_803CA870.x, lbl_803CA870.y, lbl_803CA870.unit2, p0, (s8)q[1], a, 0, 0);
        lbl_804183F0.res[1] = 0xE;
    }
    return lbl_804183F0.done;
}

static inline SkA* FindSk(Unit* u, u8* it) {
    if (fn_8012BC2C(u, it)) {
        SkA* e;
        for (e = lbl_80387380; e->item; e++) {
            if (it == e->item && e->func) {
                return e;
            }
        }
    }
    return 0;
}

static inline u8 Sk1(Unit* u) {
    if (!fn_8011B77C(u->skills, lbl_804CA514)) {
        return 0;
    } else {
        u32 old = *(volatile u32*)&u->w3B4;
        u->w3B4 |= 0x30000000;
        fn_80165240(u, -1);
        u->w3B4 = old;
        return lbl_804183F0.done;
    }
}
static inline void Lp1(Unit* u) {
    int i;
    Inv* p = u->inv;
    u8* it;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (fn_8012BC2C(u, p->item) && fn_801718FC(p->item) == 1 && i == fn_8012C794(u, 1)) {
            SkA* e;
            it = p->item;
            e = FindSk(u, it);
            if (e && e->func(u, i)) break;
        }
    }
}
u8 fn_80164F90(Unit* u) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    }
    if (!Sk1(u)) {
        Lp1(u);
    }
    return lbl_804183F0.done;
}
static inline u8 Sk0(Unit* u) {
    s16 y, x;
    if (!fn_8011B77C(u->skills, lbl_804CA514)) {
        return 0;
    } else {
        u32 old = *(volatile u32*)&u->w3B4;
        u->w3B4 |= 0x30000000;
        if (!fn_80165240(u, -1) && (u->w3B4 & 0x10000000) && fn_80171988(u, 0, &x, &y)) {
            fn_8016F94C(u, x, y, 1, fn_8016D11C(u), 0, 0, -1);
            if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
                s8 p0 = *fn_800CFD18(lbl_803E7320, 0);
                u8* q = (u8*)fn_800CFD18(lbl_803E7320, 0);
                fn_80160610(0xB, lbl_803CA870.x, lbl_803CA870.y, lbl_803CA870.unit2, p0, (s8)q[1], -1, 0, 0);
                lbl_804183F0.res[1] = 0xE;
            }
        }
        u->w3B4 = old;
        return lbl_804183F0.done;
    }
}
u8 fn_80164D18(Unit* u) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    }
    if (!Sk0(u)) {
        Inv* p = u->inv;
        int i;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            u8 k;
            if (fn_8012BC2C(u, p->item) && ((k = fn_801718FC(p->item)) == 0 || i == fn_8012C794(u, k))) {
                SkA* e = FindSk(u, p->item);
                if (e && e->func(u, i)) break;
            }
        }
    }
    return lbl_804183F0.done;
}
}
