/* The fog of war on the map (the whole original file, 801475F4-801485FC; names guessed): a picture with one pixel for
 * each tile, laid over the map model. When the sight changes, one process fades the picture into the next one and
 * another fades the units in and out. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369BA8) */

struct TexObj { u8 data[0x20]; }; /* GXTexObj */

/* The map (struct Map of rH_80112B48/map.h): only the grid this file reads. */
struct Map {
    s32 w;
    s32 h;
    u8 pad8[0x200D - 8];
    u8 sight[0x40 * 0x40]; /* 0x200D: 0 in the fog of war */
};

struct Unit {
    u8 pad0[0x33];
    u8 alpha;       /* 0x33 */
    u8 pad34[0xEC - 0x34];
    void* model;    /* 0xEC */
    u8 padF0[4];
    struct UnitArmy* army; /* 0xF4 */
    u8 padF8[0x10C - 0xF8];
    u32 flags;      /* 0x10C: 0x40 = out of sight, 0x200 = that has just changed */
    u8 pad110[0x3F0 - 0x110];
};
struct UnitArmy {
    u8 pad0[8];
    u8 id; /* 0x8 */
};

/* E_MapSightChanged and E_UnitSightChanged */
struct SightProc {
    u8 pad0[0x60];
    int t; /* 0x60: frame of the fade, up to 16 */
};

