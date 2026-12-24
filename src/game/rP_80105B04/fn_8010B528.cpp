#include "game/rP_80105B04/rp.h"
#include "game/rP_80105B04/u_8010B46C.h"
/* The deployment record: the names and flags of its items and skills, the test of a start position, the reader. */
struct DisposRec {
    u16 a0, a2;
    void* pid, *jid;  /* 0x04 */
    u8 xc, xd, xe, xf, x10, x11;
    u8 pad12[2];
    void* items[7];   /* 0x14: names with their flags behind them ("IID_.../D") */
    void* skills[5];  /* 0x30: the same */
    void* p44, *p48, *p4c, *p50, *p54;
    u8 x58[8];
    u8 x60, x61, x62, x63, x64, x65, x66, x67;
};
extern "C" {
char* strcpy(char* a, const char* b);

/* The name of the last item asked for, without its flags. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_803EC2D8[0x20];
#else
char lbl_803EC2D8[0x20];
#endif
char* fn_8010B528(DisposRec* r, int i) {
    char* p;
    if (r->items[i]) {
        strcpy(lbl_803EC2D8, (const char*)r->items[i]);
        p = lbl_803EC2D8;
        while (*p) {
            if (*p == '/') {
                *p = 0;
                break;
            }
            p++;
        }
        return lbl_803EC2D8;
    }
    return 0;
}
u8 fn_8010B5AC(DisposRec* r, int i) {
    u8 f = 0;
    char buf[0x20];
    char* p;
    if (r->items[i]) {
    strcpy(buf, (const char*)r->items[i]);
    p = buf;
    while (*p) {
        if (*p == '/') {
            switch (p[1]) {
            case 'D': f |= 1; break;
            case '2': f |= 2; break;
            case 'L': f |= 4; break;
            case 'S': f |= 8; break;
            }
        }
        p++;
    }
    }
    return f;
}
/* The name of the last skill asked for, without its flags. */
#if TARGET_PC
extern char lbl_803EC2F8[0x20];
#else
char lbl_803EC2F8[0x20];
#endif
char* fn_8010B6D8(DisposRec* r, int i) {
    char* p;
    if (r->skills[i]) {
        strcpy(lbl_803EC2F8, (const char*)r->skills[i]);
        p = lbl_803EC2F8;
        while (*p) {
            if (*p == '/') {
                *p = 0;
                break;
            }
            p++;
        }
        return lbl_803EC2F8;
    }
    return 0;
}
u8 fn_8010B75C(DisposRec* r, int i) {
    u8 f = 0;
    char buf[0x20];
    char* p;
    if (r->skills[i]) {
    strcpy(buf, (const char*)r->skills[i]);
    p = buf;
    while (*p) {
        if (*p == '/') {
            switch (p[1]) {
            case 'F': f |= 1; break;
            case 'N': f |= 2; break;
            }
        }
        p++;
    }
    }
    return f;
}

struct MapHdr { int w, h; u8 pad[0x30000]; };
struct UnitP {
    u8 pad[0x108];
    u64 flags;
};
struct Tile { u8 pad[8]; u8* obj; };
struct Tgt { u8 pad[0xA]; s8 x, y; };
extern MapHdr lbl_803EC898;
extern u8 lbl_803CB770[];
int fn_80117A0C(void* u, s8 x, s8 y);
Tile* fn_801181E8(void* m, s8 x, s8 y);
#if TARGET_PC
FE10_PROTO struct Trap * fn_80066130(void* m, s8 x, s8 y, int k);
#else
int fn_80066130(void* m, s8 x, s8 y, int k);
#endif
#if TARGET_PC
FE10_PROTO p32ret fn_8012CF28(int x, int y);
#else
int fn_8012CF28(int x, int y);
#endif

#pragma use_lmw_stmw on
int fn_8010B7F8(UnitP* u, int x, int y, u32 t, int n, Tgt** list) {
    int i;
    int r;
    if (x < 0 || y < 0 || x >= lbl_803EC898.w || y >= lbl_803EC898.h) return 0;
    if (t != fn_80117A0C(&lbl_803EC898, x, y)) return 0;
    if (list) {
        for (i = 0; i < n; i++) {
            if (x == (*list)->x && y == (*list)->y) return 0;
            list++;
        }
    }
    if (fn_801181E8(&lbl_803EC898, x, y)->obj[7] & 1) return 0;
    if (fn_80066130(lbl_803CB770, x, y, 0xC)) return 0;
    u->flags |= 0x800000000ULL;
    r = fn_8012CF28(x, y);
    u->flags &= ~0x800000000ULL;
    return r == 0;
}

#define R8() fn_80109A18(s)
#define R32() fn_80109A88(s)
u16 fn_80109A2C(u8** s);
u8 fn_80109A18(u8** s);
#if TARGET_PC
FE10_PROTO ptr32<void> fn_80109A88(u8** s);
#else
void* fn_80109A88(u8** s);
#endif
u8 fn_801194FC(void* s);

void fn_8010BCBC(u8** s, DisposRec* r, u8 id, int kind) {
    int i;
    switch (kind) {
    case 7:
        r->a0 = fn_80109A2C(s);
        r->a2 = fn_80109A2C(s);
        r->pid = R32();
        r->jid = R32();
        r->xe = R8();
        r->xf = R8();
        r->x10 = R8();
        r->x11 = R8();
        r->xd = R8();
        r->xc = R8();
        r->x60 = R8();
        r->x63 = R8();
        r->x58[0] = R8();
        r->x58[1] = R8();
        r->x58[2] = R8();
        r->x58[3] = R8();
        r->x58[4] = R8();
        r->x58[5] = R8();
        r->x58[6] = R8();
        r->x58[7] = R8();
        r->x62 = R8();
        r->x65 = R8();
        r->x66 = R8();
        R8();
        r->x64 = fn_801194FC(R32());
        for (i = 0; i < 7; i++) r->items[i] = R32();
        for (i = 0; i < 5; i++) r->skills[i] = R32();
        r->p44 = R32();
        r->p48 = R32();
        r->p4c = R32();
        r->p50 = R32();
        r->x61 = 0;
        r->p54 = R32();
        if (r->p54 == 0) r->p54 = (void*)"SEQ_SAFETYMOVE";
        break;
    default:
        break;
    }
    *s = (u8*)(((u32)*s + 3) & ~3);
    r->x67 = id;
}
}
