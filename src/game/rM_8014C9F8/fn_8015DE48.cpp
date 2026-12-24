/* AI scripts: CP_RANDOMREWARPMOVE (fn_8015DE48) and CP_SAFETYREWARPMOVE (fn_8015E238): the unit goes with its rewarp staff to
 * a tile in reach, a random one or the one that costs least. Argument x: list of tiles to choose from, NULL for all. */
#define fn_8012A088 fn_8012A088_u16
#include "game/rM_8014C9F8/ai.h"
#undef fn_8012A088
#include "game/rM_8014C9F8/u_80158C8C.h"
extern "C" void fn_8012A088(Unit*, int);
#define ABS(a) ((a) < 0 ? -(a) : (a))
struct Pt { s8 x, y; };
extern "C" {
#if TARGET_PC
extern void* lbl_804CB8B4;
#endif
extern u8 lbl_803E7320[];
extern int fn_80089C88(int);
extern void* fn_8010B228(const char*);
extern s8 fn_8012C9BC(Unit*, void*);
extern int fn_8012BB48(Unit*, void*);
extern u8 fn_80110940(Unit*);
extern void fn_801213D0(Unit*, int);
extern void fn_800CFB34(void*);
extern int fn_801658E4(Unit*, int, int);
extern u16 fn_801676D8(int, int);
extern int fn_8016D11C(Unit*);
#if TARGET_PC
extern FE10_PROTO void fn_800CFC50(void*, int, int, int, p32arg);
#else
extern void fn_800CFC50(void*, int, int, int, int);
#endif
extern Pt* fn_800CFD18(void*, int);
#if TARGET_PC
extern FE10_PROTO void fn_80129550(Unit*, ptr32<const void>);
#else
extern void fn_80129550(Unit*, int);
#endif

static inline BOOL InList(s16* p, s16 y, s16 x) {
    BOOL r = 0;
    for (; p[0] >= 0; p += 2) {
        if (x == p[0] && y == p[1]) {
            r = 1;
            break;
        }
    }
    return r;
}
#pragma pool_strings on
#pragma readonly_strings on /* lbl_8036AB58, the string pool of the original file */
#pragma use_lmw_stmw on
void fn_8015DE48(Unit* u) {
    
    s16* list;
    int rng;
    Map* m;
    int ux;
    int uy;
    int x1;
    int y;
    AiCmd* c;
    int x;
    int sl;
    AiCfg* cfg;
    void* it;
    int x0;
    int y1;

    m = &lbl_803EC898;
    cfg = &lbl_804183F0;
    c = lbl_804CB8B8;
    cfg->res[c->a] = 0;
    if (c->a > fn_80089C88(100)) {
        it = fn_8010B228("IID_REWARP");
        sl = fn_8012C9BC(u, it);
        if (sl >= 0 && fn_8012BB48(u, it)) {
            rng = 0;
            list = (s16*)c->x;
            if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
                fn_80114B44(m, 6, -1);
                fn_80114888(m, 6);
                m->cur[u->x + u->y * 0x40] = 0;
            } else {
                rng = (u8)fn_80110940(u);
                fn_801213D0(u, rng);
            }
            fn_800CFB34(lbl_803E7320);
            ux = u->x;
            uy = u->y;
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
                            u32 t = m->ter[0][(s8)x + (s8)y * 0x40];
                            if (t == 0 || t == u->padFC[0]) {
                                if (list == 0 || InList(list, y, x)) {
                                    if (ux != x || uy != y) {
                                        int mv = fn_8016D11C(u);
                                        if (fn_801676D8((s8)x, (s8)y) < mv) {
                                            fn_800CFC50(lbl_803E7320, (s8)x, (s8)y, 0, ((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40]);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (*(int*)lbl_803E7320 != 0) {
                Pt* q = fn_800CFD18(lbl_803E7320, fn_80089C88(*(int*)lbl_803E7320));
                int tx = q->x;
                int ty = q->y;
                if (ux != tx || uy != ty) {
                    if (sl >= 0 && sl < 7) {
                        fn_8012A088(u, sl);
                        sl = 0;
                    }
                    fn_80160610(0x10, ux, uy, u, tx, ty, sl, 0, 0);
                }
            }
        }
    }
    fn_80129550(u, lbl_804CB8B4);
}
void fn_8015E238(Unit* u) {
    
    int mvv;
    int dummy;
    s16* list;
    int rng;
    u16 bc;
    s16 bx;
    s16 by;
    int ux;
    int x1;
    void* it;
    int y;
    AiCmd* c;
    int x;
    AiCfg* cfg;
    Map* m;
    int sl;
    int uy;
    int x0;
    int y1;
    
    m = &lbl_803EC898;
    cfg = &lbl_804183F0;
    c = lbl_804CB8B8;
    cfg->res[c->a] = 0;
    if (c->a > fn_80089C88(100)) {
        it = fn_8010B228("IID_REWARP");
        sl = fn_8012C9BC(u, it);
        if (sl >= 0 && fn_8012BB48(u, it)) {
            rng = 0;
            list = (s16*)c->x;
            if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
                fn_80114B44(m, 6, -1);
                fn_80114888(m, 6);
                m->cur[u->x + u->y * 0x40] = 0;
            } else {
                rng = (u8)fn_80110940(u);
                fn_801213D0(u, rng);
            }
            bc = 0xFFFF;
            uy = u->y;
            ux = u->x;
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
                            u32 t = m->ter[0][(s8)x + (s8)y * 0x40];
                            if (t == 0 || t == u->padFC[0]) {
                                if (list == 0 || InList(list, y, x)) {
                                    int mv = fn_8016D11C(u);
                                    if (fn_801676D8((s8)x, (s8)y) < mv) {
                                        int k = ((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40];
                                        if (k < bc) {
                                            bx = x;
                                            by = y;
                                            bc = k;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (bc != 0xFFFF) {
                if (ux != bx || uy != by) {
                    if (sl >= 0 && sl < 7) {
                        fn_8012A088(u, sl);
                        sl = 0;
                    }
                    fn_80160610(0x10, ux, uy, u, (s8)bx, (s8)by, sl, 0, 0);
                }
            }
        }
    }
    fn_80129550(u, lbl_804CB8B4);
}
}