extern "C" {

extern Map lbl_803EC898;
extern Unit* lbl_804CB810; /* the units, numbers 1 to 0xFE */
extern u8 lbl_804CB830;    /* fog of war mode: 1 black, 2 white, 3 only the outer edge, 0 none */

/* The variables, .sbss 0x804CB870-0x804CB876 and .bss 0x80413EA0-0x80413F0C. */
extern u8 lbl_804CB870;     /* are the textures there? */
extern u8 lbl_804CB871;     /* index of the picture that is drawn */
extern s16 lbl_804CB872;    /* its width */
extern s16 lbl_804CB874;    /* and height */
extern TexObj lbl_80413EA0[3];
extern u8* lbl_80413F00[3]; /* their pixels, I4 */
extern u8 lbl_804CA734;     /* brightness of the tiles out of sight; fn_80136164 reads the one of the map */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
u8 lbl_804CB870;
u8 lbl_804CB871;
s16 lbl_804CB872;
s16 lbl_804CB874;
TexObj lbl_80413EA0[3];
u8* lbl_80413F00[3];
#endif

extern MapModel* fn_8013B9A8(void);
extern u32 fn_8013B9CC(void); /* is it loaded? */
extern void fn_8013602C(MapModel*, void* material, void* func); /* takes a function off the map's materials */
#if TARGET_PC
extern FE10_PROTO void fn_80135F90(MapModel*, p32arg, void*, int, int, p32arg);
#else
extern void fn_80135F90(MapModel*, int material, void* func, int need, int reject, int when); /* puts one on them */
#endif
extern int fn_8011799C(Map*, int x, int y);             /* is the tile on the map? */
extern void fn_8012D908(void);                          /* put the units on the ground of their tiles again */
extern void fn_800F3F08(Unit*, int alpha);
extern f32 fn_8001EF30(f32 from, f32 to, f32 total, f32 now);

extern void* fn_80078CCC(int size, const char* name, int);
extern void* fn_80078D9C(int size, const char* name, int);
extern void fn_80078E24(void*);                         /* free */
extern void fn_8017F464(void*, int value, int size);    /* fill with words */
extern void fn_8017F4A0(void* to, void* from, u32 size);
extern void* memset(void*, int, u32);
extern void DCFlushRange(void*, u32);

extern void* fn_800811E4(void* script, void* parent);   /* start a process that the parent waits for */
extern void* fn_80083B84(void* script);                 /* find the process of a script */
extern void fn_800846BC(void* script);                  /* end it */
extern void fn_80083B78(void* proc);                    /* end its 0x201A command */

/* GX, most of it through the wrappers of rA_800068A0/fn_80021754.c */
extern int fn_80011E28(void);                           /* next free TEV stage */
extern int fn_80011F38(void);                           /* next free texture coordinate */
extern int fn_80011EB4(void);                           /* next free texture map */
extern int fn_80011FC4(void);                           /* next free texture matrix */
extern void fn_80019D9C(void* mtx);                     /* model matrix of the current draw */
extern void fn_80022254(TexObj*, int map);
extern void fn_80021F7C(int coord, int type, int src, int mtx);
extern void fn_80021CB4(int stage, int coord, int map, int color);
extern void fn_80021D18(int stage, int op, int bias, int scale, int clamp, int out);
extern void fn_80021D9C(int stage, int op, int bias, int scale, int clamp, int out);
extern void fn_80021E20(int stage, int a, int b, int c, int d);
extern void fn_80021E8C(int stage, int a, int b, int c, int d);
extern void fn_80305A40(TexObj*, void* image, int w, int h, int fmt, int wrapS, int wrapT, int mip); /* GXInitTexObj */
extern void fn_80305C94(TexObj*, int minFilt, int magFilt, int biasClamp, int edgeLod, int aniso, f32 minLod,
                        f32 maxLod, f32 bias);          /* GXInitTexObjLOD */
extern void fn_80307F10(void* mtx, int id, int type);   /* GXLoadTexMtxImm */
extern void fn_80312318(void*);                         /* PSMTXIdentity */
extern void fn_80312378(void* a, void* b, void* ab);    /* PSMTXConcat */
extern void fn_803128AC(void*, f32, f32, f32);          /* PSMTXTrans */
extern void fn_80312D2C(void*, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS,
                        f32 transT);                    /* C_MTXLightOrtho */

int fn_801476E8(void);
void fn_801478F4(u8* src);
void fn_80147EF4(int k);

/* Makes the textures and draws the first picture. */
void fn_801475F4(void) {
    u8** image = lbl_80413F00;
    TexObj* tex = lbl_80413EA0;
    int i;
    lbl_804CB870 = 1;
    lbl_804CB871 = 0;
    lbl_804CB872 = 0x80;
    lbl_804CB874 = 0x80;
    for (i = 0; i < 3; i++, image++, tex++) {
        *image = (u8*)fn_80078CCC(0x2000, "", 0);
        fn_80305A40(tex, *image, 0x80, 0x80, 0, 0, 0, 0);
        fn_80305C94(tex, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        DCFlushRange(*image, 0x2000);
    }
    fn_801476E8();
}

/* Draws the sight of now into the next texture, one pixel for each tile and an edge of one pixel around them. */
int fn_801476E8(void) {
    if (lbl_804CB870 == 0) return 0;
    lbl_804CB871 = (u8)(lbl_804CB871 + 1) % 3;
    if (lbl_804CB830 == 0) {
        fn_801478F4(0);
    } else {
        u8* b = (u8*)fn_80078D9C(-lbl_804CB874 * lbl_804CB872, "", 0);
        u32 c = (lbl_804CA734 << 8) + lbl_804CA734 + (lbl_804CA734 << 16) + (lbl_804CA734 << 24);
        switch (lbl_804CB830) {
        case 1:
        case 2:
        {
            int x;
            int y;
            u8* p;
            fn_8017F464(b, c, lbl_804CB874 * lbl_804CB872);
            p = b + lbl_804CB872;
            for (y = 1; y < lbl_804CB874 - 1; y++) {
                p++;
                for (x = 1; x < lbl_804CB872 - 1; x++, p++) {
                    if (lbl_803EC898.sight[(s8)(y - 1) * 0x40 + (s8)(x - 1)]) *p = 0xFF;
                }
                p++;
            }
            break;
        }
        case 3:
        {
            u8* p;
            int y;
            fn_8017F464(b, c, lbl_804CB874 * lbl_804CB872);
            p = b + lbl_804CB872;
            for (y = 1; y < lbl_804CB874 - 1; y++) {
                int x;
                p++;
                for (x = 1; x < lbl_804CB872 - 1; x++, p++) {
                    if (fn_8011799C(&lbl_803EC898, (s8)(x - 1), (s8)(y - 1))) *p = 0xFF;
                }
                p++;
            }
            break;
        }
        }
        fn_801478F4(b);
        fn_80078E24(b);
    }
    return 1;
}

/* Packs a picture of 8 bits into the current texture: its high nibbles, one 8x8 block at a time, a word of eight pixels
 * for each row of the block. 0 clears the texture.
 *
 * Loop shape: the pixel loop counts down (`while (n--)`) and indexes with its own `i`. The IR unroller skips that form
 * and the code generator unrolls it 8x, so all texels share the same registers. The extra index also makes the row body
 * long enough (18 instructions, limit 70 per unrolled loop) for the row loop to unroll 2x and not 4x. */
void fn_801478F4(u8* src) {
    if (src == 0) {
        fn_8017F464(lbl_80413F00[lbl_804CB871], 0, 0x2000);
    } else {
        int w = lbl_804CB872;
        int h = lbl_804CB874;
        u8* tile;
        u8* row;
        u32* d = (u32*)lbl_80413F00[lbl_804CB871];
        u32 v = 0;
        int y;
        int x;
        int r;
        for (y = 0; y < h; y += 8) {
            for (x = 0; x < w; x += 8) {
                tile = src + x;
                for (r = 0; r < 8; r++) {
                    int i = 0;
                    int n = 8;
                    row = tile + w * (y + r);
                    while (n--) {
                        v <<= 4;
                        v |= (row[i++] >> 4) & 0xF;
                    }
                    *d++ = v;
                }
            }
        }
    }
    DCFlushRange(lbl_80413F00[lbl_804CB871], 0x2000);
}

void fn_80147B58(void);

/* The materials of the map draw the picture when there is fog of war. */
void fn_80147AF8(void) {
    if (lbl_804CB830 == 0) {
        fn_8013602C(fn_8013B9A8(), 0, fn_80147B58);
    } else {
        fn_80135F90(fn_8013B9A8(), 0, fn_80147B58, 0, 0, 2);
    }
}

/* Lays the picture over what a material of the map draws: the colour is multiplied by it, or in the white fog goes to
 * white. */
void fn_80147B58(void) {
    u8 trans[0x30];
    u8 proj[0x30];
    u8 mtx[0x30];
    int a, b, c, d;
    if (lbl_804CB830 == 0) return;
    fn_80312D2C(proj, 64.0f, -64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_803128AC(trans, -63.0f, -63.0f, 0.0f);
    fn_80019D9C(mtx);
    fn_80312378(trans, mtx, mtx);
    fn_80312378(proj, mtx, mtx);
    a = fn_80011E28();
    b = fn_80011F38();
    c = fn_80011EB4();
    d = fn_80011FC4();
    fn_80022254(&lbl_80413EA0[lbl_804CB871], c);
    fn_80307F10(mtx, d, 1);
    fn_80021F7C(b, 1, 0, d);
    fn_80021CB4(a, b, c, 4);
    switch (lbl_804CB830) {
    case 1:
        fn_80021E20(a, 0xF, 0, 8, 0xF);
        fn_80021D18(a, 0, 0, 0, 1, 0);
        break;
    case 2:
        fn_80021E20(a, 0xC, 0xF, 8, 0);
        fn_80021D18(a, 0, 0, 0, 1, 0);
        break;
    case 3:
        fn_80021E20(a, 0xF, 0, 8, 0xF);
        fn_80021D18(a, 0, 0, 0, 1, 0);
        break;
    }
    fn_80021E8C(a, 7, 7, 7, 0);
    fn_80021D9C(a, 0, 0, 0, 1, 0);
}

/* The same for something drawn in the coordinates of the tiles (fn_80137724). */
void fn_80147D78(void) {
    u8 trans[0x30];
    u8 proj[0x30];
    u8 mtx[0x30];
    int a;
    int b;
    int c;
    int d;
    fn_80312D2C(proj, 64.0f, -64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_803128AC(trans, -63.0f, -63.0f, 0.0f);
    fn_80312318(mtx);
    fn_80312378(trans, mtx, mtx);
    fn_80312378(proj, mtx, mtx);
    a = fn_80011E28();
    b = fn_80011F38();
    c = fn_80011EB4();
    fn_80022254(&lbl_80413EA0[lbl_804CB871], c);
    d = fn_80011FC4();
    fn_80307F10(mtx, d, 1);
    fn_80021F7C(b, 1, 0, d);
    fn_80021CB4(a, b, c, 0xFF);
    fn_80021E20(a, 0xF, 0, 8, 0xF);
    fn_80021D18(a, 0, 0, 0, 1, 0);
    fn_80021E8C(a, 7, 7, 7, 0);
    fn_80021D9C(a, 0, 0, 0, 1, 0);
}

/* Mixes the other two pictures into the current one, k / 128 of the new one. */
void fn_80147EF4(int k) {
    u8* a = lbl_80413F00[(lbl_804CB871 + 2) % 3];
    u8* b = lbl_80413F00[(lbl_804CB871 + 1) % 3];
    u8* d = lbl_80413F00[lbl_804CB871];
    int m = 0x80 - k;
    int i;
    for (i = 0; i < 0x80; i++) {
        int j;
        for (j = 0; j < 0x40; j++) {
            *d++ = ((*a & 0xF) * k + (*b & 0xF) * m >> 7) + (((*a & 0xF0) * k + (*b & 0xF0) * m >> 7) & 0xF0);
            a++;
            b++;
        }
    }
    DCFlushRange(lbl_80413F00[lbl_804CB871], 0x2000);
}

/* E_MapSightChanged: one texture keeps the old picture and the next one gets the new one. From now on the map draws the
 * third, where fn_80147EF4 mixes the two; it starts as a copy of the old one. */
void fn_80148198(SightProc* p) {
    u8* d;
    int i;
    p->t = 0;
    for (i = 1; i < 3; i++) {
        d = lbl_80413F00[(lbl_804CB871 + i) % 3];
        fn_8017F4A0(d, lbl_80413F00[lbl_804CB871], 0x2000);
        DCFlushRange(d, 0x2000);
    }
    fn_801476E8();
    lbl_804CB871 = (u8)(lbl_804CB871 + 1) % 3;
}

void fn_80148270(SightProc* p) {
    p->t++;
    fn_80147EF4((u8)fn_8001EF30(0.0f, 128.0f, 16.0f, p->t));
    if (p->t == 16) fn_80083B78(p);
}

/* End callback: only the new picture. */
void fn_801482F8(void) { fn_80147EF4(0x80); }

/* E_UnitSightChanged */
void fn_80148300(SightProc* p) { p->t = 0; }

static inline Unit* UnitAt(int i) {
    return i != 0 ? &lbl_804CB810[i - 1] : 0;
}

/* Fills bytes (std::fill): the value goes through a reference, so a constant is an object of its own. */
static inline void Fill(u8* first, u8* last, const int& value) { memset(first, (u8)value, last - first); }

/* Marks the armies of a list that 0xFF closes. */
static inline void Mark(u8* on, u8* q) {
    while (*q != 0xFF) { on[*q] = 1; q++; }
}

/* The units of the enemy that came in sight appear and those that went out of sight vanish, in 16 frames. */
void fn_8014830C(SightProc* p) {
    p->t++;
    u8 list[2] = {1, 0xFF};
    u8 on[0xB];
    Fill(on, on + 0xB, 0);
    Mark(on, list);
    {
        int i;
        for (i = 1; i <= 0xFE; i++) {
            Unit* u = UnitAt((u8)i);
            if (u->model && on[u->army->id] && (u->flags & 0x200)) {
                int a;
                if (u->flags & 0x40) {
                    if (u->alpha == 0) continue;
                    a = fn_8001EF30(255.0f, 0.0f, 16.0f, p->t);
                } else {
                    if ((s32)u->alpha == 0xFF) continue;
                    a = fn_8001EF30(0.0f, 255.0f, 16.0f, p->t);
                }
                fn_800F3F08(u, a);
            }
        }
    }
    if (p->t == 16) fn_80083B78(p);
}

/* End callback */
void fn_801484B0(void) { fn_8012D908(); }

extern void* lbl_80386698[10];
extern void* lbl_803866C0[10];
#if !TARGET_PC /* the port takes the data objects from the dtk split */
u8 lbl_804CA734 = 0x80;

/* Script words: 0x2003 name, 0x1008 end another process of the script, 0x2004 end callback, 0x200F call, 0x201A call
 * every frame until fn_80083B78, 0 end. */
#pragma push
#pragma pool_strings off /* the names are objects of their own, in front of the pool of the functions */
void* lbl_80386698[10] = {
    (void*)0x2003, (void*)"E_MapSightChanged",
    (void*)0x1008,
    (void*)0x2004, (void*)fn_801482F8,
    (void*)0x200F, (void*)fn_80148198,
    (void*)0x201A, (void*)fn_80148270,
    0,
};
void* lbl_803866C0[10] = {
    (void*)0x2003, (void*)"E_UnitSightChanged",
    (void*)0x1008,
    (void*)0x2004, (void*)fn_801484B0,
    (void*)0x200F, (void*)fn_80148300,
    (void*)0x201A, (void*)fn_8014830C,
    0,
};
#pragma pop
#endif

static inline BOOL HasFog(void) { return lbl_804CB830 == 1 || lbl_804CB830 == 2; }

/* The sight of the units changed: starts both. */
void fn_801484B4(void* parent) {
    if (fn_8013B9CC()) {
        if (HasFog()) {
            fn_800811E4(lbl_80386698, parent);
            fn_800811E4(lbl_803866C0, parent);
        }
    }
}

/* Is one of them still running? */
int fn_8014852C(void) {
    if (fn_80083B84(lbl_80386698)) return 1;
    return fn_80083B84(lbl_803866C0) != 0;
}

/* Frees the textures. */
void fn_8014857C(void) {
    int i;
    fn_800846BC(lbl_803866C0);
    fn_800846BC(lbl_80386698);
    for (i = 0; i < 3; i++) {
        fn_80078E24(lbl_80413F00[i]);
        lbl_80413F00[i] = 0;
    }
    lbl_804CB870 = 0;
}

} /* extern "C" */
