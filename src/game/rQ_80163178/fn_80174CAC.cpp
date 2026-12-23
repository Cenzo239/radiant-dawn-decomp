/* fn_80174CAC (0x2E4): AI: move the acting unit to the best tile in its move range, when it has no target (names
 * guessed). The action is armed again (fn_800453CC, fn_800453FC) and the danger grid set up (fn_80166720); while the
 * tiles are looked at, the unit's move is raised to the action's byte 0x15, as in fn_8015FCAC. Every free tile in
 * range is scored with fn_8015804C and the unit moves to the best one (fn_80160610 action 1); without any, the
 * action is cleared (fn_8004559C).
 *
 * What made it exact: the action is used through a named pointer `act`. It finds no saved register and, being a
 * constant address, is built again with lis/addi at every use instead of living on the stack. `d` and `x0` are
 * declared before `y1`: they are the two locals that go to the stack, in that order. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
#define MOVE_BONUS(u) (*((u8*)(u) + 0x116)) /* added to the unit's move */
#define MOVE_DIFF(u) (*((u8*)(u) + 0x3BB))  /* the same difference, kept for the AI */
extern "C" {
void fn_80163010(AiCfg*, Unit*);
void* memset(void*, int, u32);
void fn_800453CC(AiAct*);
void fn_800453FC(AiAct*);
void fn_80171188(Unit*);
void fn_80166720(Unit*);
void fn_80165F94(Unit*, int, int);
s8 fn_8012408C(Unit*);
int fn_801658E4(Unit*, s8, s8);
int fn_8015804C(Unit*, int, int);
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
void fn_8004559C(AiAct*, int);

u8 fn_80174CAC(void) {
    AiAct* act = &lbl_803CA870;
    Unit* u;
    Map* m = &lbl_803EC898;
    int best = 0x80000000;
    int bx;
    int by;
    int ux;
    int uy;
    int rng;
    int d;
    int x0;
    int x1;
    int y;
    int x;
    int y1;
    u8 move;
    u = act->unit;
    u->m3D0[0] = 0x40;
    u->b3BC = 0;
    fn_80163010(&lbl_804183F0, u);
    lbl_804183F0.done = 0;
    memset(lbl_804183F0.res, 0, 0x14);
    fn_800453CC(act);
    fn_800453FC(act);
    fn_80171188(u);
    fn_80166720(u);
    move = act->pad15;
    d = move - fn_8012408C(u);
    MOVE_BONUS(u) = d + MOVE_BONUS(u);
    MOVE_DIFF(u) = d;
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
                if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !fn_801658E4(u, (s8)x, (s8)y)) {
                    u8 t = m->ter[0][(s8)x + (s8)y * 0x40];
                    if (t == 0 || t == u->tid) {
                        int s = fn_8015804C(u, x, y);
                        if (s > best) {
                            best = s;
                            bx = x;
                            by = y;
                        }
                    }
                }
            }
        }
    }
    MOVE_BONUS(u) -= d;
    MOVE_DIFF(u) = 0;
    if (best > (int)0x80000000) {
        fn_80160610(1, (s8)bx, (s8)by, 0, (s8)bx, (s8)by, -1, 0, 0);
    } else {
        fn_8004559C(act, 0);
    }
    return lbl_804183F0.done;
}
}
