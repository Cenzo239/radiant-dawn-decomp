/* Affinities ("divine") and supports ("reliance"), 8011936C..80119DC8. The other functions of the original file
 * are in fn_801197F4.cpp and fn_80119BB4.cpp; its variables are in u_8011936C.h. */
#include "game/rH_80112B48/types.h"
#include "game/rH_80112B48/u_8011936C.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the string pool of the file is .rodata (lbl_803687C8) */

extern "C" {

extern char* fn_800D0864(void*);
extern int fn_80291188(const char*, const char*);
extern void* fn_80077064(const char*);
extern int fn_80109A50(void*);
#if TARGET_PC
/* host: returns the 32-bit value (a window offset) in w0; ptr32 widens it */
extern FE10_P32(char) fn_80109A88(void*);
#else
extern char* fn_80109A88(void*);
#endif
extern int fn_80109A18(void*);
extern void* fn_80060728(void*);
extern int fn_800607E4(void*);
extern u8 lbl_803CAB38[];
extern u32 lbl_804CB700;
int fn_801194FC(char*);

/* Reader for saves: +4 is the cursor. */
struct Reader {
    u8 pad0[4];
    u8* cur;
};

extern int fn_8008A1A0(Reader*);
extern int fn_8008A1B4(Reader*);
extern int fn_8008A1DC(Reader*);
extern void fn_8008A5AC(void*, u8);
extern void fn_8008A5C0(void*, int);
extern void fn_8008A5E4(void*, int);
extern void* fn_80244470(void*, int);
extern void* fn_8010B1B4(int);
extern u8* fn_8010B1D8(void*);
extern void fn_8012EAB4(void*, int, int);
extern int fn_8012E9B4(void*, void*);
extern void* lbl_804CBFC8;

/* Read the affinity table: pairs of affinity names, each with two values. */
void fn_8011936C(void) {
    void* r;
    int n;
    Aff* e;
    int i;
    r = fn_80077064("DivineParam");
    n = fn_80109A50(&r);
    e = &lbl_80412B18[0][0];
    for (i = 0; i < n; i++) {
        e->a = fn_801194FC(fn_80109A88(&r));
        e->b = fn_801194FC(fn_80109A88(&r));
        e->c = fn_80109A18(&r);
        e->d = fn_80109A18(&r);
        e++;
#if TARGET_PC
        r = (void*)((FE10_PTRINT(r) + 3) & ~3);
#else
        r = (void*)(((u32)r + 3) & ~3);
#endif
    }
}

struct Aff2 {
    u8 pad0[4];
    u8 v4, v5, v6, v7, v8, v9;
};

void fn_80119424(Aff2* d, u32 x, u32 y) {
    Aff* e;
    int i;
    int j;
    d->v9 = 0;
    d->v8 = 0;
    d->v7 = 0;
    d->v6 = 0;
    d->v5 = 0;
    d->v4 = 0;
    if (lbl_804CB700 & 0x40000) {
        return;
    }
    if (((u8*)fn_80060728(lbl_803CAB38))[0x11] == 2) {
        return;
    }
    e = &lbl_80412B18[0][0];
    for (i = 0; i < 8; i++, e += 8) {
        if (e->a == x) {
            for (j = 0; j < 8; j++, e++) {
                if (e->b == y) {
                    d->v6 = e->c;
                    d->v7 = e->d;
                    return;
                }
            }
            return;
        }
    }
}

/* Affinity id of its name. */
int fn_801194FC(char* s) {
    if (s == 0) {
        return -1;
    }
    if (fn_80291188(s, "invalid") == 0) {
        return -1;
    }
    if (fn_80291188(s, "fire") == 0) {
        return 1;
    }
    if (fn_80291188(s, "thunder") == 0) {
        return 2;
    }
    if (fn_80291188(s, "wind") == 0) {
        return 3;
    }
    if (fn_80291188(s, "water") == 0) {
        return 4;
    }
    if (fn_80291188(s, "dark") == 0) {
        return 5;
    }
    if (fn_80291188(s, "light") == 0) {
        return 6;
    }
    if (fn_80291188(s, "heaven") == 0) {
        return 7;
    }
    return fn_80291188(s, "telius") ? 0 : 8;
}

/* The text of an affinity, by its message id. */
char* fn_80119640(u32 k) {
    const char* s;
    switch (k) {
    case 1:
        s = "MDV_FI";
        break;
    case 2:
        s = "MDV_TH";
        break;
    case 3:
        s = "MDV_WD";
        break;
    case 4:
        s = "MDV_WAT";
        break;
    case 5:
        s = "MDV_D";
        break;
    case 6:
        s = "MDV_LIT";
        break;
    case 7:
        s = "MDV_HV";
        break;
    case 8:
        s = "MDV_TELI";
        break;
    case 0:
    default:
        s = "MDV_N";
        break;
    }
    return fn_800D0864((void*)s);
}

int fn_801196F0(u32 k) {
    switch (k) {
    case 0:
        return 0;
    case 1:
        return 6;
    case 2:
        return 8;
    case 3:
        return 7;
    case 4:
        return 3;
    case 5:
        return 5;
    case 6:
        return 4;
    case 7:
        return 1;
    case 8:
        return 2;
    }
    return 0;
}

void fn_80119760(Aff2* d) {
    d->v4 = (s8)(u8)(d->v4 + 1) >> 1;
    d->v5 = (s8)(u8)(d->v5 + 1) >> 1;
    d->v6 = (s8)(u8)(d->v6 + 1) >> 1;
    d->v7 = (s8)(u8)(d->v7 + 1) >> 1;
    d->v8 = (s8)(u8)(d->v8 + 1) >> 1;
    d->v9 = (s8)(u8)(d->v9 + 1) >> 1;
}

/* RelianceData: a character and those it can have a support with. */
#if TARGET_PC
/* host: RelianceData is used in place in the file: big-endian fields */
struct SupItem {
    FE10_BP32(void) pid;
    u8 flag;
    u8 val;
};

struct SupData {
    FE10_BP32(void) pid;
    FE10_BE32 count;
    SupItem e[1];
};
#else
struct SupItem {
    void* pid;
    u8 flag;
    u8 val;
};

struct SupData {
    void* pid;
    int count;
    SupItem e[1];
};
#endif

void fn_801198C8(SupData* p, int n) {
    int j;
    SupData* q;
    int i;
    lbl_804CB808 = (SupCfg*)fn_80077064("RelianceParam");
    for (i = 0; i < n; i++) {
        q = p;
        for (j = 0; j < p->count; j++) {
            if (q->e[0].pid) {
                q->e[0].pid = fn_8010B1D8(q->e[0].pid);
            }
            q = (SupData*)((u8*)q + 8);
        }
#if TARGET_PC
        /* person struct +0xdc is a 32-bit pointer slot */
        *(FE10_P32(SupData)*)(fn_8010B1D8(p->pid) + 0xdc) = p;
#else
        *(SupData**)(fn_8010B1D8(p->pid) + 0xdc) = p;
#endif
        p = (SupData*)&p->e[p->count];
    }
}

struct UnitH {
    u8 pad0[0xEC];
    u8* ec;
};

void fn_8011996C(UnitH* a, UnitH* b, int k) {
    if (*(void**)(a->ec + 0xdc) && *(void**)(b->ec + 0xdc)) {
        SupCfg* c;
        s8 idx = fn_8012E9B4(a, b);
        if (idx >= 0) {
            int v;
            c = lbl_804CB808;
            switch (k) {
            case 0:
                if (fn_800607E4(lbl_803CAB38)) {
                    v = c->v5;
                } else {
                    v = c->v4;
                }
                break;
            case 1:
                v = c->v6;
                break;
            case 2:
                v = c->v7;
                break;
            case 3:
                v = c->v8;
                break;
            case 4:
                v = c->v9;
                break;
            case 5:
                v = c->vA;
                break;
            default:
                v = 0;
                break;
            }
            fn_8012EAB4(a, idx, (s8)v);
        }
    }
}

void fn_80119A88(UnitH* a, UnitH* b, int k) {
    if (*(void**)(a->ec + 0xdc) && *(void**)(b->ec + 0xdc)) {
        SupCfg* c;
        s8 idx = fn_8012E9B4(a, b);
        if (idx >= 0) {
            s8 idx2 = fn_8012E9B4(b, a);
            int v;
            s8 w;
            c = lbl_804CB808;
            switch (k) {
            case 0:
                if (fn_800607E4(lbl_803CAB38)) {
                    v = c->v5;
                } else {
                    v = c->v4;
                }
                break;
            case 1:
                v = c->v6;
                break;
            case 2:
                v = c->v7;
                break;
            case 3:
                v = c->v8;
                break;
            case 4:
                v = c->v9;
                break;
            case 5:
                v = c->vA;
                break;
            default:
                v = 0;
                break;
            }
            w = v;
            fn_8012EAB4(a, idx, w);
            fn_8012EAB4(b, idx2, w);
        }
    }
}

/* Save the support list: person ids (+0x1C) and level. */
void fn_80119C48(void* w) {
    SupEnt* e;
    int i;
    fn_8008A5E4(w, lbl_804CB80C);
    e = lbl_80412C18;
    for (i = 0; i < lbl_804CB80C; i++) {
        fn_8008A5C0(w, *(u16*)((u8*)e->a + 0x1c));
        fn_8008A5C0(w, *(u16*)((u8*)e->b + 0x1c));
        fn_8008A5AC(w, e->c);
        e++;
    }
}

static inline void* SupMap(void* map, int id) {
    return fn_8010B1D8(fn_80244470(map, (u16)id));
}

void fn_80119CD8(Reader* r) {
    SupEnt* e;
    void* map = lbl_804CBFC8;
    int i;
    lbl_804CB80C = fn_8008A1DC(r);
    e = lbl_80412C18;
    for (i = 0; i < lbl_804CB80C; i++) {
        if (map) {
            e->a = SupMap(map, fn_8008A1B4(r));
            e->b = SupMap(map, fn_8008A1B4(r));
        } else {
            e->a = fn_8010B1B4((u16)fn_8008A1B4(r));
            e->b = fn_8010B1B4((u16)fn_8008A1B4(r));
        }
        e->c = fn_8008A1A0(r);
        e++;
    }
}

}
