/* fn_80163C8C (0x3D8): AI: move to the best free tile within reach that is a shelter tile or has a neighbour with
 * terrain flag 0x40, as long as its threat value (fn_801676D8) is at most `lim` (names guessed). The tile with the lowest
 * fn_80171378 value and then the lowest path cost wins. Sibling of fn_80164064 and fn_80164330, with the walk limited to
 * the unit's range as in fn_8016DC30.
 * Shape: the centre is `s16`, read straight from the unit; it finds no saved register, and a spilled s16 is reloaded with
 * lha between the byte load and its sign extension. The neighbour loop indexes lbl_8036B060, so its pointer is the
 * compiler's own strength-reduced temporary, coloured after the hoisted map rows. The final test reads the unit id
 * through an accessor, as in fn_80164064. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
struct Terrain {
    u8 pad0[8];
    u8* attr; /* 0x8: byte 6 != 0 for a shelter tile, byte 7 holds flag 0x40 */
};
extern "C" {
extern const s16 lbl_8036B060[4][2]; /* x, y offsets of the four neighbours */
extern u8 lbl_80387308[];            /* vtable of the tile filter */
void fn_80165F94(Unit*, int, int);
int fn_801658E4(Unit*, s8, s8);
u16 fn_801676D8(int, int);
int fn_80171378(int, int, Filt*);
void fn_8016F94C(Unit*, int, int, int, u16, int, int, int);
s8 fn_8012408C(Unit*);
int fn_8011799C(Map*, int, int);
u8 fn_80118098(Map*, int, int);
Terrain* fn_801181E8(Map*, int, int);
Terrain* fn_8010B240(u8);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
const s16 lbl_8036B060[4][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
#endif
}
static inline u8 UnitId(Unit* u) { return u->tid; }
/* terrain of the first neighbour that has flag 0x40, 0 when there is none */
static inline Terrain* ShelterNear(int x, int y) {
    Terrain* r = 0;
    u32 k;
    for (k = 0; k < 4; k++) {
        int xx = x + lbl_8036B060[k][0];
        int yy = y + lbl_8036B060[k][1];
        if (fn_8011799C(&lbl_803EC898, (s8)xx, (s8)yy)) {
            u8 t = fn_80118098(&lbl_803EC898, (s8)xx, (s8)yy);
            if (fn_8010B240(t)->attr[7] & 0x40) {
                r = fn_8010B240(t);
                break;
            }
        }
    }
    return r;
}
extern "C" u8 fn_80163C8C(Unit* u, u16 lim) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    } else {
        Map* m = &lbl_803EC898;
        int cb = 0x7FFFFFFF;
        int best = 0xFF;
        s16 bx;
        s16 by;
        s16 ux;
        s16 uy;
        int rng;
        int x0;
        int y;
        int x1;
        int y1;
        int x;
        Filt g;
        fn_80165F94(u, 6, -1);
        ux = u->x;
        uy = u->y;
        rng = fn_8012408C(u);
        x0 = ux - rng;
        if (x0 < lbl_803EC898.x0) {
            x0 = lbl_803EC898.x0;
        }
        y = uy - rng;
        if (y < lbl_803EC898.y0) {
            y = lbl_803EC898.y0;
        }
        x1 = ux + rng;
        if (x1 > lbl_803EC898.x1 - 1) {
            x1 = lbl_803EC898.x1 - 1;
        }
        y1 = uy + rng;
        if (y1 > lbl_803EC898.y1 - 1) {
            y1 = lbl_803EC898.y1 - 1;
        }
        for (; y <= y1; y++) {
            for (x = x0; x <= x1; x++) {
                if (rng >= ABS(ux - x) + ABS(uy - y)) {
                    if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !fn_801658E4(u, (s8)x, (s8)y) && ((Map*)&lbl_803EC898)->ter[0][(s8)x + (s8)y * 0x40] == 0) {
                        if (ShelterNear((s16)x, (s16)y) == 0) {
                            if (fn_801181E8(m, (s8)x, (s8)y)->attr[6] == 0) {
                                continue;
                            }
                        }
                        if (lim >= fn_801676D8((s8)x, (s8)y)) {
                            int c;
                            g.u = u;
                            g.vt = lbl_80387308;
                            c = fn_80171378((s16)x, (s16)y, &g);
                            if (c <= cb && m->curS[(s8)x + (s8)y * 0x40] < best) {
                                best = (u8)m->curS[(s8)x + (s8)y * 0x40];
                                bx = x;
                                cb = c;
                                by = y;
                            }
                        }
                    }
                }
            }
        }
        if (cb != 0x7FFFFFFF && m->ter[0][(s8)bx + (s8)by * 0x40] != UnitId(u)) {
            fn_8016F94C(u, bx, by, 1, 0xFFFF, 0, 0, -1);
        }
        return lbl_804183F0.done;
    }
}
