#include "game/rG_800A3D88/types.h"

/* The code strings of 0x800A91C0-0x800AA444 are one read-only pool (lbl_803653B8, 0x87 bytes), and all but the first are
 * used here: Shift-JIS names of settings (fn_800A84A4) and of a flag (fn_800A7460) in the battle data file. */
#pragma pool_strings on
#pragma readonly_strings on

#define STR_OUTLINE "\x97\xD6\x8A\x73\x82\xCC\x94\x5A\x82\xB3"                          /* 0x00 "outline density" */
#define STR_AIR_HEIGHT "\x8F\xE3\x8B\xF3\x8D\x82\x93\x78"                               /* 0x0B "sky height" */
#define STR_CENTER "\x92\x86\x90\x53\x94\x7A\x92\x75"                                   /* 0x14 "at the centre" */
#define STR_BGM_TIME "\x82\x61\x82\x66\x82\x6C\x88\xC3\x93\x5D\x8E\x9E\x8A\xD4"         /* 0x1D "BGM darkening time" */
#define STR_DARK_BACK "\x94\x77\x8C\x69\x88\xC3\x93\x5D\x8A\x84\x8D\x87"                /* 0x2C "background darkening ratio" */
#define STR_DARK_SKY "\x8B\xF3\x88\xC3\x93\x5D\x8A\x84\x8D\x87"                         /* 0x39 "sky darkening ratio" */
#define STR_DARK_FOG "\x83\x74\x83\x48\x83\x4F\x88\xC3\x93\x5D\x8A\x84\x8D\x87"         /* 0x44 "fog darkening ratio" */
#define STR_DARK_UNIT "\x83\x86\x83\x6A\x83\x62\x83\x67\x88\xC3\x93\x5D\x8A\x84\x8D\x87" /* 0x53 "unit darkening ratio" */
#define STR_DARK_TIME "\x88\xC3\x93\x5D\x8E\x9E\x8A\xD4"                                /* 0x64 "darkening time" */
#define STR_BGM_VOLUME "\x82\x61\x82\x66\x82\x6C\x88\xC3\x93\x5D\x89\xB9\x97\xCA"       /* 0x6D "BGM darkening volume" */
#define STR_SPACE "\x96\x82\x8B\xF3\x8A\xD4\x90\xD8\x91\xD6"                            /* 0x7C "magic space change" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the first string of the pool belongs to fn_800A91C4 (in a file
 * of its own); with it here the others have their original offsets. */
#pragma push
#pragma force_active off
static void firstPoolString(const char** p) { *p = STR_OUTLINE; }
#pragma pop
#endif

