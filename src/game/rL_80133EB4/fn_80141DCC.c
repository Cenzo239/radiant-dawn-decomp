/* fn_80141DCC (0x2E4) and fn_80142D90 (0x2C4), proposed names SetMapLightTex and SetMapLightTexScaled: put a texture over
 * the TEV stages of a map model, projected from straight above. The first covers the area the map gives (centre
 * areaX/areaZ, areaSize wide), the second the same size in world units around the origin. The texture is the first one
 * of the material's last layer. `ProjectFromAbove` is the same inline as in fn_80141334.c, fn_80141650.c and
 * fn_801420B0.c. Names are guessed. */
#pragma c99 on
#include "game/rL_80133EB4/u_80140BA4.h"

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

void fn_80141DCC(Model* a, void* cam, Material* mat, void* res) {
    Mtx mtx;
    Mtx model;
    TexObj tex;
    int stage;
    int coord;
    int texMap;
    int texMtx;

    fn_80019D9C(model);
    stage = fn_80011E28();
    texMap = fn_80011EB4();
    coord = fn_80011F38();
    int texNo = mat->layers[mat->layerCount - 1].tex;
    MapView* map = fn_8013B9A8();
    f32 size = map->areaSize / 2;
    ProjectFromAbove(map, mtx, model, map->areaX, map->areaZ, size, size, 0);
    texMtx = fn_80011FC4();
    fn_80307F10(mtx, texMtx, 0);
    fn_80021F7C(coord, 0, 0, texMtx);
    fn_80006A64(res, &tex, texNo);
    fn_80022254(&tex, texMap);
    fn_80021CB4(stage, coord, texMap, 4);
    fn_80021D18(stage, 0, 0, 0, 1, 0);
    fn_80021E20(stage, 0xF, 0, 8, 0xF);
    fn_80021D9C(stage, 0, 0, 0, 1, 0);
    fn_80021E8C(stage, 7, 7, 7, 0);
}

void fn_80142D90(Model* a, void* cam, Material* mat, void* res) {
    Mtx mtx;
    Mtx model;
    TexObj tex;
    int stage;
    int coord;
    int texMap;
    int texMtx;

    fn_80019D9C(model);
    stage = fn_80011E28();
    texMap = fn_80011EB4();
    coord = fn_80011F38();
    int texNo = mat->layers[mat->layerCount - 1].tex;
    MapView* map = fn_8013B9A8();
    f32 unit = 5.0f * map->scale;
    f32 size = map->areaSize / 2 * unit;
    ProjectFromAbove(map, mtx, model, 0.0f, 0.0f, size, size, 0);
    texMtx = fn_80011FC4();
    fn_80307F10(mtx, texMtx, 0);
    fn_80021F7C(coord, 0, 0, texMtx);
    fn_80006A64(res, &tex, texNo);
    fn_80022254(&tex, texMap);
    fn_80021CB4(stage, coord, texMap, 4);
    fn_80021D18(stage, 0, 0, 0, 1, 0);
    fn_80021E20(stage, 0xF, 0, 8, 0xF);
    fn_80021D9C(stage, 0, 0, 0, 1, 0);
    fn_80021E8C(stage, 7, 7, 7, 0);
}
