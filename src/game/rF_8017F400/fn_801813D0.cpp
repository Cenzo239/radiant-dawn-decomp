/* fn_801813D0: world map x to widescreen x.
 * It is the first function of the original file 0x801813D0..0x801846D0, whose table of maps and variables are defined
 * here once, before it; the other functions of the file see them through u_801813D0.h. */
#include "game/rF_8017F400/u_801813D0.h"

extern "C" {

extern int fn_801D09F0(void); /* widescreen? */

#if !TARGET_PC /* the port takes the data objects from the dtk split */

GMap* lbl_804CB908[2];        /* .sbss: made by fn_8018454C, freed by fn_80184324 */
GMapLineDef* lbl_8041C9D8[8]; /* .bss: loaded by fn_80181470, freed by fn_80181788 */

#pragma push
#pragma pool_strings off /* each string of the table is an object of its own, not part of the functions' pool */
#pragma readonly_strings on
/* fn_8018454C opens the map with the id that it gets from the event script. An id with _2 is the second map of a
 * chapter. */
GMapInfo lbl_80387D10[] = {
    { "GID_0000", GMAP_ZENTAI, "c0000", NULL },
    { "GID_0000_2", GMAP_DAYNE, NULL, NULL },
    { "GID_0102", GMAP_ZENTAI, "gmap_1", "RectGmap0105" },
    { "GID_0102_2", GMAP_DAYNE, "gmap_1", NULL },
    { "GID_0105", GMAP_ZENTAI, "gmap_1", "RectGmap0105" },
    { "GID_0105_2", GMAP_DAYNE, "gmap_1", NULL },
    { "GID_0106", GMAP_DAYNE, "gmap_1", "RectGmap0106" },
    { "GID_0107", GMAP_DAYNE, "gmap_1", "RectGmap0107" },
    { "GID_0107_2", GMAP_DAYNE, NULL, NULL },
    { "GID_0108", GMAP_DAYNE, "gmap_1", NULL },
    { "GID_0108_2", GMAP_DAYNE, NULL, NULL },
    { "GID_0109", GMAP_DAYNE, "gmap_1", NULL },
    { "GID_0110", GMAP_DAYNE, "gmap_1", NULL },
    { "GID_0111", GMAP_DAYNE, "gmap_1", NULL },
    { "GID_0201", GMAP_ZENTAI, "gmap_2", NULL },
    { "GID_0201_2", GMAP_CRIMEA, "gmap_2", NULL },
    { "GID_0202", GMAP_CRIMEA, "gmap_2", NULL },
    { "GID_0203", GMAP_CRIMEA, "gmap_2", NULL },
    { "GID_0204", GMAP_CRIMEA, "gmap_2", NULL },
    { "GID_0205", GMAP_CRIMEA, "gmap_2", NULL },
    { "GID_0300", GMAP_CRIMEA, "gmap_3", NULL },
    { "GID_0301", GMAP_ZENTAI, "gmap_3", "RectGmap0301" },
    { "GID_0302", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0303", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0304", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0304_2", GMAP_TOKASAKUSEN, NULL, NULL },
    { "GID_0305", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0306", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0307", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0308", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0309", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0310", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0311", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0312", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0313", GMAP_ZENTAI, "gmap_3", NULL },
    { "GID_0314", GMAP_DAYNE, "gmap_3", NULL },
    { "GID_0315", GMAP_DAYNE, "gmap_3", NULL },
    { "GID_0401", GMAP_ZENTAI, "gmap_4", NULL },
    { "GID_0402", GMAP_ZENTAI, "gmap_4", NULL },
    { "GID_0403", GMAP_ZENTAI, "gmap_4", NULL },
    { "GID_0404", GMAP_ZENTAI, "gmap_4", NULL },
    { "GID_0405", GMAP_ZENTAI, "gmap_4", NULL },
    { "GID_0406", GMAP_ZENTAI, "gmap_4", NULL },
    { "GID_0407", GMAP_ZENTAI, "gmap_4", NULL },
    { "GID_EXTRA", GMAP_ZENTAI, "gmap_extra.m", "RectGmapExtra.bin" },
    { NULL, 0, NULL, NULL },
};
#pragma pop

#endif

f32 fn_801813D0(GMap* m, f32 x) {
    f32 w, lo, c, hi, off;
    if (fn_801D09F0() == 0) return x;
    c = (304.0f - m->view[0]) / m->view[2];
    w = 608.0 / m->view[2];
    lo = c - 0.5f * w;
    hi = c + 0.5f * w;
    off = 608.0f * ((0.5f * m->width - lo) / (hi - lo));
    return 0.7638191f * (x - off) + off;
}

}