// Battle scene: setup once the models are ready, darkening and drawing helpers.
extern "C" {
struct Ev { u8 p[0x32]; u8 m32; u8 p33[0x50 - 0x33]; void* m50; struct Res* m54; };
struct Res { u8 m8pad[8]; u8 m8; u8 m9; };
struct ChI {
    u8 p[0x30];
    void* m30;
    u8 p34[0x50 - 0x34];
    u32 m50;
    u8 m54;
    s8 m55;
    u8 p56[0x78 - 0x56];
    void* m78;
    void* m7c;
    ChI* m80;
};
struct Sky { u8 p[0x30]; u8 m30; u8 p31[0x3C - 0x31]; void* m3c; }; /* E_BSkyActor: shown, ..., its model */
struct Bat {
    u8 p[0x30];
    Ev* m30;
    Sky* m34;
    Sky* m38; /* the sky of the other space (fn_800AA1E4) */
    ChI* e[2];
    struct { u8 p[0x80]; void* m80; }* m44;
    u8 p48[7];
    u8 m4f;
};
void fn_800AABEC(Ev*);
void fn_800AEC54(void*);
void fn_800AEC70(void*);
int fn_800BD280(ChI*);
void fn_800B29D0(ChI*);
void fn_800B2810(ChI*, int, f32);
void fn_8027DF74(void*, f32, f32, f32);
f32 fn_800A84A4(const char*);
void fn_800B2994(ChI*, f32);
void fn_800AAB94(Ev*, f32);
#if TARGET_PC
FE10_PROTO ptr32<void> fn_800A7460(void*, const char*);
#else
void* fn_800A7460(void*, const char*);
#endif
void fn_800AA848(Ev*, ChI*);
static inline ChI* At(Bat* b, int i) { if (i < 0) return NULL; return b->e[i]; }
#define ADV(q) (q = (Bat*)((u8*)q + 4))
static inline ChI* At2(Bat* q, int i) { if (i < 0) return NULL; return q->e[0]; }
ChI* fn_800A93B8(Bat* b, int v) {
    for (int i = 0; i < 2; i++) {
        if (fn_800BD280(At(b, i)) != 0 && v == At(b, i)->m55) {
            return At(b, i);
        }
    }
    return NULL;
}
void fn_800A95F4(Bat* b) {
/*P*/
ChI* a;
int i;
Bat* q;
u8 m;
void* w;
ChI* o;
/*E*/
    fn_800AABEC(b->m30);
    fn_800AEC54(b->m34);
    fn_800AEC70(b->m38);
    int m2 = b->m30->m32;
    m = m2;
    for (q = b, i = 0; i < 2; i++, ADV(q)) {
        a = At2(q, i);
        o = At(b, 1 - i);
        if (!fn_800BD280(a) || !fn_800BD280(o)) o = NULL;
        fn_800B29D0(a);
        fn_800B2810(a, m, 0.0f);
        a->m80 = o;
    }
    w = b->m44->m80;
    if (w != NULL) fn_8027DF74(w, 0.0f, 0.0f, 0.0f);
    Res* r = b->m30->m54;
    if (r != NULL) {
        f32 t = (int)r->m9;
        if (0.0f == t) t = fn_800A84A4(STR_AIR_HEIGHT);
        switch (b->m30->m32) {
        case 2:
        case 3:
            for (q = b, i = 0; i < 2; i++, ADV(q)) {
                if (fn_800BD280(At2(q, i))) fn_800B2994(At2(q, i), t);
            }
            fn_800AAB94(b->m30, t);
            if (w != NULL) fn_8027DF74(w, 0.0f, t, 0.0f);
            break;
        }
        for (q = b, i = 0; i < 2; i++, ADV(q)) {
            if (fn_800BD280(At2(q, i))) {
                if (r->m8 & 1) At2(q, i)->m50 |= 0x2000;
                else At2(q, i)->m50 &= ~0x2000;
                if (fn_800A7460(At2(q, i)->m78, STR_CENTER)) fn_800AA848(b->m30, At2(q, i));
            }
        }
    }
}

struct Eff { u8 p[0x34]; void* m34; };
void fn_8013B270(void*);
void fn_8013B1F4(void*);
void fn_8013B21C(void*, void*);
Eff* fn_800B5784(ChI*, int);
void fn_800A98C0(Bat* b) {
    void* g = b->m30->m50;
    if (g != NULL) {
        fn_8013B270(g);
        fn_8013B1F4(g);
        fn_8013B21C(g, b->m34->m3c);
        for (int i = 0; i < 2; i++) {
            fn_8013B21C(g, At(b, i)->m30);
            for (int j = 0; j < 2; j++) {
                if (fn_800B5784(At(b, i), j) != NULL) {
                    fn_8013B21C(g, fn_800B5784(At(b, i), j)->m34);
                }
            }
        }
    }
}

void fn_800A9E64(Bat*, int, int);
void fn_80250D64(int, f32, f32);
void fn_80020EEC();
void fn_80083F0C(int); /* ends all processes of a layer */
void fn_800E4548();
void fn_800A8B70();
void fn_80011CBC(void (*)(), void*);
static inline f32 MsPerFrame(void) { return 1000.0f / 60.0f; }
/* The body of fn_800A9FC8. */
static inline void SetBgm(Bat* b, int v, int t) {
    if (v < 0) {
        v = fn_800A84A4(STR_BGM_VOLUME);
    }
    if (t < 0) {
        t = fn_800A84A4(STR_BGM_TIME);
        if (v != 100) {
            t *= 2;
        }
    }
    fn_80250D64(3, 0.01f * v, t * MsPerFrame());
}
void fn_800A99C4(Bat* b) {
    fn_800A9E64(b, 100, -1);
    SetBgm(b, 100, -1);
    fn_80020EEC();
    fn_80083F0C(100);
    fn_800E4548();
    fn_80011CBC(fn_800A8B70, NULL);
}

void fn_8017EA78(int, int, int, int, int, Bat*); /* fades the lights of one kind */
void fn_8017F194(int, int, int, Bat*);           /* fades the fog */
#pragma push
#pragma use_lmw_stmw on
void fn_800A9E64(Bat* b, int v, int t) {
    int a = v, c = v, e = v, d = v;
    if (v < 0) {
        a = fn_800A84A4(STR_DARK_BACK);
        c = fn_800A84A4(STR_DARK_SKY);
        e = fn_800A84A4(STR_DARK_FOG);
        d = fn_800A84A4(STR_DARK_UNIT);
    }
    if (t < 0) {
        t = fn_800A84A4(STR_DARK_TIME);
        if (v == 100) t *= 2;
    }
    if (v != b->m4f) {
        fn_8017EA78(0, a, a, t, 0, b);
        fn_8017EA78(1, a, a, t, 0, b);
        fn_8017EA78(3, c, c, t, 0, b);
        fn_8017EA78(2, d, 100, t, 0, b);
        fn_8017F194(e, t, 0, b);
        b->m4f = v;
    }
}
#pragma pop

/* Fades the music to v percent in t frames; -1: the volume and the time for the darkened scene, from the data file. */
void fn_800A9FC8(Bat* b, int v, int t) {
    if (v < 0) {
        v = fn_800A84A4(STR_BGM_VOLUME);
    }
    if (t < 0) {
        t = fn_800A84A4(STR_BGM_TIME);
        if (v != 100) {
            t *= 2;
        }
    }
    fn_80250D64(3, 0.01f * v, t * MsPerFrame());
}

/* The process that waits until the screen filter hides the picture, then changes the space (fn_800AA098). */
struct Changer {
    u8 p[0x30];
    int m30; /* 1: back to the map */
    u16 m34; /* number of the filter */
};
struct Filter { u8 p[0x3C]; u16 m3c; };
u16 fn_80175E5C(); /* next number for a screen filter */
void fn_800AE8F4(Sky*, const char*); /* loads a sky by its name */
Changer* fn_80081194(void*, Bat*);
Filter* fn_8017C218(int, Bat*);
void fn_8017C1AC(Filter*, int);
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_803821E0[];
#else
void fn_800AA098(Changer*);
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own */
/* Its script. Command words: rJ_800799AC/NOTES.md, "Script format". */
void* lbl_803821E0[6] = {
    (void*)0x2003, (void*)"E_SpaceChanger",
    (void*)0x100A,                     /* wait one frame */
    (void*)0x201A, (void*)fn_800AA098, /* every frame until it is done */
    0,
};
#pragma pop
#endif
/* Changes the map for another sky (name), or back again (NULL). */
void fn_800AA1E4(Bat* b, const char* name) {
    u16 id = fn_80175E5C();
    int back;
    if (name != NULL) {
        if (b->m38->m30 != 0) return;
        fn_800AE8F4(b->m38, name);
        back = 0;
    } else {
        if (b->m38->m30 == 0) return;
        back = 1;
    }
    Changer* p = fn_80081194(lbl_803821E0, b);
    p->m34 = id;
    p->m30 = back;
    Filter* f = fn_8017C218(2, b);
    if (f != NULL) {
        fn_8017C1AC(f, (int)fn_800A84A4(STR_SPACE));
        f->m3c = id;
    }
}

void fn_800AA2BC(Bat* b, ChI* c) {
    for (int i = 0; i < 2; i++) {
        if (fn_800BD280(At(b, i)) != 0) {
            At(b, i)->m50 &= ~0x800000;
        }
    }
    if (c != NULL) {
        c->m50 |= 0x800000;
    }
}

#if TARGET_PC
FE10_PROTO void fn_8000FF74(p32arg);
FE10_PROTO void fn_800104DC(p32arg);
FE10_PROTO void fn_80020764(int, int, int, int, p32arg);
FE10_PROTO p32ret fn_80020E74(void);
FE10_PROTO void fn_801764F8(int, int, int, int, p32arg);
#else
void fn_8000FF74(int);
void fn_800104DC(int);
void fn_80020764(int, int, int, int, int);
int fn_80020E74();
void fn_801764F8(int, int, int, int, int);
#endif
void fn_8017659C(int, int, int, int, int, u8*, int, f32);
unsigned long long fn_8017DA30(int, int);
void fn_800AA360(u8 a) {
    u8 col[4];
    if (fn_8017DA30(0, 0x80) == 0) {
        col[0] = a;
        col[1] = a;
        col[2] = a;
        col[3] = a;
        int t = fn_80020E74();
        fn_8000FF74(0);
        fn_801764F8(0, 0, 0x260, 0x1C0, t);
        fn_8017659C(0, 0, 0x260, 0x1C0, 1, col, t, 0.0f);
        fn_800104DC(0);
    }
}

void fn_800AA400() {
    fn_8000FF74(0);
    fn_80020764(0, 0, 0x260, 0x1C0, 0);
    fn_800104DC(0);
}
}
