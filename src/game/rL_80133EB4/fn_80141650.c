/* fn_80141650 (0x77C; proposed name: DrawModelProjectedTint): draws a map model whose two texture layers go into TEV
 * registers of their own, optionally tints the second one with a pulsing constant colour (map->tintMode == 1), and
 * blends both with the map texture projected from straight above. Sibling of fn_80141DCC, fn_801420B0 and fn_80142D90;
 * `ProjectFromAbove` is the same inline as in fn_80141334.c, fn_80141DCC.c and fn_801420B0.c. Names are guessed.
 *
 * What the register allocation needs:
 *   - `stage`, `coord`, `texMap` and `texMtx` are shared by the passes, as in fn_801420B0. The first pass is coloured in
 *     their declaration order, later passes in order of first use.
 *   - `blend` is an array that SetBlendInputs reaches through a pointer, so its elements only move to registers once the
 *     rest of the code is generated. That ranks them behind every temporary, and they are coloured right after the
 *     parameters, last element first (r20, r26, r19). As plain variables they come before the parameters and take their
 *     registers. That the base layer's register sits in the same array as the two inputs is a guess. */
#pragma c99 on
#include "game/rL_80133EB4/u_80140BA4.h"

extern int fn_800120D4(void);              /* next free TEV register */
extern int fn_8001212C(int reg);           /* colour input that reads a TEV register */
extern int fn_800121C8(int konst);         /* konst colour selector */
extern void fn_80021FF0(int stage, int sel);
extern f32 fn_8001EF44(f32 from, f32 to, int period, int now);
extern void fn_80013CF0(Model*, void*, Material*);

