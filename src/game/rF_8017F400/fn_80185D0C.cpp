/* fn_80185D0C: sets up the scene of the class change, with the battle unit constructor inlined three times. */
#include "game/rF_8017F400/u_80185C8C.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036BCAC) */
extern "C" {
struct Slot {
    u8* item;
    u8 uses;
    u8 flags;
    void init() {
        item = 0;
        uses = 2;
        flags = 0;
        if (item) {
            flags |= item[0x20] == 0 ? 1 : 0;
        }
    }
};

typedef struct BU {
    u16 x0; u8 pad2[0x108 - 2]; int x108, x10c; u8 pad110[0x119 - 0x110]; u8 a[8]; u8 b[8]; u8 pad129[3];
    Slot skills[18]; u8 inv[0x118]; u8 pad2d4[0x2ec - 0x2d4]; void* v2ec; u8 pad2f0[0x348 - 0x2f0]; void* v348; u8 pad34c[0x358 - 0x34c]; void* v358; u8 pad35c[0x368 - 0x35c]; void* v368; u8 pad36c[0x382 - 0x36c];
    u16 x382, x384, x386, x388, x38a, x38c; u8 x38e, x38f; u8 pad390[0x3c4 - 0x390]; u8 s3c4[0x3f4 - 0x3c4]; u8 w1[0x28]; u8 w2[0x28]; u8 pad444[0x45e - 0x444]; u16 x45e; u8 pad460[0x493 - 0x460]; u8 c[8]; u8 pad49b[0x4a0 - 0x49b];
} BU;
typedef struct BMem { BU u[3]; u8 pad[0x15ec - 0xde0]; int x15ec; u8 pad2[0x1648 - 0x15f0]; } BMem;
typedef struct BGlob { u8 pad[0x15fc]; s8 x15fc; u8 x15fd; u8 pad15fe[0x1624 - 0x15fe]; char x1624[1]; } BGlob;
typedef struct EvE { u8 pad[0x98]; void* x98; void* x9c; } EvE;
typedef struct GfxQ { u8 pad[4]; s16 x4; u8 pad6[0x18 - 6]; u32 x18; } GfxQ;
typedef struct SprQ { u8 pad[0x30]; GfxQ* g; } SprQ;
extern u8 lbl_803C8E80[];
extern u8 lbl_803CAB38[];
extern char lbl_80379438[];
extern void* fn_80079150(u32);
extern void fn_8028BFD8(void*, void*, void*, u32, u32);
extern void fn_80111B34(void*);
extern void fn_80111C24(void*, int);
extern void fn_80129150(void*);
extern void* fn_8002E3D4(void*);
extern void fn_80026898(void*, void*);
extern void fn_8006CE30(void*, void*);
extern void fn_8011FFD0(void*);
extern void fn_800A947C(CCScene*);
extern void* fn_800A75E8(void*, int);
extern void fn_80083DC4(void*, int);
extern CCProc* fn_80083B84(void*);
extern EvE* fn_8006074C(void*);
extern int fn_801347B0(void*);
extern void* fn_80030CF4(void*);
extern void fn_800AAB14(void*, int);
extern int fn_800AA548(void*, const char*, int);
extern void fn_800AAB1C(void*, int);
extern void fn_800AE940(void*, int);
extern void fn_800AAB38(void*, int);
extern void fn_800B1120(void*);
extern void fn_800B1628(void*, void*);
extern void fn_800B540C(void*, void*);
extern void fn_800B4574(void*, void*, int);
extern void fn_800B54DC(void*, int);
extern void fn_800B26B0(void*, const char*, int, u16);
extern void fn_800B2958(void*, f32);
extern void fn_800B29D0(void*);
extern void fn_800A4B00(void*, void*);
extern void* fn_800A8324(const char*);
extern void fn_800A4420(void*, void*, int);
extern void fn_800A5D34(void*, int);
extern SprQ* fn_800E3810(const char*, void*);
extern void fn_800E48C8(void*, void*);
extern f32 fn_8001E064(int);
extern void fn_800E49AC(void*, f32);
extern void fn_800B377C(CCWords3*, void*, int);
extern void fn_800A9E64(void*, int, int);
static inline void* Ctor(BU* const& u) {
    u32 z = 0;
    u->x0 = z;
    u->x10c = z;
    u->x108 = z;
    u->a[7] = z; u->a[6] = z; u->a[5] = z; u->a[4] = z; u->a[3] = z; u->a[2] = z; u->a[1] = z; u->a[0] = z;
    u->b[7] = z; u->b[6] = z; u->b[5] = z; u->b[4] = z; u->b[3] = z; u->b[2] = z; u->b[1] = z; u->b[0] = z;
    {
        Slot* s = u->skills;
        do {
            s->init();
            s++;
        } while (s < (Slot*)u->inv);
    }
    fn_8028BFD8(u->inv, (void*)fn_80111B34, (void*)fn_80111C24, 0x28, 7);
    u->v2ec = lbl_80379438;
    u->v348 = lbl_80379438;
    u->v358 = lbl_80379438;
    u->v368 = lbl_80379438;
    u->x382 = 0; u->x384 = 0; u->x386 = 0; u->x388 = 0; u->x38a = 0; u->x38c = 0; u->x38e = 0; u->x38f = 0;
    fn_80129150(u->s3c4);
    fn_80111B34(u->w1);
    fn_80111B34(u->w2);
    u->x45e = 0;
    u->c[7] = 0; u->c[6] = 0; u->c[5] = 0; u->c[4] = 0; u->c[3] = 0; u->c[2] = 0; u->c[1] = 0; u->c[0] = 0;
    return fn_8002E3D4(u);
}
static inline BOOL Active(void) {
    CCProc* s = fn_80083B84(lbl_80388140);
    if (s) {
        switch (s->mode) {
        case 1: case 2: case 3: case 4:
            return TRUE;
        }
    }
    return FALSE;
}
static inline CCActor* At(CCScene* p, int i) {
    if (i < 0) return 0;
    return p->actor[i];
}
void fn_80185D0C(CCScene* p) {
    /*P*/
    CCCamera* c;
    int k2;
    BU* u2;
    BU* u3;
    SprQ* q2;
    BMem* m;
    void* a;
    void* b;
    const char* name;
    int k;
    int j;
    void* d;
    int i;
    SprQ* q;
/*E*/
    m = (BMem*)fn_80079150(0x1648);
    if (m) {
        Ctor((BU*)m);
        {
        u2 = (BU*)((u8*)m + 0x4a0);
        Ctor(u2);
        }
        {
        u3 = (BU*)((u8*)m + 0x940);
        m->x15ec = (int)Ctor(u3) * 0;
        }
    }
    p->saved = m;
    fn_80026898(m, lbl_803C8E80);
    fn_8006CE30(lbl_803C8E80, p->unit);
    fn_8011FFD0(p->unit);
    fn_800A947C(p);
    a = fn_800A75E8(lbl_803C8E80, 0);
    b = fn_800A75E8(lbl_803C8E80 + 0x4a0, 0);
    if (a == 0 || b == 0) {
        fn_80083DC4(p, 2);
        return;
    }
    {
    BGlob* g = (BGlob*)lbl_803C8E80;
    k = g->x15fc;
    j = g->x15fd;
    name = g->x1624;
    }
    if (Active()) {
        EvE* e = fn_8006074C(lbl_803CAB38);
        name = (const char*)e->x98;
        k = fn_801347B0(e->x9c);
        j = 0;
    }
    d = fn_80030CF4(lbl_803C8E80);
    p->unk4C = 0;
    fn_800AAB14(p->stage, 2);
    if (fn_800AA548(p->stage, name, 0)) {
        if (!(p->stage->model->flags & 2)) {
            fn_800AAB1C(p->stage, k);
            fn_800AE940(p->sky, k);
        }
        fn_800AAB38(p->stage, j);
    }
    p->actor[0]->data = a;
    p->actor[1]->data = b;
    {
    k2 = 0x10000;
    for (i = 0; i < 2; i++) {
        At(p, i)->flags |= 0x04000000;
        fn_800B1120(At(p, i));
        fn_800B1628(At(p, i), lbl_803C8E80);
        fn_800B540C(At(p, i), lbl_803C8E80);
        At(p, i)->unk57 = 0;
        fn_800B4574(At(p, i), d, 0);
        fn_800B54DC(At(p, i), -1);
        fn_800B26B0(At(p, i), "\x8D\x5C\x82\xA6", -1, k2 - 1); /* kamae: they stand ready */
        At(p, i)->unk54 = -1;
        At(p, i)->unk80 = 0;
        fn_800B2958(At(p, i), 0.0f);
        fn_800B29D0(At(p, i));
    }
    }
    p->camera->unk76 = 0;
    p->camera->unk75 = 0;
    fn_800A4B00(p->camera, p->actor[0]);
    {
    Vec r = { 0.0f, -90.0f, 0.0f };
    c = p->camera; c->rot = r;
    }
    /* the camera of the change to an advanced class */
    fn_800A4420(p->camera, fn_800A8324("\x83\x4E\x83\x89\x83\x58\x8F\xE3\x8B\x89"), -1);
    fn_800A5D34(p->camera, 1);
    {
    q = fn_800E3810("EID_CLASSCHANGE1", p);
    if (q) {
        CCWords3 w = p->actor[0]->pos;
        fn_800E48C8(q, &w);
        fn_800E49AC(q, fn_8001E064(p->actor[0]->angle));
        q->g->x18 &= ~0x8000;
        q->g->x4 = 6;
    }
    }
    {
    q2 = fn_800E3810("EID_CLASSCHANGE1_ROOT", p);
    if (q2) {
        CCWords3 w;
        CCWords3 t;
        fn_800B377C(&t, p->actor[0], -1);
        w = t;
        fn_800E48C8(q2, &w);
        fn_800E49AC(q2, fn_8001E064(p->actor[0]->angle));
        q2->g->x18 &= ~0x8000;
    }
    }
    fn_800A9E64(p, -1, 0x78);
}
}
