/* E_MapShader, the process behind the moving materials of the map (names guessed): its script and callbacks, its start
 * and the memory of the water's ripples, which fn_80143908.cpp moves. Feeds only link unit 80140BA4-801442E0: the script
 * is defined here. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_803699B0) */

/* The process (MapEffect of u_80140BA4.h). */
struct MapShader {
    u8 pad0[0x30];
    u32 time;         /* 0x30: of the pulsing tint (fn_80141650) */
    f32 scroll;       /* 0x34: of the water (fn_801420B0) */
    void* mirrorWork; /* 0x38: memory of the picture that the water mirrors, */
    void* mirror;     /* 0x3C: the picture, which fn_80140E68 draws */
    void* x40;
    u8* work;         /* 0x44: memory of the ripples */
    u8* tex;          /* 0x48: 32x32 IA8 texture being drawn */
    u8* back;         /* 0x4C: texture being written */
    f32* s;           /* 0x50: heights, 32x32 */
    f32* t;           /* 0x54 */
    f32* vs;          /* 0x58: speeds */
    f32* vt;          /* 0x5C */
};

extern "C" {

extern MapModel* fn_8013B9A8(void);
extern void fn_8013602C(MapModel*, void* material, void* func); /* takes a function off the map's materials */
extern void fn_80010788(int layer, int priority, void* draw, void* arg); /* queue a draw function */
extern void* fn_80081050(void* script, void* parent);           /* start a process */
extern u8* fn_80078D9C(u32 size, const char* name, int);
extern void fn_80078E24(void*);                                 /* free */
extern void fn_8017F464(void*, int value, u32 size);            /* fill with words */
extern void DCFlushRange(void*, u32);
extern int fn_8030585C(int w, int h, int fmt, int mip, int maxLod); /* GXGetTexBufferSize */
extern u32 fn_80089ED0(void);                                   /* random number */
extern void fn_80140E68(void);
extern void fn_80143908(MapShader*);
extern void fn_80143D88(MapShader*);

/* The start: puts the draw functions on the materials. */
void fn_801435E0(MapShader* p) { fn_80143D88(p); }

/* The end: takes them off and frees the textures. */
void fn_801435E4(MapShader* p) {
    MapModel* mm = fn_8013B9A8();
    if (mm) fn_8013602C(mm, 0, 0);
    p->mirror = 0;
    p->x40 = 0;
    p->s = 0;
    p->t = 0;
    p->vs = 0;
    p->vt = 0;
    fn_80078E24(p->mirrorWork);
    p->mirrorWork = 0;
    fn_80078E24(p->work);
    p->work = 0;
}

/* Every frame */
void fn_80143660(MapShader* p) {
    MapModel* mm;
    fn_80143908(p);
    if (p->mirror) fn_80010788(0, 0x42, fn_80140E68, 0);
    mm = fn_8013B9A8();
    if (mm) {
        p->scroll += 0.01f;
        p->time += ((u8*)mm)[0x65];
    }
}

extern void* lbl_80386468[10];
#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* 0x2003 name, 0x100A go on in the next frame, 0x2004 end callback, 0x200F call, 0x201A call every frame, 0 end */
#pragma push
#pragma pool_strings off /* the name is an object of its own, in front of the pool of the functions */
void* lbl_80386468[10] = {
    (void*)0x2003, (void*)"E_MapShader",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_801435E4,
    (void*)0x200F, (void*)fn_801435E0,
    (void*)0x201A, (void*)fn_80143660,
    0,
};
#pragma pop
#endif

void* fn_801436DC(void* parent) { return fn_80081050(lbl_80386468, parent); }

/* Makes the ripples: two textures and two fields of random heights and speeds. Returns the size of their memory. */
u32 fn_801436EC(MapShader* p) {
    if (p->tex) return 0;
    int texSize = fn_8030585C(0x20, 0x20, 3, 0, 0);
    int texs = texSize * 2;
    u32 size = texs + 0x4000;
    p->work = fn_80078D9C(size, "", 0);
    DCFlushRange(p->work, size);
    p->tex = p->work;
    p->back = p->work + texSize;
    fn_8017F464(p->work, 0x80808080, texs);
    u8* q = p->work + texs;
    p->s = (f32*)q;
    p->t = (f32*)(q + 0x1000);
    p->vs = (f32*)(q + 0x2000);
    p->vt = (f32*)(q + 0x3000);
    fn_8017F464(q, 0, 0x4000);
    for (int y = 0; y < 0x20; y++) {
        for (int x = 0; x < 0x20; x++) {
            int i = x + y * 0x20;
            p->s[i] = ((f32)(fn_80089ED0() % 100) - 50.0f) / 200.0f;
            p->t[i] = ((f32)(fn_80089ED0() % 100) - 50.0f) / 200.0f;
            p->vs[i] = ((f32)(fn_80089ED0() % 100) - 50.0f) / 200.0f;
            p->vt[i] = ((f32)(fn_80089ED0() % 100) - 50.0f) / 200.0f;
        }
    }
    return size;
}

/* Bytes of the map model that map3d.h does not name (MapView of u_80140BA4.h) */
#define MIRROR(mm) (((u8*)(mm))[0x56]) /* the water mirrors the map */
#define WARP(mm) (((u8*)(mm))[0x60])   /* bit 0: the ripples warp the water, bit 1: and the mirrored picture */
#define TINT(mm) (((u8*)(mm))[0x64])   /* 1 pulsing (fn_80141650), 2 constant */

extern u8 lbl_804CB84C; /* wrapped scrolling on */
#if TARGET_PC
extern FE10_PROTO MapGroup* fn_80135F90(MapModel*, const char*, void*, u32, u32, p32arg);
extern FE10_PROTO int fn_801CA138(MapGroup*, const char*, void*, p32arg);
#else
/* Puts a function on the materials of a name, 0 = on all of them, in the groups that have all the flags `need` and none
 * of `reject`. Returns the last one of these groups. */
extern MapGroup* fn_80135F90(MapModel*, const char* material, void* func, u32 need, u32 reject, int when);
extern int fn_801CA138(MapGroup*, const char* material, void* func, int when); /* in one group */
#endif
extern int fn_801357C8(MapModel*, u32 flags); /* has a group one of these flags? */

/* the functions of the materials */
extern void fn_8014348C(void);
extern void fn_80141650(void*, void*, void*, void*);
extern void fn_80141DCC(void*, void*, void*, void*);
extern void fn_801420B0(void*, void*, void*, void*);
extern void fn_80142C44(void);
extern void fn_80142D90(void*, void*, void*, void*);
#if TARGET_PC
extern FE10_PROTO void fn_80143054(void*, void*, ptr32<const void>, ptr32<const void>);
#else
extern void fn_80143054(void*, void*, void*, void*);
#endif
extern void fn_80143180(void*);
extern void fn_80143374(void*, void*, void*);
extern void fn_80143390(void);
extern void fn_80143464(void);
extern void fn_801435A4(void);

/* The picture that the water mirrors, half as wide as the screen (RGB565) */
static inline void MakeMirror(MapShader* p) {
    u32 size = fn_8030585C(0x130, 0x1C0, 4, 0, 0);
    p->mirrorWork = fn_80078D9C(size, "", 0);
    DCFlushRange(p->mirrorWork, size);
    {
        void* q = p->mirrorWork;
        p->x40 = 0;
        p->mirror = q;
    }
}

void fn_80143D88(MapShader* p) {
    MapModel* mm;
    MapGroup* g2;
    int off;
    const char* s;
    int i;
    p->time = 0;
    p->scroll = 0.0f;
    p->mirrorWork = 0;
    p->mirror = 0;
    p->x40 = 0;
    p->work = 0;
    p->tex = 0;
    p->back = 0;
    p->s = 0;
    p->t = 0;
    p->vs = 0;
    p->vt = 0;
    mm = fn_8013B9A8();
    if (mm == 0) return;
    switch (mm->xb1) {
    case 0:
        fn_80135F90(mm, "map_base", (void*)fn_80141650, 0, 0, 1);
        fn_80135F90(mm, "map_wall", (void*)fn_80141650, 0, 0, 1);
        if (lbl_804CB84C) fn_80135F90(mm, "map_move", (void*)fn_80143374, 0, 0, 2);
        if (mm->flags & 4) fn_80135F90(mm, 0, (void*)fn_80141DCC, 0x110, 0, 2);
        if (mm->flags & 0x10) {
            for (i = 0, off = 0; i < mm->nGroup; off += 0xC0, i++) {
                g2 = (MapGroup*)((u8*)mm->group + off);
                if ((g2->flags & 0x2000) && fn_801CA138(g2, "map_trans", (void*)fn_80142C44, 2) == 0) {
                    fn_801CA138(g2, 0, (void*)fn_80142C44, 2);
                }
            }
        }
        if ((mm->flags & 0x20) && fn_80135F90(mm, "map_water", (void*)fn_801420B0, 0, 0, 1)) {
            if (MIRROR(mm) && fn_801357C8(mm, 0x8000000)) {
                fn_80135F90(mm, "map_water", (void*)fn_80143180, 0, 0, 1);
                MakeMirror(p);
            }
            if (WARP(mm)) fn_801436EC(p);
        }
        break;
    case 1:
    case 2:
    case 3:
    {
        MapGroup* g;
        fn_80135F90(mm, "map_base", (void*)fn_80141650, 0, 0, 1);
        fn_80135F90(mm, "map_wall", (void*)fn_80141650, 0, 0, 1);
        if ((mm->flags & 4) && fn_80135F90(mm, "kbground", (void*)fn_80142D90, 0x110, 0, 2) == 0) {
            fn_80135F90(mm, 0, (void*)fn_80142D90, 0x110, 0, 2);
        }
        s = "kbwater";
        g = fn_80135F90(mm, s, (void*)fn_80143054, 0, 0, 1);
        if (g == 0) {
            s = "map_water";
            g = fn_80135F90(mm, s, (void*)fn_801420B0, 0, 0, 1);
        }
        if (g) {
            if (MIRROR(mm) && fn_801357C8(mm, 0x8000000)) {
                fn_80135F90(mm, s, (void*)fn_80143180, 0, 0, 1);
                MakeMirror(p);
            }
            if (WARP(mm)) fn_801436EC(p);
        } else if (MIRROR(mm) && fn_801357C8(mm, 0x8000000) && fn_80135F90(mm, "kbref", (void*)fn_80143180, 0, 0, 2)) {
            MakeMirror(p);
        }
        break;
    }
    }
    fn_80135F90(mm, "lightband", (void*)fn_80143390, 0, 0, 2);
    fn_80135F90(mm, "lightband", (void*)fn_80143464, 0, 0, 4);
    if (WARP(mm) && fn_80135F90(mm, "kbwave", (void*)fn_801435A4, 0, 0, 2)) fn_801436EC(p);
    switch (TINT(mm)) {
    case 2:
        fn_80135F90(mm, 0, (void*)fn_8014348C, 0, 0x80000, 2);
        break;
    default:
        break;
    }
}

} /* extern "C" */
