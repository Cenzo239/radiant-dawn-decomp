/* AI: the grids of the map that tell where a unit can go, the threat value of a tile, and parts of the turn order
 * (0x801658E4..0x801689C8 is one original file; these are its functions that have no file of their own).
 * `k` is the grid to fill, `range` the movement, -1 for the unit's own. Names are guesses. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))

struct Cmp { int (*f)(u32, u32); };

extern "C" {
u8* fn_8010B240(u8);                         /* terrain by its number */
void fn_80114888(Map*, int);                 /* make a grid the current one */
void fn_801151BC(Map*, Unit*);               /* terrain costs of a unit */
void fn_8011540C(Map*, void* job);           /* terrain costs of a job */
void fn_8011567C(Map*, void* team);          /* tiles closed by the enemies of an army, 0 = none */
void fn_80115658(Map*, int, int);            /* cost of one kind of terrain */
void fn_80115764(Map*, int, int, u16 range); /* fill the current grid with the costs from a tile */
void fn_80114B44(Map*, int, int);
void fn_80115DEC(Map*, int, int, u8, u8);
#if TARGET_PC
FE10_PROTO void fn_80116098(Map*, int, int, p32arg, p32arg);
#else
void fn_80116098(Map*, int, int, u8, u8);
#endif
s8 fn_8012408C(Unit*); /* movement */
int fn_8012B868(Unit*, u8*);
u8 fn_801107C0(u8*, Unit*);

void fn_801659F4(int x, int y, void* job, int k, int range) {
    fn_80114888(&lbl_803EC898, k);
    fn_8011540C(&lbl_803EC898, job);
    fn_8011567C(&lbl_803EC898, 0);
    fn_80115764(&lbl_803EC898, (s8)x, (s8)y, range);
}

void fn_80165A64(int x, int y, void* job, int k, int range) {
    fn_80114888(&lbl_803EC898, k);
    fn_8011540C(&lbl_803EC898, job);
    fn_8011567C(&lbl_803EC898, 0);
    fn_80115764(&lbl_803EC898, (s8)x, (s8)y, range);
}

void fn_80165AD4(int x, int y, void* job, void* team, int k, int range) {
    fn_80114888(&lbl_803EC898, k);
    fn_8011540C(&lbl_803EC898, job);
    fn_8011567C(&lbl_803EC898, team);
    fn_80115764(&lbl_803EC898, (s8)x, (s8)y, range);
}

void fn_80165B48(s8 x, s8 y, Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    fn_80114888(m, k);
    fn_801151BC(m, u);
    fn_8011567C(m, 0);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 0x10) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 8) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 1) {
                fn_80115658(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = fn_8012408C(u);
    }
    fn_80115764(m, x, y, range);
}

void fn_80165CB0(s8 x, s8 y, Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    fn_80114888(m, k);
    fn_801151BC(m, u);
    fn_8011567C(m, u->team);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 0x10) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 8) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 1) {
                fn_80115658(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = fn_8012408C(u);
    }
    fn_80115764(m, x, y, range);
}

void fn_80165E18(Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    fn_80114888(m, k);
    fn_801151BC(m, u);
    fn_8011567C(m, 0);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 0x10) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 8) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 1) {
                fn_80115658(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = fn_8012408C(u);
    }
    fn_80115764(m, u->x, (s8)*(u8*)&u->y, range);
}

void fn_80165F94(Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    fn_80114888(m, k);
    fn_801151BC(m, u);
    fn_8011567C(m, u->team);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 0x10) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 8) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 1) {
                fn_80115658(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = fn_8012408C(u);
    }
    fn_80115764(m, u->x, (s8)*(u8*)&u->y, range);
}

void fn_80166110(Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    fn_80114888(m, k);
    fn_801151BC(m, u);
    fn_80115658(m, 0xb6, 1);
    fn_80115658(m, 0xb0, 1);
    fn_8011567C(m, 0);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 0x10) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 8) {
                fn_80115658(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
            if ((*(u8**)(fn_8010B240(i) + 8))[7] & 1) {
                fn_80115658(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = fn_8012408C(u);
    }
    fn_80115764(m, u->x, (s8)*(u8*)&u->y, range);
}

void fn_801663E0(int x, int y, int a, int r, int k) {
    Map* m = &lbl_803EC898;
    int x0, y0, x1, y1;
    int yy;
    fn_80114B44(m, 9, 0);
    fn_80114888(m, k);
    fn_80115DEC(m, (s8)x, (s8)y, (u8)a, (u8)r);
    x0 = x - r;
    if (x0 < m->x0) {
        x0 = m->x0;
    }
    y0 = y - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = x + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = y + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(x - xx) + ABS(y - yy)) {
                if (m->curS[(s8)xx + (s8)yy * 0x40] >= 0 && m->g4[(s8)xx + (s8)yy * 0x40] == 0) {
                    m->curS[(s8)xx + (s8)yy * 0x40] = -1;
                }
            }
        }
    }
}

void fn_80166580(int x, int y, int a, int r, int k) {
    Map* m = &lbl_803EC898;
    int x0, y0, x1, y1;
    int yy;
    fn_80114B44(m, 9, 0);
    fn_80114888(m, k);
    fn_80116098(m, (s8)x, (s8)y, (u8)a, (u8)r);
    x0 = x - r;
    if (x0 < m->x0) {
        x0 = m->x0;
    }
    y0 = y - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = x + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = y + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(x - xx) + ABS(y - yy)) {
                if (m->curS[(s8)xx + (s8)yy * 0x40] >= 0 && m->g4[(s8)xx + (s8)yy * 0x40] == 0) {
                    m->curS[(s8)xx + (s8)yy * 0x40] = -1;
                }
            }
        }
    }
}

/* threat value of a tile, from the grid that fn_80166720 and fn_80167704 build */
u16 fn_801676D8(int x, int y) {
    return lbl_803EC898.g3[(s8)x + (s8)y * 0x40];
}

u32 fn_80167E94(Unit* u) {
    Inv* p = u->inv;
    u8* it;
    u32 r = 0x3C;
    int i;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !(it = p->item)) break;
        if (fn_8012B868(u, it)) {
            u32 w = *(u32*)(it + 0x3C);
            if (w & 0x10) {
                if (r > 0x14) r = 0x14;
            } else if (w & 3) {
                if (fn_801107C0(it, u) > 1) {
                    if (r > 0x28) r = 0x28;
                } else {
                    if (r > 0x32) r = 0x32;
                }
            }
        }
    }
    return r;
}

/* order of the units in the turn: by the value of fn_80167F5C, stored at 0x3AC */
int fn_801681C4(Unit* a, Unit* b) {
    return *(u32*)((u8*)a + 0x3AC) < *(u32*)((u8*)b + 0x3AC);
}

/* median of three of the sorts in fn_801681E0.cpp */
void fn_801688D0(u32* a, u32* b, u32* c, Cmp* f) {
    BOOL x = !f->f(*c, *a);
    BOOL y = !f->f(*b, *c);
    if (x && y) {
        return;
    }
    if (!x && !y) {
        u32 t = *a;
        *a = *b;
        *b = t;
        return;
    }
    if (f->f(*b, *a)) {
        u32 t = *a;
        *a = *b;
        *b = t;
    }
    if (x) {
        u32 t = *b;
        *b = *c;
        *c = t;
    } else {
        u32 t = *a;
        *a = *c;
        *c = t;
    }
}

}
