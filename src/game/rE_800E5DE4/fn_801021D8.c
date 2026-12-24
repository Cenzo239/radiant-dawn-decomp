#include "game/rE_800E5DE4/mapunit.h"
#include "game/rE_800E5DE4/mapstr.h"
#include "game/rE_800E5DE4/mapanim.h"
#include "game/rE_800E5DE4/mapproc.h"
#pragma auto_inline off

typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
typedef struct R21D8 { u8 pad[0x30]; MapUnit* u; u8 b34; u8 b35; u8 b36; } R21D8;

typedef struct Turn {
    u8 pad[0x30];
    MapUnit* u;  /* 0x30 */
    u8 pad34[4];
    s32 n;       /* 0x38 */
    s32 t;       /* 0x3C */
    u8 pad40[8];
    f32 from;    /* 0x48 */
    f32 to;      /* 0x4C */
    f32 target;  /* 0x50 */
} Turn;

/* Jump process (guessed), 8010403C..801045F4. */
typedef struct Jump {
    u8 pad[0x30];
    MapUnit* u; /* 0x30 */
    s16 dir;    /* 0x34 */
    u8 pad36[4];
    s16 x;      /* 0x3A */
    s16 y;      /* 0x3C */
    u8 pad3E[6];
    f32 f44;    /* 0x44 */
    f32 f48, f4C, f50; /* 0x48 */
    f32 f54, f58, f5C; /* 0x54 */
    f32 f60;    /* 0x60 */
    s16 t;      /* 0x64 */
    s16 dur;    /* 0x66 */
    s16 speed;  /* 0x68 */
    u8 b6A;
    u8 b6B;     /* 0x6B */
} Jump;

extern void fn_80104A70(void* a, void* b);
extern void fn_80104AA4(void* a, void* b);
extern void* fn_800893E4(void*, void*, Probe*);
extern void* fn_800811E4(void*, void*);
extern int fn_801220A0(MapUnit*);
extern int fn_800F4700(MapUnit*, char*);
extern void fn_800F6604(MapUnit*, char*);
extern void fn_80083DC4(void*, int);
extern void fn_80083B78(void*);
extern void fn_800E24F8(char*);
extern void fn_800F68DC(MapUnit*, int);
extern int fn_800FC09C(MapUnit*, int, f32);
#if TARGET_PC
extern FE10_PROTO void fn_800FCA40(void*, MapUnit*, unsigned short);
#else
extern void fn_800FCA40(void*, MapUnit*, void*);
#endif
extern f32 fn_8001EF30(f32, f32, f32, f32);

static inline int State(R21D8* p) {
    if (p->b34 == 0) return 2;
    if (p->b36) {
        if (fn_801220A0(p->u) == 2) return 1;
    }
    return 0;
}

