/* The weather of the map (link unit 801442E0-80146FF8; names guessed): the scripts of its processes, the start of the
 * sandstorm and of the rain, the snow of every frame, and fn_80146BAC, which changes the weather. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369AF8) */
extern "C" {
extern MapModel* fn_8013B9A8(void);
extern void fn_80312378(void*, void*, void*);

struct WeatherP {
    u8 pad0[0x30];
    u8 x30, x31, x32, x33, x34, pad35;
    s16 x36;
    f32 x38, x3c, x40;
    u8 pad44[4];
    Vec dir;      /* 0x48 */
    Vec lo;       /* 0x54 */
    Vec hi;       /* 0x60 */
    f32 x6c, x70;
    u8 pad74[4];
    u8 x78, x79, x7a, pad7b;
    void* x7c;
};
class WeatherParticles; /* fn_8014531C.cpp */
struct RainP {
    u8 pad0[0x30];
    u8 x30; s8 x31; u8 x32, pad33;
    f32 x34;
    void* x38;
    WeatherParticles* x3c;
};
extern void* fn_80083B84(void*);
extern int fn_80068D74(void);
struct PNode { PNode* n; PNode* p; u8 x8[0x18]; };
struct PL { PNode** a; PNode** b; PNode** c; PNode* d; PNode* e; int f; };
struct RP2 { u8 pad0[0x30]; u8 x30, x31, x32, pad33; f32 x34; void* x38; PL* x3c; };
extern void fn_80145078(RP2*, WeatherP*);
extern int fn_80144BAC(void*, Vec*, u8);
extern void fn_80010788(int, int, void*, void*);
extern void fn_80144CD0(void*);
extern void* fn_8001D3B4(const char* path); /* read a texture file */

/* E_MapSandStorm */
struct SandStorm {
    u8 pad0[0x30];
    u8 x30;
    s8 sound;  /* 0x31: a sound to stop at the end, -1 = none */
    u8 pad32[2];
    f32 x[2];  /* 0x34: offset of its two layers, x */
    f32 y[2];  /* 0x3C: and y */
    Vec cam;   /* 0x44: where the camera looked in the last frame */
    void* tpl; /* 0x50 */
};

#if TARGET_PC
extern u8 lbl_80386540[];
#else
extern void* lbl_80386540[7];
#endif

/* Starts the sandstorm; fn_80144938 moves it. */
void fn_80144888(SandStorm* p) {
    WeatherP* w = (WeatherP*)fn_80083B84(lbl_80386540);
    w->x34 = 0x40;
    p->tpl = fn_8001D3B4("zmap/common.tpl");
    p->cam.x = 0.0f;
    p->cam.y = 0.0f;
    p->cam.z = 0.0f;
    p->sound = -1;
    p->x[0] = 0.0f;
    p->y[0] = 0.0f;
    p->x[1] = 0.0f;
    p->y[1] = 0.0f;
    if (w->x32 == 0) {
        w->x6c = 2.0f;
        w->x70 = 1.0f;
    } else {
        w->x6c = 3.0f;
        w->x70 = 0.5f;
    }
}

#if TARGET_PC
/* Host: fe10/gekko.h */
static inline void OSInitFastCast(void) { fe10_fastcast_init(); }
#else
static inline void OSInitFastCast(void) {
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr 0x392, r3
        li r3, 5
        oris r3, r3, 5
        mtspr 0x393, r3
        li r3, 6
        oris r3, r3, 6
        mtspr 0x394, r3
        li r3, 7
        oris r3, r3, 7
        mtspr 0x395, r3
    }
}
#endif
static inline PNode* Next(PL* l, PNode* q) {
    if (q == 0) return l->d;
    return q->n;
}

/* Process classes of the weather effects (.data 80386490-8038655C), in the original order: fn_80146BAC reaches them all
 * from the start of the block. One dtk label, lbl_803864B4, covers four of them. The snow's class has no end marker;
 * its last command, the main callback, never ends. (Where "E_MapCloud" goes in .rodata: see fn_801445E8.cpp.) */
