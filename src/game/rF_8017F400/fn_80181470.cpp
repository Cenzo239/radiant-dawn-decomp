/* gmap: load resources; curve definitions are byte-swapped once on first load. */
#include "game/rF_8017F400/u_801813D0.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036BA4C) */
extern "C" {
extern void* memcpy(void*, const void*, u32);
extern void fn_800068A0(void* out, const char* path);
extern void** fn_80006A0C(void* res, int i);
extern void fn_80075D78(const char* path);
extern int fn_801D09F0(void);
/* All eight terms keep their mask: with a bare v << 56 the second swap gets other registers. */
static inline u64 Sw(u64 v) {
    return ((v & 0xFF00000000000000ULL) >> 56) | ((v & 0xFF000000000000ULL) >> 40) | ((v & 0xFF0000000000ULL) >> 24) | ((v & 0xFF00000000ULL) >> 8) | ((v & 0xFF000000ULL) << 8) | ((v & 0xFF0000ULL) << 24) | ((v & 0xFF00ULL) << 40) | ((v & 0xFFULL) << 56);
}
static inline void SwapIn(u64* p) { u64 v = Sw(*p); memcpy(p, &v, 8); }
void fn_80181470(GMap* g) {
    int i;
    char path[0x80];
    char name[0x80];
    if (fn_801D09F0() == 0) {
        fn_800068A0(g, "gmap/tpl/gmap.tpl");
    } else {
        fn_800068A0(g, "gmap/tpl/gmap_w.tpl");
    }
    fn_800068A0(&g->tpl2, g->tplName);
    {
        u16** d = (u16**)fn_80006A0C(g->tpl2, 0);
        g->width = (*d)[1];
        g->height = (*d)[0];
    }
    if (g->info->mess != NULL) {
        fn_80290DDC(path, "mess/e_%s.m", g->info->mess);
        fn_80075D78(path);
    }
    if (g->info->rect != NULL) {
        if (fn_80291188(lbl_80387D10[0].id, "GID_0105") == 0 && fn_801D09F0()) {
            fn_80290DDC(path, "gmap/rect/%s_w.bin", g->info->rect);
        } else {
            fn_80290DDC(path, "gmap/rect/%s.bin", g->info->rect);
        }
        fn_80075D78(path);
    }
    for (i = 1; i <= 8; i++) {
        GMapLineDef* f;
        fn_80290DDC(name, "gmap/curve/linedefine%d.bin", i);
        f = (GMapLineDef*)fn_8023F1A4(name, 0);
        lbl_8041C9D8[i - 1] = f;
        if (f->swapped == 0) {
            f->swapped = 1;
            SwapIn((u64*)&lbl_8041C9D8[i - 1]->width);
            SwapIn((u64*)&lbl_8041C9D8[i - 1]->length);
        }
    }
}
}
