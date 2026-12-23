#ifndef RL_U_80140BA4_H
#define RL_U_80140BA4_H
/* Drawing of the map model's parts with textures projected from straight above (fn_80141334, fn_80141650, fn_80141DCC,
 * fn_801420B0, fn_80142D90): the types and calls the C files of link unit 80140BA4-801442E0 share. Names are guessed.
 *
 * The inline that builds the texture matrix, ProjectFromAbove, is not here but in every one of those files, with the
 * same text: MWCC makes the constant part of its `eye` literal (lbl_8036991C) where the inline is defined, and the
 * original has it between fn_80140C8C's vector and fn_80141334's. One header read at the top of the unit would put it
 * first; the generated unit keeps the first copy of the inline and drops the rest. */
#include "game/rL_80133EB4/types.h"

typedef f32 Mtx[3][4];
typedef struct { u8 data[0x20]; } TexObj;
typedef struct { u8 r, g, b, a; } Color;

/* Work of the map's effect process. */
typedef struct {
    u8 pad0[0x30];
    int time;        /* 0x30 */
    f32 scrollScale; /* 0x34 */
    u8 pad38[0x48 - 0x38];
    void* warpTex;   /* 0x48: 32x32 IA8 */
} MapEffect;

/* The map's 3D model (struct MapModel of map3d.h), as these functions see it. */
typedef struct {
    u8 pad0[0x14];
    MapEffect* effect; /* 0x14 */
    u8 pad18[0x54 - 0x18];
    u8 layerAlpha; /* 0x54 */
    u8 baseMode;   /* 0x55: how the map texture is combined with the layers, 0 = not drawn */
    u8 pad56[0x60 - 0x56];
    u8 warpFlags; /* 0x60: bit 0 = warp the layers */
    s8 warpScale; /* 0x61: exponent of the indirect matrix */
    u8 warpSize;  /* 0x62: width in tiles */
    u8 pad63;
    u8 tintMode; /* 0x64: 1 = pulsing tint */
    u8 pad65;
    Color tint; /* 0x66 */
    u8 pad6A[0xAB - 0x6A];
    s8 originX;  /* 0xAB */
    s8 originZ;  /* 0xAC */
    s8 areaX;    /* 0xAD: centre of the area the light texture covers */
    s8 areaZ;    /* 0xAE */
    u8 areaSize; /* 0xAF */
    u8 padB0[0xCC - 0xB0];
    u8 mirrored; /* 0xCC */
    u8 padCD[0xD0 - 0xCD];
    f32 scale; /* 0xD0 */
    u8 padD4[0xE4 - 0xD4];
    Mtx mtx; /* 0xE4 */
} MapView;

typedef struct {
    u8 pad0[8];
    u8 r, g, b, a; /* 0x8: 0x80 is full brightness */
    u8 padC[0x81 - 0xC];
    s8 light; /* 0x81 */
} Model;

typedef struct {
    u8 pad0[4];
    u16 tex; /* 0x4: first texture */
    u8 pad6[0x1C - 6];
} Layer;

typedef struct {
    u8 pad0[6];
    u8 layerCount; /* 0x6 */
    u8 pad7[0x14 - 7];
    Layer* layers; /* 0x14 */
} Material;

extern MapView* fn_8013B9A8(void);
extern void fn_80019D9C(Mtx m);            /* model matrix of the current draw */
extern void fn_8001E6D0(Mtx src, Mtx dst); /* rotation part */
extern int fn_80011E28(void);              /* next free TEV stage */
extern int fn_80011F38(void);              /* next free texture coordinate */
extern int fn_80011EB4(void);              /* next free texture map */
extern int fn_80011FC4(void);              /* next free texture matrix */
extern int fn_80012170(void);              /* next free konst colour */
extern void fn_80006A64(void* res, TexObj* obj, int index);
extern void fn_80022254(TexObj* obj, int map);
extern void fn_80021958(int chan, Color c);
extern void fn_80021F7C(int coord, int type, int src, int mtx);
extern void fn_80021CB4(int stage, int coord, int map, int color);
extern void fn_80021D18(int stage, int op, int bias, int scale, int clamp, int out);
extern void fn_80021D9C(int stage, int op, int bias, int scale, int clamp, int out);
extern void fn_80021E20(int stage, int a, int b, int c, int d);
extern void fn_80021E8C(int stage, int a, int b, int c, int d);
extern f32 fn_8001EF30(f32 from, f32 to, f32 total, f32 now);
extern void fn_800140A0(Model*, void*);
extern void fn_80306EA0(int id, Color c);                   /* GXSetTevKColor */
extern void fn_80307F10(Mtx m, int id, int type);           /* GXLoadTexMtxImm */
extern void fn_80312378(Mtx a, Mtx b, Mtx ab);              /* PSMTXConcat */
extern void fn_80312AC0(Mtx m, Vec* eye, Vec* up, Vec* at); /* C_MTXLookAt */
extern void fn_80312D2C(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT); /* C_MTXLightOrtho */
extern void fn_80312DB4(Mtx m, Vec* src, Vec* dst);         /* PSMTXMultVec */

#endif