#if TARGET_PC
extern u8 lbl_80386490[];
extern u8 lbl_803864B4[];
#define sMapSnow (lbl_803864B4 + 0x24)
#define sKanekoRain (lbl_803864B4 + 0x44)
#define sMapWave (lbl_803864B4 + 0x68)
#else /* the port takes the data objects from the dtk split */
extern void fn_801442E0(void*);
extern void fn_80144324(void*);
extern void fn_80144B2C(void*);
extern void fn_80144BA8(void*);
extern void fn_801458B4(void*);
extern void fn_8014597C(void*);
#pragma push
#pragma pool_strings off /* the names are objects of their own, not part of the pool */
void* lbl_80386490[9] = {
    (void*)0x2003, (void*)"E_MapCloud", (void*)0x1007, (void*)0x2004, (void*)fn_801442E0, (void*)0x100A,
    (void*)0x201A, (void*)fn_80144324, 0,
};
void* lbl_803864B4[9] = {
    (void*)0x2003, (void*)"E_MapSandStorm", (void*)0x1007, (void*)0x2004, (void*)fn_80144B2C, (void*)0x100A,
    (void*)0x201A, (void*)fn_80144BA8, 0,
};
static void* sMapSnow[8] = {
    (void*)0x2003, (void*)"E_MapSnow", (void*)0x1007, (void*)0x2004, (void*)fn_801458B4, (void*)0x100A,
    (void*)0x201A, (void*)fn_8014597C,
};
#pragma pop
#endif

void fn_80145704(RP2* r) {
    int i;
    int n = 1;
    WeatherP* w = (WeatherP*)fn_80083B84(lbl_80386540);
    if (w->x30 && (w->x32 || fn_80068D74())) {
        OSInitFastCast();
        if (r->x32) n = 0x3C;
        r->x32 = 0;
        for (i = 0; i < n; i++) {
            {
                int j;
                for (j = 0; j < w->x33; j++) fn_80145078(r, w);
            }
            {
                PNode* q = 0;
                while ((q = Next(r->x3c, q)) != 0) {
                    if (fn_80144BAC(q->x8, &w->dir, w->x34) == 0) {
                        PL* l = r->x3c;
                        if (q) {
                            if (q->n) q->n->p = q->p;
                            if (q->p) q->p->n = q->n;
                            if (q == l->d) l->d = q->n;
                            if (q == l->e) l->e = q->p;
                            *--l->c = q;
                            l->f--;
                        }
                    }
                }
            }
        }
        fn_80010788(3, 0x9B, (void*)fn_80144CD0, r);
    }
}

struct SnowP {
    u8 pad0[0x30];
    u8 x30; s8 x31; u8 x32; u8 pad33;
    u16 x34, x36;
    s8 x38;
    u8 pad39[3];
    void* x3c;
    void* x40;
    s16* x44;
    u8* x48;
};
extern u8 lbl_803EC898[];
extern int fn_80007630(void*, const char*);
extern u8* fn_800080B8(void*);
extern void fn_8031292C(void*, f32, f32, f32);
extern void fn_80312DB4(void*, Vec*, Vec*);
extern void* fn_800791B0(int);
extern u32 fn_80089ED0(void);
extern void DCFlushRange(void*, u32);