void fn_801021D8(R21D8* p) {
    if (State(p) == 0) {
        if (fn_800F4700(p->u, STR_TRANSFORM)) {
            fn_800F6604(p->u, STR_TRANSFORM);
        }
    }
    switch (State(p)) {
    case 0:
    case 1:
        fn_800E24F8(STR_INCARNATION);
        p->u->flags |= 4;
        fn_800F68DC(p->u, 0);
        p->u->flags &= ~4;
        break;
    }
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The scripts E_MuPush..E__MuDead (mapproc.h), between the jump tables of fn_800FFC58 and fn_8010316C. */
extern void fn_80100978();
extern void fn_801006F0();
extern void fn_80100834();
extern void fn_80100F40();
extern void fn_80100A68();
extern void fn_80100C20();
extern void fn_80100EF8();
extern void fn_80101228();
extern void fn_80100FA4();
extern void fn_801010A0();
extern void fn_801010F0();
extern void fn_8010151C();
extern void fn_80101268();
extern void fn_8010139C();
extern void fn_801013EC();
extern void fn_8010187C();
extern void fn_80101568();
extern void fn_801016A8();
extern void fn_801016F8();
extern void fn_801018BC();
extern void fn_801019D8();
extern void fn_80101C60();
extern void fn_80101E30();
extern void fn_801024F4();
extern void fn_80102618();
extern void fn_80102620();
extern void fn_80102634();
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_8038536C[13] = {
    (void*)0x2003, (void*)"E_MuPush",
    (void*)0x2004, (void*)fn_80100978,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801006F0,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_80100760,
    (void*)0x201A, (void*)fn_80100834,
    0
};
void* lbl_803853A0[18] = {
    (void*)0x2003, (void*)"E_MuTackle",
    (void*)0x2004, (void*)fn_80100F40,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80100A68,
    (void*)0x1110,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80100C20,
    (void*)0x201A, (void*)fn_80100C70,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80100EF8,
    (void*)0x100A,
    0
};
void* lbl_803853E8[13] = {
    (void*)0x2003, (void*)"E_MuRescue",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_80101228,
    (void*)0x200F, (void*)fn_80100FA4,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801010A0,
    (void*)0x201A, (void*)fn_801010F0,
    0
};
void* lbl_8038541C[13] = {
    (void*)0x2003, (void*)"E_MuDropOff",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_8010151C,
    (void*)0x200F, (void*)fn_80101268,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_8010139C,
    (void*)0x201A, (void*)fn_801013EC,
    0
};
void* lbl_80385450[13] = {
    (void*)0x2003, (void*)"E_MuSend",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_8010187C,
    (void*)0x200F, (void*)fn_80101568,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801016A8,
    (void*)0x201A, (void*)fn_801016F8,
    0
};
void* lbl_80385484[19] = {
    (void*)0x2003, (void*)"E_MuWarp",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_80101E38,
    (void*)0x200F, (void*)fn_801018BC,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_801019D8,
    (void*)0x200F, (void*)fn_80101B50,
    (void*)0x11001,
    (void*)0x200F, (void*)fn_80101C60,
    (void*)0x200F, (void*)fn_80101E30,
    (void*)0x21001,
    0
};
void* lbl_803854D0[18] = {
    (void*)0x2003, (void*)"E_MuTransform",
    (void*)0x2004, (void*)fn_8010258C,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801021D8,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_80102300,
    (void*)0x201A, (void*)fn_80102438,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_801024F4,
    (void*)0x100A,
    (void*)0x11001,
    0
};
void* lbl_80385518[23] = {
    (void*)0x2003, (void*)"E__MuDead",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_80102618,
    (void*)0x200F, (void*)fn_80102620,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_80102634,
    (void*)0x201A, (void*)fn_801026F4,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_80102714,
    (void*)0x200F, (void*)fn_80102858,
    (void*)0x100A,
    (void*)0x63100C,
    (void*)0xA1001,
    (void*)0xA100A,
    (void*)0x631001,
    0
};
#pragma pop
#endif

/* Starts a turn of n frames from the unit's angle to `to` (degrees), the short way round (see the copy in
 * fn_800FC5D8.c). */
#pragma push
#pragma auto_inline on
#pragma force_active off
static void TurnTo(Turn* q, int n, f32 to) {
    q->t = 0;
    q->n = n;
    q->target = to;
    q->from = 0.015625f * (f32)q->u->angle;
    q->to = to;
    if ((f32)__fabs(q->from - to) > 180.0f) {
        if (q->from > q->to) {
            q->to += 360.0f;
        } else {
            q->from += 360.0f;
        }
    }
}
#pragma pop
void* fn_80102E10(struct MapUnit* const u, int n, void* b, f32 ang, void* parent) {
    f32 f;
    int w;
    if (*(u16*)((u8*)u + 0x110) & 1) return 0;
    w = ang / 360.0f;
    f = ang - (f32)(w * 360);
    if (n < 0) n = fn_800FC09C(u, n, f);
    if (n == 0) {
        Probe s;
        s.a = u;
        fn_800893E4(lbl_803850C8, fn_80104A70, &s);
        u->angle = 64.0f * f;
        return 0;
    } else {
        Probe s;
        Turn* q;
        s.a = u;
        q = fn_800893E4(lbl_803850C8, fn_80104AA4, &s);
        if (q) {
            if (q->target == f) return 0;
        } else {
            if (f == 0.015625f * (f32)u->angle) return 0;
            q = fn_800811E4(lbl_803850C8, parent);
            fn_800FCA40(q, u, b);
        }
        TurnTo(q, n, f);
        return q;
    }
}

void fn_801044A8(Jump* p) {
    f32 x, y, z;
    MapUnit* u;
    if (p->b6B) {
        fn_80083B78(p);
        return;
    }
    p->t++;
    x = fn_8001EF30(p->f48, p->f54, (f32)p->dur, (f32)p->t);
    y = fn_8001EF30(p->f4C, p->f58, (f32)p->dur, (f32)p->t);
    z = fn_8001EF30(p->f50, p->f5C, (f32)p->dur, (f32)p->t);
    u = p->u;
    u->x = x;
    u->y = y;
    u->z = z;
    if (p->t >= p->dur) {
        fn_80083B78(p);
    }
}
