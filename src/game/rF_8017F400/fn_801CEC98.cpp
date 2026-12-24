/* Updates the battle/skill state for the next event run. The second search is Find1 written in place:
   as an inline its cursor takes r3 and the kind r4; with function-level locals they swap as in the original. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
typedef struct EC { void* u; u8 x4, x5; s16 x6, x8, xA, xC, xE, x10, x12, x14, x16, x18, x1A, x1C, x1E; } EC;
typedef struct SKC {
    s8 x0; u8 x1; s16 x2, x4, x6; u8 x8, x9, xA, xB, xC; u8 padD; u16 xE[32]; EC x50[3]; s16 xB0;
} SKC;
typedef struct BQ { s16 i; u8 pad[2]; struct { u8 k; u8 p; s16 v; } e[1]; } BQ;
extern u8 lbl_803C8E80[0x1648];
#define Q ((BQ*)(lbl_803C8E80 + 0xDE0))
typedef struct UQ { u8 pad[0x3F0]; void* x3F0; u8 pad2[0x97]; u8 x48B; } UQ;
extern void fn_801CF3E4(SKC*);
static inline BOOL Is1(int k) {
 switch (k) {
 case 0x42: case 0x43: case 0x44: case 0x48: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x63: return 1;
 case 0x45: case 0x46: case 0x47: case 0x49: case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x61: case 0x62: default: return 0; }
}
static inline int Find1(SKC* s) { int n = s->xC; int i; for (i = 0; i < n; i++, s = (SKC*)((u8*)s + 2)) { if (Is1(s->xE[0])) return s->xE[0]; } return 0; }
static inline EC* EcI(u8* e, int i) { if (i < 0) return 0; return (EC*)e; }
static inline BOOL Dead(EC* e, void* v) {
    if (v) {
        if (e->x6 <= 0) return 1;
        if (e->xA <= 0) return 1;
    }
    return 0;
}
static inline void* UVal(EC* e) { return e->u ? ((UQ*)e->u)->x3F0 : 0; }
void fn_801CEC98(SKC* s) {
    s->x2 = -1;
    s->x4 = 0;
    fn_801CF3E4(s);
    {
    u8* e = (u8*)s + 0x50;
    int i;
    for (i = 0; i < 3; e += 0x20, i++) {
        s16 v = EcI(e, i)->xA;
        EcI(e, i)->x6 = v;
        EcI(e, i)->x8 = v;
        EcI(e, i)->xE = 0;
    }
    }
    {
    BQ* q = Q;
    for (;;) {
        int k = q->e[q->i].k;
        switch (k) {
        case 0: case 0x2A: goto done;
        case 9: {
            s16 v = q->e[q->i].v;
            s->x4 = v;
            s->x50[0].xA += v;
            s->x50[0].xE = v;
            break;
        }
        case 0x14: {
            s16 v = q->e[q->i].v;
            s->x4 = v;
            s->x50[1].xA += v;
            s->x50[1].xE = v;
            break;
        }
        case 0x6E: case 0x6F: case 0x70: s->x2 = k; break;
        }
        q->i++;
    }
    }
done:
    {
    void* v;
    s->x8 = (u32)(v = 0);
    if (s->x50[0].u) v = ((UQ*)s->x50[0].u)->x3F0;
    if (Dead(&s->x50[0], v)) s->x8 = 1;
    }
    if (Dead(&s->x50[1], UVal(&s->x50[1]))) s->x8 = 1;
    s->xA++;
    if (Find1(s) != 0) {
        int t;
        int k;
        int i;
        int n = s->xC;
        SKC* p = s;
        for (i = 0; i < n; i++, p = (SKC*)((u8*)p + 2)) {
            if (Is1(p->xE[0])) { k = p->xE[0]; goto found; }
        }
        k = 0;
found:
        switch (k) {
        case 0x42: t = 5; break;
        case 0x44: t = 2; break;
        case 0: t = 0; break;
        default: t = 1; break;
        }
        if (s->xB == t) s->xB = 1;
        else s->xB++;
    } else {
        s->xB = 0;
    }
    s->xB0 = Q->i;
}

}