void fn_801461D8(void* s_) { SnowP* s = (SnowP*)s_;
    WeatherP* w = (WeatherP*)fn_80083B84(lbl_80386540);
    u8 mtx[0x30];
    s->x30 = 1;
    s->x38 = -1;
    s->x36 = 0x100;
    s->x34 = 0x100;
    s->x32 = 0x10;
    switch (w->x32) {
    case 0:
        w->lo.x = -8.0f;
        w->lo.y = 0.01f;
        w->lo.z = -8.0f;
        w->hi.x = *(int*)lbl_803EC898 + 8;
        w->hi.y = 0.01f;
        w->hi.z = *(int*)(lbl_803EC898 + 4) + 8;
        s->x31 = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        w->lo.x = -32.0f;
        w->lo.y = 0.01f;
        w->lo.z = -32.0f;
        w->hi.x = 32.0f;
        w->hi.y = 0.01f;
        w->hi.z = 32.0f;
        s->x31 = 5;
        break;
    }
    {
        void* o = w->x7c;
        if (o) {
            int k = fn_80007630(o, "rain");
            if (k >= 0) {
                u8* tbl = fn_800080B8(o);
                {
                    Vec a = {-0.5f, -0.5f, -0.5f};
                    w->lo = a;
                }
                {
                    Vec a = {0.5f, 0.5f, 0.5f};
                    w->hi = a;
                }
                fn_8031292C(mtx, 1.0f / s->x31, 1.0f / s->x31, 1.0f / s->x31);
                fn_80312378(mtx, tbl + k * 0x30, mtx);
                fn_80312DB4(mtx, &w->lo, &w->lo);
                fn_80312DB4(mtx, &w->hi, &w->hi);
            }
        }
    }
    s->x3c = fn_8001D3B4("zmap/common.tpl");
    s->x40 = fn_800791B0((s->x34 << 3) * 6);
    {
        u32 a, b;
        s16* q;
        int i;
        s->x44 = (s16*)fn_800791B0(((s->x36 << 1)) * 6);
        q = s->x44;
        a = (int)(256.0f * (w->hi.x - w->lo.x));
        b = (int)(256.0f * (w->hi.z - w->lo.z));
        for (i = 0; i < s->x36 * 2; i += 2) {
            u32 r = fn_80089ED0();
            q[0] = q[3] = r % a;
            r = fn_80089ED0();
            q[2] = q[5] = r % b;
            r = fn_80089ED0();
            q[1] = r % 0x300;
            q[4] = q[1] + 0x100;
            q += 6;
        }
    }
    DCFlushRange(s->x44, s->x36 * 0xC);
    s->x48 = (u8*)fn_800791B0(s->x32 * 8);
    {
        int i;
        for (i = 0; i < s->x32; i++) {
            *(f32*)(s->x48 + i * 8 + 4) = -1.0f;
        }
    }
}

#if !TARGET_PC
extern void fn_80146928(void*);
extern void fn_801469BC(void*);
extern void fn_801469C0(void*);
extern void fn_801469D4(void*);
extern void fn_80146A44(void*);
extern void fn_80146A48(void);
#pragma push
#pragma pool_strings off
static void* sKanekoRain[9] = {
    (void*)0x2003, (void*)"E_KanekoRain", (void*)0x1007, (void*)0x2004, (void*)fn_80146928, (void*)0x100A,
    (void*)0x201A, (void*)fn_801469BC, 0,
};
static void* sMapWave[9] = {
    (void*)0x2003, (void*)"E_MapWave", (void*)0x1007, (void*)0x2004, (void*)fn_801469C0, (void*)0x100A,
    (void*)0x201A, (void*)fn_801469D4, 0,
};
void* lbl_80386540[7] = {
    (void*)0x2003, (void*)"E_MapWeather", (void*)0x2004, (void*)fn_80146A44, (void*)0x201A, (void*)fn_80146A48, 0,
};
#pragma pop
#endif

extern void* fn_80081050(void*, void*);
extern void fn_80082230(void*);
#if TARGET_PC
extern FE10_PROTO void fn_80135F90(MapModel*, p32arg, void*, int, int, p32arg);
#else
extern void fn_80135F90(MapModel*, int, void*, int, int, int);
#endif
extern void fn_801444B8(void);
extern void fn_8014531C(RainP*);
extern void* fn_800E4060(const char*, void*);
extern int fn_8013B664(MapModel*);
struct W1 { u8 pad0[0x30]; f32 x30; f32 x34; void* x38; };
struct WF { u8 pad0[0x30]; u8* x30; };

