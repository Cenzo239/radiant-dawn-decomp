/* GMap init. The zero stores are written out one by one; the source was probably array member constructors or loops. */
#include "game/rF_8017F400/u_801813D0.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036BA4C) */
extern "C" {
typedef struct GN { u8 pad[8]; s16 x8; u8 padA[0x18-0xA]; u32 x18; } GN;
typedef struct GM { u8 pad[0x30]; GN* node; } GM;
extern int fn_801D09F0(void);
extern char* strcpy(char*, const char*);
extern GM* fn_800E3C04(const char*, void*);
extern void fn_800E48AC(GM*, f32, f32, f32);
void fn_80183FE8(GMap* g, int idx, GMapInfo* r, void* arch) {
    char b[0x28];
    g->idx = idx;
    g->info = r;
    g->unk8 = 0;
    g->view[0] = 0.0f; g->view[1] = 0.0f; g->view[2] = 1.0f; g->view[3] = 1.0f;
    g->alpha = 0xff;
    g->z = idx * 10 + 0x3b6;
((u8*)g)[0x34] = 0; ((u8*)g)[0x3c] = 0; ((u8*)g)[0x44] = 0; ((u8*)g)[0x4c] = 0; ((u8*)g)[0x54] = 0; ((u8*)g)[0x5c] = 0; ((u8*)g)[0x64] = 0; ((u8*)g)[0x6c] = 0; ((u8*)g)[0x74] = 0; ((u8*)g)[0x7c] = 0; ((u8*)g)[0x84] = 0; ((u8*)g)[0x8c] = 0; ((u8*)g)[0x94] = 0; ((u8*)g)[0x9c] = 0; ((u8*)g)[0xa4] = 0; ((u8*)g)[0xac] = 0; ((u8*)g)[0xb4] = 0; ((u8*)g)[0xbc] = 0; ((u8*)g)[0xc4] = 0; ((u8*)g)[0xcc] = 0; ((u8*)g)[0xd5] = 0; ((u8*)g)[0xe1] = 0; ((u8*)g)[0xed] = 0; ((u8*)g)[0xf9] = 0; ((u8*)g)[0x105] = 0; ((u8*)g)[0x111] = 0; ((u8*)g)[0x11d] = 0; ((u8*)g)[0x129] = 0; ((u8*)g)[0x135] = 0; ((u8*)g)[0x141] = 0; ((u8*)g)[0x14d] = 0; ((u8*)g)[0x155] = 0; ((u8*)g)[0x15d] = 0; ((u8*)g)[0x165] = 0; ((u8*)g)[0x16d] = 0; ((u8*)g)[0x175] = 0; ((u8*)g)[0x17d] = 0; ((u8*)g)[0x185] = 0; ((u8*)g)[0x18d] = 0;
*(s16*)((u8*)g + 0x198) = 0; *(s16*)((u8*)g + 0x1a8) = 0; *(s16*)((u8*)g + 0x1b8) = 0; *(s16*)((u8*)g + 0x1c8) = 0; *(s16*)((u8*)g + 0x1d8) = 0; *(s16*)((u8*)g + 0x1e8) = 0; *(s16*)((u8*)g + 0x1f8) = 0; *(s16*)((u8*)g + 0x208) = 0;
    switch (r->map) {
    case GMAP_ZENTAI:
        if (fn_801D09F0() == 0) strcpy(g->tplName, "gmap/tpl/gmap_zentai.cms"); else strcpy(g->tplName, "gmap/tpl/gmap_zentai_w.cms");
        strcpy(b, "EID_GMAP_HAZE");
        break;
    case GMAP_DAYNE:
        if (fn_801D09F0() == 0) strcpy(g->tplName, "gmap/tpl/gmap_dayne.cms"); else strcpy(g->tplName, "gmap/tpl/gmap_dayne_w.cms");
        strcpy(b, "EID_GMAP_HAZE_RU");
        break;
    case GMAP_CRIMEA:
        if (fn_801D09F0() == 0) strcpy(g->tplName, "gmap/tpl/gmap_crimea.cms"); else strcpy(g->tplName, "gmap/tpl/gmap_crimea_w.cms");
        strcpy(b, "EID_GMAP_HAZE_LU");
        break;
    case GMAP_TOKASAKUSEN:
        if (fn_801D09F0() == 0) strcpy(g->tplName, "gmap/tpl/gmap_tokasakusen.cms"); else strcpy(g->tplName, "gmap/tpl/gmap_tokasakusen_w.cms");
        strcpy(b, "EID_GMAP_HAZE");
        break;
    }
    g->proc21C = fn_800E3C04(b, arch);
    fn_800E48AC((GM*)g->proc21C, 304.0f, 224.0f, 0.0f);
    ((GM*)g->proc21C)->node->x8 = (int)(g->z - 8.0f);
    ((GM*)g->proc21C)->node->x18 |= 0x8000004;
    ((GM*)g->proc21C)->node->x18 &= ~0x8000;
    g->fadeDur = 0;
    g->fadeTimer = 0;
    g->fadeOn = 1;
    g->fadeAlpha = 0xff;
}
}
