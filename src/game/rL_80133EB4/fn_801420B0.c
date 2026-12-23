#pragma c99 on
#include "game/rL_80133EB4/u_80140BA4.h"

typedef struct {
    u8 pad0[2];
    Color ambient; /* 0x2 */
} LightSet;

extern void* fn_80007F10(Model*);
extern LightSet* fn_80010C18(int);
extern LightSet* fn_80010BB0(int);
extern void fn_80011280(LightSet*);
extern void fn_80021B2C(int);
extern void fn_80021A08(int, int, int, int, int, int, int);
extern void fn_800218A8(int chan, Color c);
extern void fn_8000AE38(f32 track, void* anim, int id, f32* out);
extern int fn_80012218(int);
extern void fn_80022050(int stage, int sel);
extern f32 fn_80140BA4(void);
extern int fn_80141334(int stage);

void pool_9910(void) {
    volatile Vec up = {0.0f, 1.0f, 0.0f};
}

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

void pool_9928(MapView* map, Mtx m) {
    ProjectFromAbove(map, m, m, 0.0f, 0.0f, 1.0f, 1.0f, 0);
    ProjectFromAbove(map, m, m, 0.0f, 0.0f, 1.0f, 1.0f, 0);
    ProjectFromAbove(map, m, m, 0.0f, 0.0f, 1.0f, 1.0f, 0);
}

void fn_801420B0(Model* a, void* cam, Material* mat, void* res) {
    Mtx mtx;
    Mtx model;
    TexObj tex;
    Color col;
    MapView* map;
    MapEffect* effect;
    void* anim;
    LightSet* light;
    int texNo;
    int stage;
    int coord;
    int texMap;
    int texMtx;
    f32 unit;

    map = fn_8013B9A8();
    if (map == NULL) return;
    effect = map->effect;
    if (effect == NULL) return;
    anim = fn_80007F10(a);
    if (a->light < 0) light = fn_80010C18(a->light);
    else light = fn_80010BB0(a->light);
    Vec scroll1 = {1.0f, 0.5f, 0.0f};
    Vec scroll2 = {0.5f, 1.0f, 0.0f};
    f32 size = 3.2f;
    texNo = mat->layers->tex;
    fn_80021B2C(1);
    fn_80021A08(0, 1, 0, 0, 1, 2, 2);
    fn_80021A08(2, 0, 0, 0, 0, 2, 2);
    col.r = a->r * 255 / 128;
    col.g = a->g * 255 / 128;
    col.b = a->b * 255 / 128;
    col.a = a->a * 255 / 255;
    fn_80021958(4, col);
    fn_800218A8(4, light->ambient);
    fn_80011280(light);
    fn_80019D9C(model);
    if (anim) {
        fn_8000AE38(0.0f, anim, 0, &scroll1.x);
        fn_8000AE38(1.0f, anim, 0, &scroll1.y);
        fn_8000AE38(2.0f, anim, 0, &scroll2.x);
        fn_8000AE38(3.0f, anim, 0, &scroll2.y);
    }
    f32 k = effect->scrollScale;
    unit = 5.0f * map->scale;
    scroll1.x *= k;
    scroll1.y *= k;
    scroll2.x *= k;
    scroll2.y *= k;

    ProjectFromAbove(map, mtx, model, -scroll1.x * unit, -scroll1.y * unit, size * unit, size * unit, 0);
    texMtx = fn_80011FC4();
    fn_80307F10(mtx, texMtx, 0);
    coord = fn_80011F38();
    stage = fn_80011E28();
    texMap = fn_80011EB4();
    fn_80006A64(res, &tex, texNo);
    fn_80022254(&tex, texMap);
    fn_80021F7C(coord, 0, 0, texMtx);
    fn_80021CB4(stage, coord, texMap, 4);
    u32 alpha = map->layerAlpha;
    col.a = alpha;
    if (alpha < 0xFF) {
        f32 now = fn_80140BA4();
        col.a = fn_8001EF30(alpha, 0.8f * alpha, 1.0f, now);
    }
    int konst = fn_80012170();
    int sel = fn_80012218(konst);
    fn_80306EA0(konst, col);
    fn_80022050(stage, sel);
    fn_80021E20(stage, 0xF, 8, 0xA, 0xF);
    fn_80021D18(stage, 0, 0, 0, 1, 0);
    fn_80021E8C(stage, 7, 7, 7, 6);
    fn_80021D9C(stage, 0, 0, 0, 1, 0);
    if (map->warpFlags & 1) fn_80141334(stage);

    ProjectFromAbove(map, mtx, model, -scroll2.x * unit, -scroll2.y * unit, size * unit, size * unit, 1);
    texMtx = fn_80011FC4();
    fn_80307F10(mtx, texMtx, 0);
    coord = fn_80011F38();
    stage = fn_80011E28();
    texMap = fn_80011EB4();
    fn_80022254(&tex, texMap);
    fn_80021F7C(coord, 0, 0, texMtx);
    fn_80021CB4(stage, coord, texMap, 4);
    fn_80021E20(stage, 0xF, 8, 0xA, 0);
    fn_80021D18(stage, 0, 0, 3, 1, 0);
    fn_80021E8C(stage, 7, 7, 7, 0);
    fn_80021D9C(stage, 0, 0, 0, 1, 0);
    if (map->warpFlags & 1) fn_80141334(stage);

    if (map->baseMode != 0 && mat->layerCount > 1) {
        ProjectFromAbove(map, mtx, model, unit * (0x40 - map->originX), unit * (0x40 - map->originZ), 64.0f * unit, 64.0f * unit, 0);
        texMtx = fn_80011FC4();
        fn_80307F10(mtx, texMtx, 0);
        coord = fn_80011F38();
        stage = fn_80011E28();
        texMap = fn_80011EB4();
        fn_80006A64(res, &tex, texNo + 1);
        fn_80022254(&tex, texMap);
        fn_80021F7C(coord, 0, 0, texMtx);
        fn_80021CB4(stage, coord, texMap, 4);
        switch (map->baseMode) {
        case 1:
            fn_80021E20(stage, 0xF, 9, 0xD, 0);
            fn_80021D18(stage, 0, 0, 0, 1, 0);
            fn_80021E8C(stage, 7, 4, 6, 0);
            fn_80021D9C(stage, 1, 0, 0, 1, 0);
            break;
        case 2:
            fn_80021E20(stage, 0xF, 9, 0xD, 0);
            fn_80021D18(stage, 0, 0, 0, 1, 0);
            fn_80021E8C(stage, 7, 7, 7, 0);
            fn_80021D9C(stage, 0, 0, 0, 1, 0);
            break;
        case 3:
            fn_80021E20(stage, 0xF, 9, 0xD, 0);
            fn_80021D18(stage, 1, 0, 0, 1, 0);
            fn_80021E8C(stage, 7, 7, 7, 0);
            fn_80021D9C(stage, 0, 0, 0, 1, 0);
            break;
        case 4:
            fn_80021E20(stage, 0, 0xF, 9, 0xF);
            fn_80021D18(stage, 0, 0, 0, 1, 0);
            fn_80021E8C(stage, 0, 7, 4, 7);
            fn_80021D9C(stage, 0, 0, 0, 1, 0);
            break;
        }
    }
    fn_800140A0(a, cam);
}