void fn_80146BAC(WeatherP* w, int kind) {
    if (w->x31 != kind) {
        fn_80082230(w);
        w->x31 = kind;
        if (w->x32 == 0) {
            switch (kind = (u8)kind) {
            case 1:
            case 2:
            {
                W1* a = (W1*)fn_80081050(lbl_80386490, w);
                WeatherP* b = (WeatherP*)fn_80083B84(lbl_80386540);
                b->x3c = 0.1f;
                b->dir.x = 0.1f;
                b->dir.y = 0.05f;
                b->dir.z = 0.0f;
                b->x34 = 0;
                a->x30 = 0.0f;
                a->x34 = 0.0f;
                a->x38 = fn_8001D3B4("zmap/common.tpl");
                fn_80135F90(fn_8013B9A8(), 0, (void*)fn_801444B8, 0, 0x40E0, 2);
                break;
            }
            case 4:
                { void* q = fn_80081050(sKanekoRain, w); fn_801461D8(q); WeatherP* b = (WeatherP*)fn_80083B84(lbl_80386540); b->x34 = 0x80; }
                break;
            case 5:
                { void* q = fn_80081050(sKanekoRain, w); fn_801461D8(q); WeatherP* b = (WeatherP*)fn_80083B84(lbl_80386540); b->x34 = 0x40; }
                break;
            case 6:
                { void* q = fn_80081050(sKanekoRain, w); fn_801461D8(q); WeatherP* b = (WeatherP*)fn_80083B84(lbl_80386540); b->x34 = 0xFF; }
                break;
            case 7:
            case 8:
            case 9:
            case 0x13:
            {
                RainP* r = (RainP*)fn_80081050(sMapSnow, w);
                r->x30 = kind;
                fn_8014531C(r);
                break;
            }
            case 0xB:
            {
                SandStorm* d = (SandStorm*)fn_80081050(lbl_803864B4, w);
                d->x30 = 0;
                fn_80144888(d);
                break;
            }
            }
        } else {
            switch (kind = (u8)kind) {
            case 4:
                { void* q = fn_80081050(sKanekoRain, w); fn_801461D8(q); WeatherP* b = (WeatherP*)fn_80083B84(lbl_80386540); b->x34 = 0x80; }
                break;
            case 5:
                { void* q = fn_80081050(sKanekoRain, w); fn_801461D8(q); WeatherP* b = (WeatherP*)fn_80083B84(lbl_80386540); b->x34 = 0x40; }
                break;
            case 6:
                { void* q = fn_80081050(sKanekoRain, w); fn_801461D8(q); WeatherP* b = (WeatherP*)fn_80083B84(lbl_80386540); b->x34 = 0xFF; }
                break;
            case 7:
            case 8:
            case 9:
            case 0x13:
            {
                RainP* r = (RainP*)fn_80081050(sMapSnow, w);
                r->x30 = kind;
                fn_8014531C(r);
                break;
            }
            case 0xB:
            {
                SandStorm* d = (SandStorm*)fn_80081050(lbl_803864B4, w);
                d->x30 = 0;
                fn_80144888(d);
                break;
            }
            case 0xC:
            case 0x14:
            {
                WF* f = (WF*)fn_80081050(sMapWave, w);
                u8* e = (u8*)fn_800E4060("EID_AIR_WAVE_2D", f);
                f->x30 = e;
                if (e) {
                    *(s16*)(*(u8**)(e + 0x30) + 8) = 800;
                    *(u32*)(*(u8**)(f->x30 + 0x30) + 0x18) |= 4;
                    *(u32*)(*(u8**)(f->x30 + 0x30) + 0x18) &= ~0x8000;
                }
                break;
            }
            }
        }
        {
            MapModel* mm = fn_8013B9A8();
            if (mm) {
                int v = fn_8013B664(mm);
                switch (w->x31) {
                case 0x13:
                    w->x34 = v * 0xFF / 100;
                    break;
                default:
                    break;
                }
            }
        }
    }
}
}
