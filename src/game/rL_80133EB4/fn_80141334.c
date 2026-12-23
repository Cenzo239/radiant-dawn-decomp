/* Warp stage of the map's projected texture layers (proposed name: MapSetIndWarp). Loads the warp texture
 * of the map's effect data, projects it from straight above the map origin and attaches it to the TEV stage
 * `tev` as an indirect texture. The indirect stage is set up once and shared by later calls.
 *
 * The translation unit looks like C99: `ProjectFromAbove` (guessed name) assigns compound literals to its vectors.
 * The eye literal has one .rodata template for all expansions and the constant up literal gets a new one per
 * expansion, which is the original's layout from lbl_8036991C on. fn_80141650, fn_80141DCC, fn_801420B0 and
 * fn_80142D90 use the same inline; the second pass of fn_801420B0 is where `flip` is seen set. */
#pragma c99 on
#include "game/rL_80133EB4/u_80140BA4.h"

extern void fn_8001E51C(f32 m[2][3]);   /* identity */
extern int fn_800120A0(void);           /* last indirect stage handed out, 4 if none */
extern int fn_80012048(void);           /* next free indirect stage */
extern void fn_80305A40(TexObj* obj, void* image, int w, int h, int fmt, int wrapS, int wrapT, int mip); /* GXInitTexObj */
extern void fn_80305C94(TexObj* obj, int minFilt, int magFilt, int biasClamp, int edgeLod, int aniso, f32 minLod,
                        f32 maxLod, f32 bias);                                                          /* GXInitTexObjLOD */
extern void fn_80306934(int stage, int scaleS, int scaleT);                                             /* GXSetIndTexCoordScale */
extern void fn_80306A38(int stage, int coord, int map);                                                 /* GXSetIndTexOrder */
extern void fn_80306B6C(int tev, int stage, int isSigned, int replace, int mtx);                        /* GXSetTevIndWarp */
extern void fn_803067E0(int id, f32 m[2][3], int scale);                                                /* GXSetIndTexMtx */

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

int fn_80141334(int tev) {
    MapView* map = fn_8013B9A8();
    if (map == NULL) return 0;
    MapEffect* effect = map->effect;
    if (effect == NULL) return 0;
    if (effect->warpTex == NULL) return 0;
    int scale = map->warpScale;
    f32 size = map->warpSize / 2.0f;
    size *= 5.0f * map->scale;
    if (0.0f == size) return 0;
    int stage = fn_800120A0();
    if (stage == 4) {
        Mtx mtx;
        Mtx model;
        f32 ind[2][3];
        TexObj tex;

        fn_80019D9C(model);
        fn_80305A40(&tex, effect->warpTex, 32, 32, 3, 1, 1, 0);
        fn_80305C94(&tex, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        stage = fn_80012048();
        int coord = fn_80011F38();
        int texMap = fn_80011EB4();
        int texMtx = fn_80011FC4();
        fn_8001E51C(ind);
        fn_803067E0(2, ind, scale);
        ProjectFromAbove(map, mtx, model, 0.0f, 0.0f, size, size, 0);
        fn_80307F10(mtx, texMtx, 0);
        fn_80021F7C(coord, 0, 0, texMtx);
        fn_80022254(&tex, texMap);
        fn_80306A38(stage, coord, texMap);
        fn_80306934(stage, 0, 0);
    }
    fn_80306B6C(tev, stage, 1, 0, 2);
    return 1;
}
