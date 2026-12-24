/* Walk the flood-fill cost grid back to a move path, picking a random direction on ties. */
#include "game/rH_80112B48/map.h"
#pragma auto_inline off
extern "C" {
extern int fn_80089C88(int);

static inline void CostE(Map* m, int x, int y, u16* r) {
    if ((s8)x < m->x1 - 1 && !(m->flags[(s8)(x + 1) + (s8)y * 0x40] & 0x10)) {
        *r = m->cur[(s8)(x + 1) + (s8)y * 0x40];
    } else {
        *r = 0xffff;
    }
}
static inline void CostW(Map* m, int x, int y, u16* r) {
    if ((s8)x > m->x0 && !(m->flags[(s8)(x - 1) + (s8)y * 0x40] & 0x20)) {
        *r = m->cur[(s8)(x - 1) + (s8)y * 0x40];
    } else {
        *r = 0xffff;
    }
}
static inline void CostS(Map* m, int x, int y, u16* r) {
    if ((s8)y < m->y1 - 1 && !(m->flags[(s8)x + (s8)(y + 1) * 0x40] & 0x80)) {
        *r = m->cur[(s8)x + (s8)(y + 1) * 0x40];
    } else {
        *r = 0xffff;
    }
}
static inline void CostN(Map* m, int x, int y, u16* r) {
    if ((s8)y > m->y0 && !(m->flags[(s8)x + (s8)(y - 1) * 0x40] & 0x40)) {
        *r = m->cur[(s8)x + (s8)(y - 1) * 0x40];
    } else {
        *r = 0xffff;
    }
}

/* Reverse the path that ends at e into start, 0x40 terminated. */
static inline void PathEnd(u8* e, u8* start) {
    u8 buf[0x100];
    u8* q = buf;
    u8* w = start;
    u8* t;
    while (e > start) {
        *q++ = *--e;
    }
    *q = 0x40;
    t = buf;
    while (*t != 0x40) {
        *w++ = *t++;
    }
    *w = 0x40;
}

#pragma push
#pragma use_lmw_stmw on
u8* fn_80116680(Map* m, u8* p, int x, int y) {
    static u8 dirs[4] = {1, 2, 4, 8}; /* path codes: east, west, north, south (the order of cost) */
    u8* path = p;
    u8 tmp[8];
    int mv;
    while ((s16)m->cur[(s8)x + (s8)y * 0x40] != 0) {
        u16 cost[4];
        u16 mn;
        u8 n;
        CostE(m, x, y, &cost[0]);
        CostW(m, x, y, &cost[1]);
        CostS(m, x, y, &cost[3]);
        CostN(m, x, y, &cost[2]);
        mn = 0xffff;
        n = 0;
        for (int i = 0; i < 4; i++) {
            if (mn > cost[i]) mn = cost[i];
        }
        for (int i = 0; i < 4; i++) {
            if (mn == cost[i]) tmp[n++] = dirs[i];
        }
        switch (n) {
        case 1:
            mv = tmp[0];
            break;
        case 2:
        case 3:
        case 4:
            mv = tmp[fn_80089C88(n)];
            break;
        }
        *p++ = mv;
        switch (mv) {
        case 1:
            x++;
            break;
        case 2:
            x--;
            break;
        case 8:
            y++;
            break;
        case 4:
            y--;
            break;
        }
    }
    PathEnd(p, path);
    return path;
}
#pragma pop
}