/* Texture matrix `out` for positions of `model`, projected from above (x, z) in map space; w and h are half sizes. */
static inline void ProjectFromAbove(MapView* map, Mtx out, Mtx model, f32 x, f32 z, f32 w, f32 h, BOOL flip) {
    Mtx look;
    Mtx light;
    Mtx rot;
    Vec eye;
    Vec at;
    Vec up;

    eye = (Vec){x, 1.0f, z};
    at = (Vec){x, 0.0f, z};
    up = (Vec){0.0f, 0.0f, -1.0f};
    fn_8001E6D0(map->mtx, rot);
    fn_80312DB4(map->mtx, &eye, &eye);
    fn_80312DB4(map->mtx, &at, &at);
    fn_80312DB4(rot, &up, &up);
    fn_80312AC0(look, &eye, &up, &at);
    if (flip) h *= -1.0f;
    if (map->mirrored) w *= -1.0f;
    fn_80312D2C(light, -h, h, -w, w, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_80312378(look, model, look);
    fn_80312378(light, look, out);
}

static inline void SetColor(Color* dst, Color src) { dst->r = src.r; dst->g = src.g; dst->b = src.b; dst->a = src.a; }

/* blend[0] is the TEV register of the base layer; sets blend[1] and blend[2] to the colour inputs that read it and
 * the second layer's register. */
static inline void SetBlendInputs(int* blend, int layerReg) {
    int* in = &blend[1];

    in[0] = fn_8001212C(blend[0]);
    in[1] = fn_8001212C(layerReg);
}

void fn_80141650(Model* a, void* cam, Material* mat, void* res) {
    Mtx mtx;
    Mtx model;
    TexObj tex;
    Color col;
    MapView* map;
    MapEffect* effect;
    int layerReg;
    int tintStage;
    int konst;
    int sel;
    int texNo;
    int stage;
    int coord;
    int texMap;
    int texMtx;
    int blend[3];

    map = fn_8013B9A8();
    if (map == NULL) return;
    effect = map->effect;
    if (effect == NULL) return;
    fn_80019D9C(model);
    f32 unit = 5.0f * map->scale;
    ProjectFromAbove(map, mtx, model, unit * (0x40 - map->originX), unit * (0x40 - map->originZ), 64.0f * unit, 64.0f * unit, 0);
    col.r = a->r * 255 / 128;
    col.g = a->g * 255 / 128;
    col.b = a->b * 255 / 128;
    col.a = a->a * 255 / 255;
    fn_80021958(4, col);
    texNo = mat->layers->tex;
    fn_80006A64(res, &tex, texNo);

    /* base layer */
    coord = fn_80011F38();
    stage = fn_80011E28();
    texMap = fn_80011EB4();
    blend[0] = fn_800120D4();
    fn_80022254(&tex, texMap);
    fn_80021CB4(stage, coord, texMap, 4);
    fn_80021F7C(coord, 0, 4, 0x3C);
    fn_80021D18(stage, 0, 0, 0, 1, blend[0]);
    fn_80021E20(stage, 0xF, 8, 0xA, 0xF);
    fn_80021D9C(stage, 0, 0, 0, 1, blend[0]);
    fn_80021E8C(stage, 7, 7, 7, 7);

    /* second layer: same texture, second set of texture coordinates */
    coord = fn_80011F38();
    stage = fn_80011E28();
    texMap = fn_80011EB4();
    layerReg = fn_800120D4();
    fn_80022254(&tex, texMap);
    fn_80021CB4(stage, coord, texMap, 4);
    fn_80021F7C(coord, 0, 5, 0x3C);
    fn_80021D18(stage, 0, 0, 0, 1, layerReg);
    fn_80021E20(stage, 0xF, 8, 0xA, 0xF);
    fn_80021D9C(stage, 0, 0, 0, 1, layerReg);
    fn_80021E8C(stage, 7, 7, 7, 7);

    /* pulsing tint: adds or subtracts the colour, whichever half of the period it is */
    if (map->tintMode == 1) {
        fn_80011F38();
        tintStage = fn_80011E28();
        blend[2] = fn_8001212C(layerReg);
        konst = fn_80012170();
        sel = fn_800121C8(konst);
        SetColor(&col, map->tint);
        int pulse = fn_8001EF44(0.0f, 255.0f, 0x1000, effect->time);
        if (pulse >= 0x80) {
            pulse -= 0x80;
            fn_80021D18(tintStage, 0, 0, 0, 1, layerReg);
        } else {
            pulse = 0x80 - pulse;
            col.r >>= 1;
            col.g >>= 1;
            col.b >>= 1;
            fn_80021D18(tintStage, 1, 0, 0, 1, layerReg);
        }
        col.r = fn_8001EF30(0.0f, col.r, 128.0f, pulse);
        col.g = fn_8001EF30(0.0f, col.g, 128.0f, pulse);
        col.b = fn_8001EF30(0.0f, col.b, 128.0f, pulse);
        fn_80306EA0(konst, col);
        fn_80021FF0(tintStage, sel);
        fn_80021CB4(tintStage, 0xFF, 0xFF, 4);
        fn_80021E20(tintStage, 0xF, blend[2], 0xE, blend[2]);
        fn_80021D9C(tintStage, 0, 0, 0, 1, layerReg);
        fn_80021E8C(tintStage, 7, 7, 7, 7);
    }

    /* both layers, blended by the projected map texture */
    texMtx = fn_80011FC4();
    fn_80307F10(mtx, texMtx, 0);
    coord = fn_80011F38();
    fn_80021F7C(coord, 0, 0, texMtx);
    stage = fn_80011E28();
    texMap = fn_80011EB4();
    SetBlendInputs(blend, layerReg);
    fn_80006A64(res, &tex, texNo + 1);
    fn_80022254(&tex, texMap);
    fn_80021CB4(stage, coord, texMap, 4);
    fn_80021D18(stage, 0, 0, 0, 1, 0);
    fn_80021E20(stage, blend[1], blend[2], 8, 0xF);
    fn_80021D9C(stage, 0, 0, 0, 1, 0);
    fn_80021E8C(stage, 7, 7, 7, 6);
    fn_800140A0(a, cam);
    fn_80013CF0(a, cam, mat);
}
