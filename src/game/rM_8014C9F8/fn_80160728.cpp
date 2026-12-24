/* AI: boss script commands (CP_*), 80160728..80161E04. */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

struct AiCmd {
    int op;
    int a;
    int b;
    int c;
    int d;
    u32 fl;
    u32 x;
    u32 y;
    u32 z;
    u32 w;
};

struct Fn4 {
    void* vt;
    Unit* u;
    u32 x;
    u8 k;
};

struct AiActX {
    u8 pad[0x18];
    int arg[4];  /* 0x18 */
};

extern "C" {

#if TARGET_PC
extern FE10_PROTO u8* fn_80076F54(p32arg);
extern FE10_PROTO p32ret fn_80077064(p32arg);
#else
extern u8* fn_80076F54(u32);
extern u32 fn_80077064(u32);
#endif
extern int fn_80155090(void*, void*, const char*, u8);
extern FilterVt lbl_803872B8[1];
extern FilterVt lbl_803872C8[1];

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_803870A8[4][5];
extern const char* lbl_803870F8[4][16];
#else
/* Unit groups of the chapters that two of the commands bring onto the map. The rows are for the difficulties (the byte
 * +0x11 of fn_80060728): the harder ones, 1 and 2, use the groups whose names end in _h. */
#pragma push
#pragma readonly_strings on
/* CP_ASTARTESMNSPRT: the spirits; the one of the four groups that is nearest */
const char* lbl_803870A8[4][5] = {
    {"bmap0407e_zoen_1_n", "bmap0407e_zoen_2_n", "bmap0407e_zoen_3_n", "bmap0407e_zoen_4_n", NULL},
    {"bmap0407e_zoen_1_h", "bmap0407e_zoen_2_h", "bmap0407e_zoen_3_h", "bmap0407e_zoen_4_h", NULL},
    {"bmap0407e_zoen_1_h", "bmap0407e_zoen_2_h", "bmap0407e_zoen_3_h", "bmap0407e_zoen_4_h", NULL},
    {"bmap0407e_zoen_1_n", "bmap0407e_zoen_2_n", "bmap0407e_zoen_3_n", "bmap0407e_zoen_4_n", NULL},
};
/* CP_IZCASMNDUDLAGUZ: the laguz; the command gives the number of the group, four for each place z01..z04 */
const char* lbl_803870F8[4][16] = {
    {"bmap0406_z01_1_n", "bmap0406_z01_2_n", "bmap0406_z01_3_n", "bmap0406_z01_4_n",
     "bmap0406_z02_1_n", "bmap0406_z02_2_n", "bmap0406_z02_3_n", "bmap0406_z02_4_n",
     "bmap0406_z03_1_n", "bmap0406_z03_2_n", "bmap0406_z03_3_n", "bmap0406_z03_4_n",
     "bmap0406_z04_1_n", "bmap0406_z04_2_n", "bmap0406_z04_3_n", "bmap0406_z04_4_n"},
    {"bmap0406_z01_1_h", "bmap0406_z01_2_h", "bmap0406_z01_3_h", "bmap0406_z01_4_h",
     "bmap0406_z02_1_h", "bmap0406_z02_2_h", "bmap0406_z02_3_h", "bmap0406_z02_4_h",
     "bmap0406_z03_1_h", "bmap0406_z03_2_h", "bmap0406_z03_3_h", "bmap0406_z03_4_h",
     "bmap0406_z04_1_h", "bmap0406_z04_2_h", "bmap0406_z04_3_h", "bmap0406_z04_4_h"},
    {"bmap0406_z01_1_h", "bmap0406_z01_2_h", "bmap0406_z01_3_h", "bmap0406_z01_4_h",
     "bmap0406_z02_1_h", "bmap0406_z02_2_h", "bmap0406_z02_3_h", "bmap0406_z02_4_h",
     "bmap0406_z03_1_h", "bmap0406_z03_2_h", "bmap0406_z03_3_h", "bmap0406_z03_4_h",
     "bmap0406_z04_1_h", "bmap0406_z04_2_h", "bmap0406_z04_3_h", "bmap0406_z04_4_h"},
    {"bmap0406_z01_1_n", "bmap0406_z01_2_n", "bmap0406_z01_3_n", "bmap0406_z01_4_n",
     "bmap0406_z02_1_n", "bmap0406_z02_2_n", "bmap0406_z02_3_n", "bmap0406_z02_4_n",
     "bmap0406_z03_1_n", "bmap0406_z03_2_n", "bmap0406_z03_3_n", "bmap0406_z03_4_n",
     "bmap0406_z04_1_n", "bmap0406_z04_2_n", "bmap0406_z04_3_n", "bmap0406_z04_4_n"},
};
#pragma pop
#endif

/* the names in the functions are one pool of read-only strings, behind those of the tables */
#pragma pool_strings on
#pragma readonly_strings on

int fn_80160728(Unit* u, AiCmd* c) {
    fn_80160610(0x50, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = fn_80076F54(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int fn_801607BC(Unit* u, AiCmd* c) {
    fn_80160610(0x51, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = fn_80076F54(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int fn_80160850(Unit* u, AiCmd* c) {
    fn_80160610(0x52, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = fn_80076F54(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int fn_801608E4(Unit* u, AiCmd* c) {
    fn_80160610(0x5E, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = fn_80076F54(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int fn_80160978(Unit* u, AiCmd* c) {
    fn_80160610(0x5F, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = fn_80076F54(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int fn_80160A0C(Unit* u, AiCmd* c) {
    u32 x;
    if (c->y != 0) {
        x = fn_80077064(c->y);
    } else {
        x = 0;
    }
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    Fn2 g;
    void* s;
    f1.u = u;
    f1.vt = lbl_80387308;
    f3.u = u;
    f3.vt = lbl_803872C8;
    f3.x = x;
    f3.k = 3;
    f2.u = u;
    f2.vt = lbl_803872B8;
    f2.x = x;
    f2.k = 1;
    if (x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (c->fl & 1) {
            s = &f2;
        }
    }
    g.vt = lbl_80387338;
    lbl_804183F0.flags |= 2;
    g.u = u;
    fn_80155090(s, &g, "IID_JOG_SP", 0x53);
    lbl_804183F0.flags &= ~2;
    return 0;
}

int fn_80160B10(Unit* u, AiCmd* c) {
    u32 x;
    if (c->y != 0) {
        x = fn_80077064(c->y);
    } else {
        x = 0;
    }
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    Fn2 g;
    void* s;
    f1.u = u;
    f1.vt = lbl_80387308;
    f3.u = u;
    f3.vt = lbl_803872C8;
    f3.x = x;
    f3.k = 3;
    f2.u = u;
    f2.vt = lbl_803872B8;
    f2.x = x;
    f2.k = 1;
    if (x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (c->fl & 1) {
            s = &f2;
        }
    }
    g.vt = lbl_80387338;
    lbl_804183F0.flags |= 2;
    g.u = u;
    fn_80155090(s, &g, "IID_JOG_SL", 0x54);
    lbl_804183F0.flags &= ~2;
    return 0;
}

int fn_80160C18(Unit* u, AiCmd* c) {
    u32 x;
    if (c->y != 0) {
        x = fn_80077064(c->y);
    } else {
        x = 0;
    }
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    Fn2 g;
    void* s;
    f1.u = u;
    f1.vt = lbl_80387308;
    f3.u = u;
    f3.vt = lbl_803872C8;
    f3.x = x;
    f3.k = 3;
    f2.u = u;
    f2.vt = lbl_803872B8;
    f2.x = x;
    f2.k = 1;
    if (x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (c->fl & 1) {
            s = &f2;
        }
    }
    g.vt = lbl_80387338;
    lbl_804183F0.flags |= 2;
    g.u = u;
    fn_80155090(s, &g, "IID_JOG_SD", 0x55);
    lbl_804183F0.flags &= ~2;
    return 0;
}

int fn_80160D20(Unit* u, AiCmd* c) {
    u32 x;
    if (c->y != 0) {
        x = fn_80077064(c->y);
    } else {
        x = 0;
    }
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    Fn2 g;
    void* s;
    f1.u = u;
    f1.vt = lbl_80387308;
    f3.u = u;
    f3.vt = lbl_803872C8;
    f3.x = x;
    f3.k = 3;
    f2.u = u;
    f2.vt = lbl_803872B8;
    f2.x = x;
    f2.k = 1;
    if (x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (c->fl & 1) {
            s = &f2;
        }
    }
    g.vt = lbl_80387338;
    lbl_804183F0.flags |= 2;
    g.u = u;
    fn_80155090(s, &g, "IID_CEPHERAN_SL", 0x60);
    lbl_804183F0.flags &= ~2;
    return 0;
}

int fn_80160E28(Unit* u, AiCmd* c) {
    s8* p = (s8*)fn_80076F54(c->y);
    fn_80160610(0x5B, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[0];
    return 0;
}

int fn_80160EB0(Unit* u, AiCmd* c) {
    s8* p = (s8*)fn_80076F54(c->y);
    fn_80160610(0x5D, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[0];
    return 0;
}

int fn_80160F38(Unit* u, AiCmd* c) {
    s8* p = (s8*)fn_80076F54(c->y);
    fn_80160610(0x5C, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[1];
    return 0;
}

#define FOR_SIDE0(n)                               \
    {                                              \
        u8 tbl[0xC];                               \
        int i;                                     \
        fn_8010E41C(tbl, 0);                       \
        for (i = 1; i <= 0xFE; i++) {              \
            Unit* v = UnitGet(i);                  \
            if (v->person && tbl[v->team[8]]) {    \
                n++;                               \
            }                                      \
        }                                          \
    }

int fn_80160FC0(Unit* u) {
    int n = 0;
    FOR_SIDE0(n);
    if (n > 0x32) {
        return 0;
    }
    fn_80160610(0x56, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    return 0;
}

/* (the byte reads of both coordinates decide the order of the saved registers) */
int fn_80161A54(Unit* u, AiCmd* c) {
    int n = 0;
    FOR_SIDE0(n);
    if (n > 0x46) {
        return 0;
    }
    const u8* p = fn_80076F54(c->y);
    fn_80160610(0x5A, (s8)*(u8*)&u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[0];
    return 0;
}

extern void fn_80076D48(const char*, void*);
extern int fn_801612B4(Unit*, AiCmd*);
extern int fn_80161684(Unit*, AiCmd*);

void fn_80161BA4(void) {
    fn_80076D48("CP_ASTARTEWHLATK", (void*)fn_80160728);
    fn_80076D48("CP_ASTARTEWHLATKLT", (void*)fn_801607BC);
    fn_80076D48("CP_ASTARTEWHLATKDK", (void*)fn_80160850);
    fn_80076D48("CP_DHEGINHANSEAWHLATK", (void*)fn_801608E4);
    fn_80076D48("CP_CEPHERANWHLATKLT", (void*)fn_80160978);
    fn_80076D48("CP_ASTARTESNGLATK", (void*)fn_80160A0C);
    fn_80076D48("CP_ASTARTESNGLATKLT", (void*)fn_80160B10);
    fn_80076D48("CP_ASTARTESNGLATKDK", (void*)fn_80160C18);
    fn_80076D48("CP_CEPHERANSNGLATKLT", (void*)fn_80160D20);
    fn_80076D48("CP_ASTARTESLNCWAVE", (void*)fn_80160E28);
    fn_80076D48("CP_LEKAINSLNCWAVE", (void*)fn_80160EB0);
    fn_80076D48("CP_ASTARTEPRLYZWAVE", (void*)fn_80160F38);
    fn_80076D48("CP_ASTARTESMNSPRT", (void*)fn_80160FC0);
    fn_80076D48("CP_IZCASMNDUDLAGUZ", (void*)fn_80161A54);
    fn_80076D48("CP_ASTARTESPRTHEAL", (void*)fn_801612B4);
    fn_80076D48("CP_ASTARTESPRTHEALSP", (void*)fn_80161684);
}

extern void fn_80167704(u8*);
extern void fn_8010CC50(const char*, s8*, s8*); /* middle of a unit group */
extern void fn_80166720(Unit*);
extern u8* fn_80060728(void*);
extern u8 lbl_803CAB38[];

/* The group for CP_ASTARTESMNSPRT. */
#pragma push
#pragma use_lmw_stmw on
const char* fn_80161CD0(Unit* u) {
    const char* r;
    const char** p;
    int best;
    s8 x;
    s8 y;
    fn_80167704(u->team);
    r = NULL;
    p = lbl_803870A8[fn_80060728(lbl_803CAB38)[0x11]];
    best = 0xFFFF;
    for (; *p != NULL; p++) {
        fn_8010CC50(*p, &x, &y);
        if (lbl_803EC898.g3[x + y * 0x40] < best) {
            r = *p;
            best = lbl_803EC898.g3[x + y * 0x40];
        }
    }
    fn_80166720(u);
    return r;
}
#pragma pop

/* The group for CP_IZCASMNDUDLAGUZ. */
const char* fn_80161D98(void) {
    int i = ((AiActX*)&lbl_803CA870)->arg[0];
    const char* r = NULL;
    if (i >= 0 && (u32)i < 0x10) {
        r = lbl_803870F8[fn_80060728(lbl_803CAB38)[0x11]][i];
    }
    return r;
}

}
