/* fn_802167C8: base constructor of the forge's item lists. It takes the rows from the chapter's file or, when there is
   none, from the built-in table. Field names are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/forge_tu.h"
extern "C" {
extern u8 lbl_8038FAA0[], lbl_803CAB38[];
const char** fn_8006074C(void*);
void fn_80290D04(char*, int, const char*, ...);
void* fn_80076F54(const char*);

/* The built-in rows: what each weapon kind can be forged from. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const ForgeRow lbl_803715F0[];
#else
#pragma push
#pragma pool_strings off
#define KIND(kind, iron, slim, steel, silver, hand, fire, thunder, wind, light, dark) \
    { kind, "MDV_IRN", iron }, { kind, "MDV_SLM", slim }, { kind, "MDV_STL", steel }, { kind, "MDV_SLV", silver }, \
    { kind, "MDV_HND", hand }, { kind, "MDV_FI", fire }, { kind, "MDV_TH", thunder }, { kind, "MDV_WD", wind }, \
    { kind, "MDV_LIT", light }, { kind, "MDV_D", dark }
static const ForgeRow lbl_803715F0[6 * 10] = {
    KIND("MIK_SW", "IID_IRONSWORD", "IID_DELICATESWORD", "IID_STEELSWORD", "IID_SILVERSWORD", 0, 0, 0, 0, 0, 0),
    KIND("MIK_LA", "IID_IRONLANCE", "IID_DELICATELANCE", "IID_STEELLANCE", "IID_SILVERLANCE", "IID_HANDSPEAR", 0, 0, 0, 0, 0),
    KIND("MIK_AX", "IID_IRONAXE", 0, "IID_STEELAXE", "IID_SILVERAXE", "IID_HANDAXE", 0, 0, 0, 0, 0),
    KIND("MIK_BW", "IID_IRONBOW", 0, "IID_STEELBOW", "IID_SILVERBOW", 0, 0, 0, 0, 0, 0),
    KIND("MIK_KN", "IID_IRONKNIFE", 0, "IID_STEELKNIFE", "IID_SILVERKNIFE", 0, 0, 0, 0, 0, 0),
    KIND("MIK_MG", 0, 0, 0, 0, 0, "IID_FIRE", "IID_THUNDER", "IID_WIND", "IID_LIGHT", "IID_WORM"),
};
#undef KIND
#pragma pop
#endif

struct W68 { WF w; int a40; LN l44; u8 x4c; s16 x4e, x50, x52, x54, x56; u8 p[8]; void* x60; int x64, x68; const ForgeRow* x6c; };
W68* fn_802167C8(W68* o, int x, int y, int w, int h, int z, int fl) {
    char buf[0x20];
    gInit((G40*)o, x, y, (s16)x + (s16)w, (s16)y + (s16)h, w, h, z, 0x10);
    o->w.vt = lbl_8038FAA0;
    o->x4c = 1;
    o->x4e = 0;
    o->x50 = -0x8000;
    o->x52 = -0x8000;
    o->x54 = 0x20;
    o->x56 = 1;
    o->x60 = fl ? fn_80079150(0xc) : 0;
    o->x64 = 0;
    o->x68 = 0;
    o->x6c = 0;
    ((Lst*)o)->v2C();
    fn_80290D04(buf, 0x20, "FSHOP_ITEMS_%s", *fn_8006074C(lbl_803CAB38));
    o->x6c = (const ForgeRow*)fn_80076F54(buf);
    if (!o->x6c) o->x6c = lbl_803715F0;
    return o;
}
}
