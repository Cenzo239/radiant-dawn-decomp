/* AI: the table of the staves and the table of the skill commands, with the routines that walk them and the short
 * routines they name (0x80169510..0x8016CB18 is one original file; the long routines have files of their own).
 * Names are guesses. */
#include "game/rQ_80163178/common.h"
#include "game/rQ_80163178/u_80169510.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))

struct Bf110 { u8 pad[0x110]; u16 a : 9; u16 s : 3; };

extern "C" {

void* fn_8010B228(const char* id); /* item by its id */
u8* fn_8010B23C(const char* id);   /* skill by its id */
int fn_8011B680(void* skills, u8* skill);
s8 fn_8012408C(Unit*);
int fn_801658E4(Unit*, s8, s8);
BOOL fn_80152C20(Filter* target, Filt* tile, int action); /* choose an attack with a command */
extern u8 lbl_80387338[];

BOOL fn_80169E30(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016A278(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016A27C(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016A4C8(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016ABF0(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016B038(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016B3F4(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016B90C(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016BE00(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016C21C(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016C604(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016C608(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016C610(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016C618(Unit* u, int slot, Filter* target, Filter* tile);
BOOL fn_8016C620(Unit* u, int slot, Filter* target, Filter* tile);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma readonly_strings on /* the ids are .rodata (lbl_8036B140..) */
StaffAct lbl_80387690[] = {
    { "IID_LIVE", 0, fn_80169E30 },
    { "IID_RELIVE", 0, fn_8016A278 },
    { "IID_RECOVER", 0, fn_8016A27C },
    { "IID_REBLOW", 0, fn_8016A4C8 },
    { "IID_RESERVE", 0, fn_8016ABF0 },
    { "IID_REST", 0, fn_8016B038 },
    { "IID_SILENCE", 0, fn_8016B3F4 },
    { "IID_ELSILENCE", 0, fn_8016B3F4 },
    { "IID_SLEEP", 0, fn_8016B90C },
    { "IID_ELSLEEP", 0, fn_8016B90C },
    { "IID_BERSERK", 0, fn_8016BE00 },
    { "IID_WARP", 0, fn_8016C21C },
    { "IID_RESCUE", 0, fn_8016C604 },
    { "IID_TORCH", 0, fn_8016C608 },    /* never */
    { "IID_HAMMERNE", 0, fn_8016C610 }, /* never */
    { "IID_UNLOCK", 0, fn_8016C618 },   /* never */
    { "IID_MSHIELD", 0, fn_8016C620 },
    { 0, 0, 0 },
};
#pragma pop
#endif

void fn_80169510(void) {
    StaffAct* p = lbl_80387690;
    while (p->id) {
        p->item = fn_8010B228(p->id);
        p++;
    }
}

/* use a healing staff (kind 0x81): the one of the highest rank that finds a target */
u8 fn_80169718(Unit* u, Filter* target, Filter* tile) {
    if (((Bf110*)u)->s == 0) {
        Inv* p = u->inv;
        u8* it;
        s16 m = 0;
        int i;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (fn_8012BB48(u, p->item)) {
                it = p->item;
                if ((u8)(it ? it[0x14] : 0x13) == 0x81 && (it ? *(s16*)(it + 0x18) : 0) >= m) {
                    StaffAct* e = FindAct(u, it);
                    if (e && e->func(u, i, target, tile)) {
                        m = p->item ? *(s16*)(p->item + 0x18) : 0;
                    }
                }
            }
        }
    }
    return lbl_804183F0.done;
}

/* the same with the staves of kind 0x84 */
u8 fn_80169870(Unit* u, Filter* target, Filter* tile) {
    if (((Bf110*)u)->s == 0) {
        Inv* p = u->inv;
        u8* it;
        s16 m = 0;
        int i;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (fn_8012BB48(u, p->item)) {
                it = p->item;
                if ((u8)(it ? it[0x14] : 0x13) == 0x84 && (it ? *(s16*)(it + 0x18) : 0) >= m) {
                    StaffAct* e = FindAct(u, it);
                    if (e && e->func(u, i, target, tile)) {
                        m = p->item ? *(s16*)(p->item + 0x18) : 0;
                    }
                }
            }
        }
    }
    return lbl_804183F0.done;
}

/* the same with the staves that do not heal */
u8 fn_801699C8(Unit* u, Filter* target, Filter* tile) {
    if (((Bf110*)u)->s == 0) {
        Inv* p = u->inv;
        u8* it;
        s16 m = 0;
        int i;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (fn_8012BB48(u, p->item)) {
                it = p->item;
                if ((u8)(it ? it[0x14] : 0x13) != 0x81 && (it ? *(s16*)(it + 0x18) : 0) >= m) {
                    StaffAct* e = FindAct(u, it);
                    if (e && e->func(u, i, target, tile)) {
                        m = p->item ? *(s16*)(p->item + 0x18) : 0;
                    }
                }
            }
        }
    }
    return lbl_804183F0.done;
}

/* close the tiles of the unit's move range that do not pass `f` */
void fn_80169C70(Unit* u, Filter* f) {
    int ux = u->x;
    int uy = u->y;
    int r = fn_8012408C(u);
    int x0, y0, x1, y1, yy;
    x0 = ux - r;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y0 = uy - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = ux + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(ux - xx) + ABS(uy - yy)) {
                if (lbl_803EC898.curS[(s8)xx + (s8)yy * 0x40] >= 0 && lbl_803EC898.b5S[(s8)xx + (s8)yy * 0x40] == 0 &&
                    !fn_801658E4(u, (s8)xx, (s8)yy) && !f->at(0, (s16)xx, (s16)yy)) {
                    lbl_803EC898.curS[(s8)xx + (s8)yy * 0x40] = -1;
                }
            }
        }
    }
}

BOOL fn_8016A278(Unit* u, int slot, Filter* target, Filter* tile) {
    return fn_80169E30(u, slot, target, tile);
}

BOOL fn_8016A27C(Unit* u, int slot, Filter* target, Filter* tile) {
    return fn_80169E30(u, slot, target, tile);
}

static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)fn_8010E398(a->team, b->team) == w;
}

/* number of units, other than the unit's enemies, that need healing (bit 0 of w3B4, fn_80163178) */
int fn_8016A8D0(Unit* u) {
    int n = 0;
    int y;
    for (y = lbl_803EC898.y0; y <= lbl_803EC898.y1 - 1; y++) {
        int x;
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40]) {
                Unit* v = UnitGet(lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40]);
                if (!SameT(u, v, 1) && (v->w3B4 & 1)) {
                    n++;
                }
            }
        }
    }
    return n;
}

BOOL fn_8016BE00(Unit* u, int slot, Filter* target, Filter* tile) {
    return fn_8016B90C(u, slot, target, tile);
}

BOOL fn_8016C604(Unit* u, int slot, Filter* target, Filter* tile) {
    return fn_8016A4C8(u, slot, target, tile);
}

BOOL fn_8016C608(Unit* u, int slot, Filter* target, Filter* tile) {
    return 0;
}

BOOL fn_8016C610(Unit* u, int slot, Filter* target, Filter* tile) {
    return 0;
}

BOOL fn_8016C618(Unit* u, int slot, Filter* target, Filter* tile) {
    return 0;
}

/* A skill command and the routine with which the AI uses it: record of lbl_80387768 */
struct SkillCmd {
    const char* id;                          /* 0x0: skill id, stored by the static initialiser fn_8016CAEC */
    BOOL (*func)(Unit* u, Filter* target);   /* 0x4 */
};

extern const char* lbl_804CA6F4; /* "SID_GAMBLE" */
extern const char* lbl_804CA6F0; /* "SID_PARITY" */
extern const char* lbl_804CA5BC; /* "SID_TACKLE" */
extern const char* lbl_804CA6F8; /* "SID_SMITE" */

BOOL fn_8016CA94(Unit* u, Filter* target);
BOOL fn_8016CAD4(Unit* u, Filter* target);
BOOL fn_8016CADC(Unit* u, Filter* target);
BOOL fn_8016CAE4(Unit* u, Filter* target);

extern SkillCmd lbl_80387768[]; /* the last record is empty */
#if !TARGET_PC
SkillCmd lbl_80387768[] = {
    { 0, fn_8016CA94 }, /* lbl_804CA6F4 */
    { 0, fn_8016CAD4 }, /* lbl_804CA6F0: never */
    { 0, fn_8016CADC }, /* lbl_804CA5BC: never */
    { 0, fn_8016CAE4 }, /* lbl_804CA6F8: never */
    { 0, 0 },
};
#endif

}

/* the record of the skill with index `k` when the unit has skill `s`, else 0 */
static inline SkillCmd* FindCmd(Unit* u, u8* s, int k) {
    if (fn_8011B680(u->skills, s)) {
        SkillCmd* t;
        for (t = lbl_80387768; t->func; t++) {
            if (k == fn_8010B23C(t->id)[0x1C] && t->func) {
                return t;
            }
        }
    }
    return 0;
}

extern "C" {

#pragma use_lmw_stmw off
int fn_8016C9C8(Unit* u, u8* s, Filter* target) {
    SkillCmd* e;
    int k = s[0x1C];
    e = FindCmd(u, s, k);
    if (!e) {
        return 0;
    }
    e->func(u, target);
    return lbl_804183F0.done;
}
#pragma use_lmw_stmw on

/* attack with Gamble (action 0x15) */
BOOL fn_8016CA94(Unit* u, Filter* target) {
    Filt f;
    f.vt = lbl_80387338;
    f.u = u;
    return fn_80152C20(target, &f, 0x15);
}

BOOL fn_8016CAD4(Unit* u, Filter* target) {
    return 0;
}

BOOL fn_8016CADC(Unit* u, Filter* target) {
    return 0;
}

BOOL fn_8016CAE4(Unit* u, Filter* target) {
    return 0;
}

/* Static initialiser. It is written as plain stores; the original is compiler-generated: the ids in the definition of
 * lbl_80387768 are the variables themselves. */
void fn_8016CAEC(void) {
    lbl_80387768[0].id = lbl_804CA6F4;
    lbl_80387768[1].id = lbl_804CA6F0;
    lbl_80387768[2].id = lbl_804CA5BC;
    lbl_80387768[3].id = lbl_804CA6F8;
}

}
