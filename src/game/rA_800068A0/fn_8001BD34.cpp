/* fn_8001BD34: ribbon/trail strip through a list of points, in three billboard modes.
 *
 * Its three (1, 0, 0) templates and the (0, 0, 1) one sit at +0x8C.. of the unit's .rodata
 * (lbl_80360E30), behind the constants of other functions of the same unit. Those real functions are
 * repeated here in front of it so that every constant falls at its original offset:
 *     +0x00 fn_80019504   +0x0C fn_80018208 (lbl_80360E3C)   +0x18 fn_80019AB0 (lbl_80360E48)
 *     +0x38 fn_8001A644 (lbl_80360E68)   +0x44 fn_8001B284   +0x8C fn_8001BD34
 * They come from fn_80019504.cpp, fn_80018208.c, fn_80018888.cpp and fn_8001B284.cpp, with the extern
 * constants written as the local initialisers they are. Host: use those files, not these copies.
 *
 * fn_8001BD34 levers: the alpha pointer of the vertex loops is &alpha[(u32)i] inside the loop body (the
 * cast keeps the compiler from reducing it early, so its address is set up after the hoisted template
 * address and is coloured with the hoisted values); the size pointer steps in the for header;
 * declaration order of the per-loop locals. */
#include "game/rA_800068A0/types.h"
#include "game/rA_800068A0/u_80018208.h"
typedef union WG { u8 u8; s8 s8; u16 u16; s16 s16; u32 u32; f32 f32; } WG;
volatile WG WGPIPE : 0xCC008000;
extern "C" {
typedef f32 Mtx[3][4];
typedef struct Vec { f32 x, y, z; } Vec;
typedef struct GNd { u8 x0[4]; struct GNd* next; struct GNd* child; u32 flags; Mtx m; u8 x40[0x7C - 0x40]; Vec pivot; u8 x88[0xEC - 0x88]; u32 idx : 12; } GNd;
typedef struct GPrim { u8 x0[0x10]; u32 x10; u8 x14[0x1C - 0x14]; u8* pal; } GPrim;
typedef struct GMd { u8 x0[8]; int count; } GMd;
extern void fn_8001E008(const char* file, int line, const char* msg);
extern void* fn_8000FB88(void);
extern GNd* fn_8000F3D4(GMd* m, s32 idx);
extern void fn_80312344(const void* a, void* b);
extern void fn_80312378(const void* a, const void* b, void* c);
extern void fn_80312444(const void* a, void* b);
extern int fn_80312494(const void* a, void* b);
extern void fn_8031258C(const void* a, void* b);
extern void fn_803128AC(void* m, f32 x, f32 y, f32 z);
extern void fn_8031292C(void* m, f32 x, f32 y, f32 z);
extern void fn_80312954(const void* a, void* b, f32 x, f32 y, f32 z);
extern void fn_80312DB4(const void* a, const Vec* b, Vec* c);
extern void fn_8001E70C(const void* a, void* b);
extern void fn_8001E694(const void* a, void* b);
extern void fn_8001E638(const void* a, void* b);
extern void fn_8001E6D0(const void* a, void* b);
extern void fn_8001E8E8(const void* a, void* b);
extern void fn_80018E48(const void* a, void* b, f32 t);
extern void fn_8000FBA0(void* c, void* m);
extern void fn_8000FD20(void* c, void* m);
extern u16* fn_8000F470(void);
extern void fn_80307E48(const void* m, int id);
extern void fn_80307E98(const void* m, int id);
extern void fn_800217C0(void);

extern f32 fn_800081B4(u32* a);
extern void fn_8000E510(f32 t, u32* a, GNd* n, int k, void* m, void* m2);
extern f32 fn_80313508(const Vec* v);
void fn_8001BD34(f32 ang, GNd* nd, const void* mtx, Vec* pos, f32* sz, u8* al, int cnt, int mode);
extern void fn_8001D44C(const void* a, void* b);
extern void fn_80312318(void* m);
extern Mtx* fn_800080B8(u32* a);
extern void fn_80021784(int);
extern void fn_80312344(const void* a, void* b);
typedef struct W3 { u32 x, y, z; } W3;
#define SETK(t, k) *(W3*)&t = *(W3*)&k; v = t
#define SETZ(t) ((u32*)&t)[0] = 0; ((u32*)&t)[1] = 0; ((u32*)&t)[2] = 0; v = t
typedef struct GPrimN { u8 x0[4]; struct GPrimN* next; u16 x8; s16 x0A; s16 node; s16 xE; u32 x10; u8 x14[0x1C - 0x14]; u8* pal; } GPrimN;
typedef struct GColor { u8 r, g, b, a; } GColor;

typedef struct Part {
    Vec p;
    Vec v;
    f32 age;
    f32 x1C;
    f32 size;
    u8 pad24[8];
    GColor c;
    u8 pad30[0x1C];
} Part;
typedef struct Seg { u8 pad[6]; u16 flags; u8 pad8[0x16]; u16 count; u8 pad20[0x14]; } Seg;
typedef struct Buf { u8 pad[0xC]; Part* parts; u8 pad10[4]; } Buf;
typedef struct Info { u8 pad[4]; u16 flags; u16 n; Seg segs[1]; } Info;
typedef struct St { u8 pad[0x30]; Info* info; Buf* buf; } St;
typedef struct GA {
    u32 flags;
    u32 x4;
    GColor c;
    u32 xC;
    Mtx m;
    u8 pad40[0x14];
    St* st;
} GA;

typedef struct CamI { u8 pad[8]; f32 x, y, z; } CamI;
typedef struct LightC { u8 pad[2]; u8 r, g, b; } LightC;
typedef struct LightD { u8 pad[4]; u8 r, g, b; } LightD;
typedef struct GA2 {
    u32 flags;
    u32 x4;
    GColor c;
    u32 xC;
    Mtx m;
    u8 pad40[0x40];
    u8 x80;
    u8 pad81[3];
    s32 x84;
} GA2;
typedef struct GRes48 { u8 pad[0x3C]; void* x3C; void* x40; } GRes48;

typedef struct VD { u32 attr; u32 type; } VD;
typedef struct VF { u32 attr; u32 cnt; u32 comp; u8 frac; } VF;
extern s16 lbl_803788A8[];
extern int fn_8001BB84(Vec* p, f32* s, u8* a, Vec* op, f32* os, u8* oa, int n, int mode);
extern void fn_80312654(void* m, int axis, f32 a);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void fn_8001E6AC(const void* a, void* b);
extern void fn_80313484(const Vec* a, const Vec* b, Vec* c);
extern void fn_803134A8(f32 s, const Vec* a, Vec* b);
extern void fn_803134C4(const Vec* a, Vec* b);
extern void fn_8031356C(const Vec* a, const Vec* b, Vec* c);
extern f32 fn_8031354C(const Vec* a, const Vec* b);
extern void fn_80313460(const Vec* a, const Vec* b, Vec* c);
extern void fn_80304314(int, int, u16);
extern void fn_80312830(void* m, const Vec* axis, f32 a);
extern GRes48* fn_80007F3C(void*);
extern int fn_80015070(GRes48*, int, int);
extern f32 fn_8001E064(s16);
extern LightC* fn_80010C18(void);
extern CamI* fn_80010DA4(LightC*, int);
extern void fn_80021B2C(int);
extern void fn_80302DE4(VD*);
extern void fn_803033A0(int, VF*);
extern void fn_8001EACC(const Vec*, const Vec*, Mtx);
extern void fn_80018888(GA*, int);
extern void fn_80021860(int, int, int);
extern void fn_80021FE8(int);
extern void fn_80021FEC(int);
extern void fn_80021BA4(int, int, int, int);
#define WGF (WGPIPE.f32)
#define WGB (WGPIPE.u8)

void fn_80019504(u32* a, GPrimN* p, GMd* md, const Mtx view, const Mtx* bones) {

    s16* q;
    s16* o;
    int j;
    s16 idx;
    int n;
    void* vp;
    GNd* nd;

    Mtx out;
    Mtx mb0;
    Mtx mb1;
    Mtx m110;
    Mtx m140;
    Mtx m170;
    Mtx m1a0;
    Mtx m1d0;
    Mtx m200;
    Mtx m230;
    Mtx m260;
    Mtx m290;
    Mtx m2c0;
    Mtx m2f0;
    Mtx m320;
    Mtx m350;
    Mtx m380;
    Mtx m3b0;
    Mtx m3e0;
    Mtx m410;
    Mtx m440;
    Mtx m470;
    Mtx m4a0;
    Mtx m4d0;
    s16 seen[10];
    Vec v4e0;
    Vec v4ec;
    vp = fn_8000FB88();
    seen[0] = -1;
    seen[1] = -1;
    seen[2] = -1;
    seen[3] = -1;
    seen[4] = -1;
    seen[5] = -1;
    seen[6] = -1;
    seen[7] = -1;
    seen[8] = -1;
    seen[9] = -1;
    n = 0;
    for (; p != 0 && n < 10; p = p->next) {
        if (p->x10 & 1) {
            break;
        }
        q = seen;
        idx = p->node;
        for (j = 0; j < n; q++, j++) {
            if (idx == *q) {
                p->xE = lbl_803788A8[j];
                goto next;
            }
        }
        nd = fn_8000F3D4(md, idx);
        if (p->x8 & 1) {
            fn_80312318(mb0);
        } else {
            fn_80312344(bones[p->node], mb0);
        }
        switch (nd->flags & 0x1F0000) {
        case 0x40000:
            v4ec = nd->pivot;
            fn_8001E70C(view, m410);
            fn_80312444(fn_8000FB88(), m380);
            fn_80312378(m380, m410, m410);
            fn_80312378(view, mb0, m380);
            fn_80312DB4(m380, &v4ec, &v4ec);
            fn_803128AC(m3b0, -v4ec.x, -v4ec.y, -v4ec.z);
            fn_803128AC(m3e0, v4ec.x, v4ec.y, v4ec.z);
            if (nd->flags & 0x200000) {
                fn_80018E48(m410, m410, 0.5f);
            }
            fn_80312378(m3b0, m380, m380);
            fn_80312378(m410, m380, m380);
            fn_80312378(m3e0, m380, m380);
            fn_80312378(vp, m380, out);
            break;
        case 0x80000:
            v4e0 = nd->pivot;
            fn_80312DB4(mb0, &v4e0, &v4e0);
            fn_803128AC(m320, -v4e0.x, -v4e0.y, -v4e0.z);
            fn_803128AC(m350, v4e0.x, v4e0.y, v4e0.z);
            fn_8001E694(mb0, m2f0);
            fn_8001E638(mb0, m2c0);
            fn_8001E8E8(view, m290);
            fn_80312378(m2f0, m2c0, m260);
            fn_80312378(m320, m260, m260);
            fn_80312378(m290, m260, m260);
            fn_80312378(m350, m260, m260);
            fn_80312378(view, m260, m260);
            fn_80312378(vp, m260, out);
            break;
        case 0xC0000:
            fn_8001E694(view, m230);
            fn_8001E638(view, m200);
            fn_80312444(fn_8000FB88(), m1d0);
            fn_80312378(m200, mb0, m1a0);
            fn_80312378(m1d0, m1a0, m1a0);
            fn_80312378(m230, m1a0, m1a0);
            fn_80312378(vp, m1a0, out);
            break;
        case 0x100000:
            fn_8001E8E8(view, m170);
            fn_80312378(m170, mb0, m140);
            fn_80312378(view, m140, m140);
            fn_80312378(vp, m140, out);
            break;
        case 0x10000:
            fn_8000FBA0(0, m110);
            fn_80312378(m110, mb0, m110);
            fn_80312378(vp, m110, out);
            break;
        case 0x20000:
            fn_8000FD20(0, mb1);
            fn_80312378(mb1, mb0, mb1);
            fn_80312378(vp, mb1, out);
            break;
        default:
            fn_80312378(view, mb0, m4a0);
            fn_80312378(vp, m4a0, out);
            break;
        }
        if ((*a & 0x200000) && (*fn_8000F470() & 4)) {
            fn_8001E694(out, m440);
            fn_8001E6D0(out, out);
            fn_8031292C(m470, 0.75000006f, 1.0f, 1.0f);
            fn_80312378(m470, out, out);
            fn_80312378(m440, out, out);
        }
        fn_80307E48(out, lbl_803788A8[n]);
        fn_8031258C(out, out);
        if (p->x10 & 0x800) {
            Vec v4f8 = {0.005f, 0.005f, 0.005f};
            fn_8001E638(out, m4d0);
            if (fn_80312494(m4d0, m4d0)) {
                fn_80312DB4(m4d0, &v4f8, &v4f8);
            }
            fn_80312954(out, out, v4f8.x, v4f8.y, v4f8.z);
        }
        fn_80307E98(out, lbl_803788A8[n]);
/* The volatile casts only pin the store order. The original got sth before sthx some other way. */
        *(volatile s16*)&p->xE = lbl_803788A8[n];
        *(volatile s16*)&seen[n++] = idx;
    next:;
    }
}

int fn_80018208(GA* a, int pass) {
    St* st = a->st;
    if (st != 0) {
        Info* info = st->info;
        if (info->flags & 0x4000) {
            Seg* s = info->segs;
            Buf* b = st->buf;
            int n = info->n;
            while (n > 0) {
                if ((s->flags & 7) == 6) {
                    Mtx saved;
                    Mtx rot;
                    Mtx t;
                    Mtx sc;
                    Mtx q;
                    Mtx o;
                    Part* p = b->parts;
                    int i;
                    fn_80312344(a->m, saved);
                    GColor c = a->c;
                    fn_8001E638(saved, rot);
                    for (i = 0; i < s->count; i++, p++) {
                        if (p->age >= 0.0f) {
                            Vec up = {0.0f, 0.0f, 1.0f};
                            fn_803128AC(t, p->p.x, p->p.y, p->p.z);
                            fn_8031292C(sc, p->size, p->size, p->size);
                            fn_8001EACC(&up, &p->v, q);
                            fn_80312378(sc, rot, o);
                            fn_80312378(q, o, o);
                            fn_80312378(t, o, a->m);
                            a->c.r = p->c.r;
                            a->c.g = p->c.g;
                            a->c.b = p->c.b;
                            a->c.a = p->c.a;
                            fn_80018888(a, pass);
                        }
                    }
                    fn_80312344(saved, a->m);
                    a->c = c;
                    return 1;
                }
                s++;
                b++;
            }
        }
    }
    return 0;
}

#pragma use_lmw_stmw on
void fn_80019AB0(u32 fl, u8 a, u8 b, u8 c, int d) {
    u32 tbl[8] = {0xD, 0xE, 0xF, 0x10, 0x11, 0x12, 0x13, 0x14};
    VD vd[27];
    VF vf[27];
    VD* pd = vd;
    VF* pf = vf;
    int i;
    if (fl & 1) {
        pd->attr = 0;
        pd->type = 1;
        pd++;
    }
    if (fl & 0x200) {
        pd->attr = 9;
        pd->type = 3;
        pf->attr = 9;
        pf->cnt = 1;
        if (d != 0) {
            pf->comp = 4;
            pf->frac = 0;
        } else {
            pf->comp = 3;
            pf->frac = a;
        }
        pf++;
        pd++;
    }
    if (fl & 0x400) {
        pd->attr = 10;
        pf->attr = 10;
        pd->type = 3;
        pf->cnt = 0;
        if (d != 0) {
            pf->comp = 1;
            pf->frac = 6;
        } else {
            pf->comp = 1;
            pf->frac = b;
        }
        pf++;
        pd++;
    }
    if (fl & 0x800) {
        pd->attr = 0x19;
        pd->type = 3;
        pf->attr = 0x19;
        if (d != 0) {
            pf->comp = 1;
            pf->frac = 6;
            pf->cnt = 1;
        } else {
            pf->cnt = 2;
            pf->comp = 1;
            pf->frac = b;
        }
        pf++;
        pd++;
    }
    if (fl & 0x1000) {
        pf->attr = 0xB;
        pf->cnt = 1;
        pd->attr = 0xB;
        pd->type = 3;
        pf->comp = 5;
        pd++;
        pf->frac = 0;
        pf++;
        fn_80021B2C(1);
    }
    for (i = 0; i < 8; i++) {
        if (fl & (0x4000 << i)) {
            u32 k = tbl[i];
pf->attr = k;
pd->attr = k;
pd->type = 3;
pf->cnt = 1;
pf->comp = 3;
            pd++;
            pf->frac = c;
            pf++;
        }
    }
    pd->attr = 0xFF;
    pf->attr = 0xFF;
    fn_803031CC();
    fn_80302DE4(vd);
    fn_803033A0(0, vf);
}
#pragma use_lmw_stmw off

void fn_8001A644(GA2* a) {
    GRes48* m = fn_80007F3C(a);
    if (fn_80015070(m, 0x100, 0) > 0) {
        Mtx saved;
        Mtx sh;
        Mtx t;
        Mtx o;
        u32 fl;
        u8 x80;
        f32 h;
        LightC* l;
        CamI* cam;
        int v0;
        int v1;
        int al;
        int k;
        fn_80312344(a->m, saved);
        fl = a->flags;
        GColor c = a->c;
        a->flags = (fl & 0x200000) | 0xC001F800;
        Vec d = {0.0f, -1.0f, 0.0f};
        x80 = a->x80;
        h = fn_8001E064(a->x84);
        fn_803128AC(t, 0.0f, -h, 0.0f);
        fn_80312378(t, a->m, o);
        l = fn_80010C18();
        cam = fn_80010DA4(l, 1);
        if (cam != 0) {
            d.x = -cam->x;
            d.y = 2.0f * -cam->y;
            d.z = -cam->z;
        }
        fn_80312318(sh);
        sh[0][1] = -d.x / d.y;
        sh[1][1] = 0.0f;
        sh[2][1] = -d.z / d.y;
        fn_80312378(sh, o, o);
        fn_803128AC(t, 0.0f, h + 0.025, 0.0f);
        fn_80312378(t, o, a->m);
        a->c.r = 0;
        a->c.g = 0;
        a->c.b = 0;
        v0 = (l->r + l->g + l->b) / 3;
        v1 = v0;
        if (cam != 0) {
            v1 = (((LightD*)cam)->r + ((LightD*)cam)->g + ((LightD*)cam)->b) / 3;
        }
        k = v1 * (0xFF - v0) / 255;
        if (k < 0) {
            k = 0;
        }
        if (k > 0xC0) {
            k = 0xC0;
        }
        a->x80 = a->c.a * k / 255;
        a->c.a = 0xFF;
        if (m->x3C != 0 && fn_80018208((GA*)a, 1) == 0) {
            fn_80018888((GA*)a, 1);
        }
        if (m->x40 != 0 && fn_80018208((GA*)a, 2) == 0) {
            fn_80018888((GA*)a, 2);
        }
        fn_80312344(saved, a->m);
        a->flags = fl;
        a->c = c;
        a->x80 = x80;
    }
    fn_80015070(m, 0, 4);
}

static inline void h40000(GNd* nd, Mtx view, Mtx mb0, Mtx mid, Mtx world, Mtx m670, Mtx m6a0, Mtx m6d0, Mtx m700) {
    Vec v838;
        v838 = nd->pivot;
        fn_8001E70C(view, m700);
        fn_80312444(fn_8000FB88(), m670);
        fn_80312378(m670, m700, m700);
        fn_80312378(view, mb0, m670);
        fn_80312DB4(m670, &v838, &v838);
        fn_803128AC(m6a0, -v838.x, -v838.y, -v838.z);
        fn_803128AC(m6d0, v838.x, v838.y, v838.z);
        if (nd->flags & 0x200000) {
            fn_80018E48(m700, m700, 0.5f);
        }
        fn_80312378(m6a0, m670, m670);
        fn_80312378(m700, m670, m670);
        fn_80312378(m6d0, m670, m670);
        fn_80312378(mid, m670, world);
}
static inline void h4(GNd* nd, Mtx view, Mtx mb0, Mtx mid, Mtx world, Mtx m670, Mtx m6a0, Mtx m6d0, Mtx m700) {
    h40000(nd, view, mb0, mid, world, m670, m6a0, m6d0, m700);
}
static inline void h80000(GNd* nd, Mtx view, Mtx mb0, Mtx mid, Mtx world, Mtx m550, Mtx m580, Mtx m5b0, Mtx m5e0, Mtx m610, Mtx m640) {
    Vec v82c;
        v82c = nd->pivot;
        fn_80312DB4(mb0, &v82c, &v82c);
        fn_803128AC(m610, -v82c.x, -v82c.y, -v82c.z);
        fn_803128AC(m640, v82c.x, v82c.y, v82c.z);
        fn_8001E694(mb0, m5e0);
        fn_8001E638(mb0, m5b0);
        fn_8001E8E8(view, m580);
        fn_80312378(m5e0, m5b0, m550);
        fn_80312378(m610, m550, m550);
        fn_80312378(m580, m550, m550);
        fn_80312378(m640, m550, m550);
        fn_80312378(view, m550, m550);
        fn_80312378(mid, m550, world);
}
void fn_8001B284(u32* aa, GNd* nd) {
    u32* a = aa;
    GNd* c;
    int i2;
    int i;
    Mtx* bones;
    int n2;
    Vec* pp;
    f32* ps;
    u8* pa;
    int mode;
    int cnt;
    f32 tm;
    Vec vpos[32];
    f32 size[32];
    Mtx view;
    Mtx world;
    Mtx rot;
    Mtx mb0;
    Mtx mid;
    Mtx mt2;
    Mtx m3d0;
    Mtx m400;
    Mtx m430;
    Mtx m460;
    Mtx m490;
    Mtx m4c0;
    Mtx m4f0;
    Mtx m520;
    Mtx m550;
    Mtx m580;
    Mtx m5b0;
    Mtx m5e0;
    Mtx m610;
    Mtx m640;
    Mtx m670;
    Mtx m6a0;
    Mtx m6d0;
    Mtx m700;
    Mtx m730;
    Mtx m760;
    Mtx m790;
    u8 alpha[32];
    Vec v;
    mode = 4;
    bones = fn_800080B8(a);
    fn_8001D44C(a + 3, view);
    fn_80312318(mb0);
    fn_80312318(mid);
    switch (nd->flags & 0x1F0000) {
    case 0x40000:
        h4(nd, view, mb0, mid, world, m670, m6a0, m6d0, m700);
        break;
    case 0x80000:
        h80000(nd, view, mb0, mid, world, m550, m580, m5b0, m5e0, m610, m640);
        break;
    case 0xC0000:
        fn_8001E694(view, m520);
        fn_8001E638(view, m4f0);
        fn_80312444(fn_8000FB88(), m4c0);
        fn_80312378(m4f0, mb0, m490);
        fn_80312378(m4c0, m490, m490);
        fn_80312378(m520, m490, m490);
        fn_80312378(mid, m490, world);
        break;
    case 0x100000:
        fn_8001E8E8(view, m460);
        fn_80312378(m460, mb0, m430);
        fn_80312378(view, m430, m430);
        fn_80312378(mid, m430, world);
        break;
    case 0x10000:
        fn_8000FBA0(0, m400);
        fn_80312378(m400, mb0, m400);
        fn_80312378(mid, m400, world);
        break;
    case 0x20000:
        fn_8000FD20(0, m3d0);
        fn_80312378(m3d0, mb0, m3d0);
        fn_80312378(mid, m3d0, world);
        break;
    default:
        fn_80312378(view, mb0, m790);
        fn_80312378(mid, m790, world);
        break;
    }
    if ((*a & 0x200000) && (*fn_8000F470() & 4)) {
        fn_8001E694(world, m730);
        fn_8001E6D0(world, world);
        fn_8031292C(m760, 0.75000006f, 1.0f, 1.0f);
        fn_80312378(m760, world, world);
        fn_80312378(m730, world, world);
    }
    fn_80312344(fn_8000FB88(), mid);
    fn_80307E48(mid, 0);
    fn_80021784(0);
    fn_8031258C(mid, mid);
    fn_80307E98(mid, 0);
    cnt = 0;
    for (c = nd->child; c != 0; c = c->next) {
        cnt++;
    }
    if (cnt == 0) {
        return;
    }
    fn_8001E638(world, rot);
    if (cnt == 1) {
        c = nd->child;
        tm = fn_800081B4(a);
        fn_8000E510(tm, a, c, 0, mb0, 0);
        fn_8001E6D0(mb0, view);
        Vec t0 = {0.0f, 1.0f, 0.0f};
        v = t0;
        fn_80312DB4(view, &v, &v);
        cnt = fn_80313508(&v) + 0.1f;
        if (cnt == 0) {
            return;
        }
        Vec t1 = {0.0f, 0.0f, 1.0f};
        v = t1;
        fn_80312DB4(view, &v, &v);
        n2 = fn_80313508(&v) + 0.1f;
        if (n2 == 0) {
            return;
        }
        pp = vpos;
        ps = size;
        pa = alpha;
        for (i = 0; i < cnt; pp++, ps++, pa++, i++) {
            fn_8000E510(tm, a, c, 0, mb0, mt2);
        Vec t2 = {0.0f, 0.0f, 0.0f};
        v = t2;
            fn_80312378(world, mt2, view);
            fn_80312DB4(view, &v, pp);
        Vec t3 = {1.0f, 0.0f, 0.0f};
        v = t3;
            fn_8001E6D0(mb0, view);
            fn_80312378(rot, view, view);
            fn_80312DB4(view, &v, &v);
            *ps = fn_80313508(&v);
            *pa = 0xFF;
            tm -= (f32)n2;
            if (tm < 0.0f) {
                tm = 0.0f;
            }
        }
    } else {
        c = nd->child;
        for (i2 = 0; i2 < cnt; c = c->next, i2++) {
            fn_80312344(bones[c->idx], mb0);
            fn_80312378(world, mb0, view);
        Vec t4 = {0.0f, 0.0f, 0.0f};
        v = t4;
            fn_80312DB4(view, &v, &vpos[i2]);
            fn_8001E6D0(mb0, view);
        Vec t5 = {0.0f, 1.0f, 0.0f};
        v = t5;
            fn_80312DB4(view, &v, &v);
            alpha[i2] = (int)(255.0f * fn_80313508(&v));
            fn_80312378(rot, view, view);
        Vec t6 = {1.0f, 0.0f, 0.0f};
        v = t6;
            fn_80312DB4(view, &v, &v);
            size[i2] = fn_80313508(&v);
        Vec t7 = {0.0f, 0.0f, 1.0f};
        v = t7;
            fn_8001E6D0(mb0, view);
            fn_80312DB4(view, &v, &v);
            if (0.0f == fn_80313508(&v)) {
                mode = 0;
            }
        }
    }
    fn_8001BD34(0.0f, nd, world, vpos, size, alpha, cnt, mode);
}

static inline void tangent(const Vec* pos, const Vec* cur, int i, int cnt, Vec* dir) {
    if (i == 0) {
        fn_80313484(&pos[i + 1], cur, dir);
    } else if (i == cnt - 1) {
        fn_80313484(&pos[i - 1], cur, dir);
        fn_803134A8(-1.0f, dir, dir);
    } else {
        fn_80313484(&pos[i + 1], cur, dir);
    }
}
static inline void pos3(f32 x, f32 y, f32 z) {
    WGF = x;
    WGF = y;
    WGF = z;
}
static inline void col4(u8 r, u8 g, u8 b, u8 a) {
    WGB = r;
    WGB = g;
    WGB = b;
    WGB = a;
}
static inline void tex2(f32 u, f32 v) {
    WGF = u;
    WGF = v;
}
static inline void vtx2(const Vec* p, const Vec* o, u8* al, const Vec* a, const Vec* b) {
    pos3(p->x + o->x, p->y + o->y, p->z + o->z);
    col4(0xFF, 0xFF, 0xFF, *al);
    tex2(a->x, a->y);
    pos3(p->x - o->x, p->y - o->y, p->z - o->z);
    col4(0xFF, 0xFF, 0xFF, *al);
    tex2(b->x, b->y);
}
static inline Vec adj(const Vec* po, int i) {
    Vec r;
    if (i == 0) {
        r = po[1];
    } else {
        r = po[-1];
    }
    return r;
}
void fn_8001BD34(f32 ang, GNd* nd, const void* mtx, Vec* ipos, f32* isz, u8* ial, int icnt, int mode) {
    Vec off[129];
    Vec pos[129];
    f32 size[129];
    u8 alpha[129];
    Mtx m158;
    Mtx m128;
    Mtx m0F8;
    Mtx m0C8;
    Mtx m098;
    Vec out;
    Vec dir;
    Vec zero = {0.0f, 0.0f, 0.0f};
    Vec up = {0.0f, 0.0f, 1.0f};
    int cnt;
    Vec* po5;
    Vec* pp5;
    int n2;
    f32* ps;
    Vec* po2;
    int i5;
    int i2;
    Vec* po3;
    int i3;
    Vec* pp7;
    Vec* base;
    Vec* po7;
    f32 du;
    Vec* pp1;
    Vec* q;
    Vec* po1;
    f32 sign;
    int i1;
    u8* pa1;
    Vec* pp2;
    u8* pa2;
    Vec* pp3;
    Vec* pp4;
    Vec* po4;
    int i4;
    u8* pa4;
    Vec* po6;
    Vec* pp6;
    int i6;
    u8* pa6;
    int i7;
    u8* pa7;
    Vec* po8;
    Vec* pp8;
    int i8;
    sign = 1.0f;
    cnt = fn_8001BB84(ipos, isz, ial, pos, size, alpha, icnt, mode);
    if (cnt >= 0x81) {
        fn_8001E008("GShape.c", 0x827, STR_LASER_OVER);
    }
    base = pos;
    ps = size;
    fn_803128AC(m128, -0.5f, -0.5f, 0.0f);
    fn_80312654(m0F8, 0x7A, 0.017453292f * ang);
    fn_80312378(m0F8, m128, m0F8);
    fn_803128AC(m128, 0.5f, 0.5f, 0.0f);
    fn_80312378(m128, m0F8, m0F8);
    du = 1.0f / (f32)(cnt - 1);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    switch (nd->flags & 0xC00000) {
    case 0x400000:
        fn_80312444(fn_8000FB88(), m158);
        fn_8001E6AC(mtx, m128);
        fn_80312378(m128, m158, m158);
        fn_8001E694(mtx, m128);
        fn_80312378(m128, m158, m158);
        fn_80312DB4(m158, &up, &up);
        po1 = off;
        pp1 = base;
        for (i1 = 0; i1 < cnt; pp1++, po1++, i1++) {
            out = zero;
            tangent(base, pp1, i1, cnt, &dir);
            if (fn_80313508(&dir) > 0.0f) {
                fn_803134C4(&dir, &dir);
                fn_8031356C(&dir, &up, &out);
                if (fn_80313508(&out) > 0.0f) {
                    fn_803134C4(&out, &out);
                }
            }
            *po1 = out;
        }
        po2 = off;
        for (i2 = 0; i2 < cnt; po2++, ps++, i2++) {
            Vec b = i2 == 0 ? po2[1] : po2[-1];
            Vec a = *po2;
            fn_803134A8(sign, &a, &a);
            f32 d = fn_8031354C(&a, &b);
            if (d > 0.0f) {
                fn_80313460(&a, &b, &a);
                fn_803134C4(&a, &a);
            } else if (d < 0.0f) {
                sign *= -1.0f;
                fn_803134A8(sign, &a, &a);
            }
            fn_803134A8(*ps, &a, &a);
            *po2 = a;
        }
        fn_80304314(0x98, 0, cnt * 2);
        po3 = off;
        pp3 = base;
        for (i3 = 0; i3 < cnt; pp3++, po3++, i3++) {
            f32 t = (f32)i3 * du;
            u8* pa3 = &alpha[(u32)i3];
            Vec va = {0.0f, 0.0f, 0.0f};
            va.y = t;
            Vec vb = {1.0f, 0.0f, 0.0f};
            vb.y = t;
            if (0.0f != ang) {
                fn_80312DB4(m0F8, &va, &va);
                fn_80312DB4(m0F8, &vb, &vb);
            }
            vtx2(pp3, po3, pa3, &va, &vb);
        }
        break;
    case 0x800000:
        fn_8001E6D0(mtx, m098);
        fn_80312654(m0C8, 0x7A, 1.5707964f);
        fn_80312378(m0C8, m098, m0C8);
        po4 = off;
        pp4 = base;
        for (i4 = 0; i4 < cnt; pp4++, po4++, ps++, i4++) {
            out = zero;
            tangent(base, pp4, i4, cnt, &dir);
            if (fn_80313508(&dir) > 0.0f) {
                fn_80312DB4(m0C8, &dir, &out);
                if (fn_80313508(&dir) > 0.0f) {
                    fn_803134C4(&out, &out);
                }
            }
            fn_803134A8(*ps, &out, &out);
            *po4 = out;
        }
        n2 = cnt * 2;
        fn_80304314(0x98, 0, n2);
        po5 = off;
        pp5 = base;
        for (i5 = 0; i5 < cnt; pp5++, po5++, i5++) {
            f32 t = (f32)i5 * du;
            u8* pa5 = &alpha[(u32)i5];
            Vec va = {0.0f, 0.0f, 0.0f};
            va.y = t;
            Vec vb = {1.0f, 0.0f, 0.0f};
            vb.y = t;
            if (0.0f != ang) {
                fn_80312DB4(m0F8, &va, &va);
                fn_80312DB4(m0F8, &vb, &vb);
            }
            vtx2(pp5, po5, pa5, &va, &vb);
        }
        {
            po7 = off;
            zero = *po7;
            pp7 = base;
            q = po7;
            for (i7 = 0; i7 < cnt; pp7++, po7++, q++, i7++) {
                out = zero;
                tangent(base, pp7, i7, cnt, &dir);
                if (fn_80313508(&dir) > 0.0f) {
                    fn_803134C4(&dir, &dir);
                    fn_80312830(m158, &dir, 1.5707964f);
                    fn_80312DB4(m158, po7, &out);
                    zero = out;
                }
                *q = out;
            }
        }
        fn_80304314(0x98, 0, n2);
        po8 = off;
        pp8 = base;
        for (i8 = 0; i8 < cnt; pp8++, po8++, i8++) {
            f32 t = (f32)i8 * du;
            u8* pa8 = &alpha[(u32)i8];
            Vec va = {0.0f, 0.0f, 0.0f};
            va.y = t;
            Vec vb = {1.0f, 0.0f, 0.0f};
            vb.y = t;
            if (0.0f != ang) {
                fn_80312DB4(m0F8, &va, &va);
                fn_80312DB4(m0F8, &vb, &vb);
            }
            vtx2(pp8, po8, pa8, &va, &vb);
        }
        break;
    }
}
}
