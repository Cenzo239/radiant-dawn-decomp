#ifndef RE_800E5DE4_MAPRO_DEF_H
#define RE_800E5DE4_MAPRO_DEF_H

#include "game/rE_800E5DE4/types.h"

/*
 * The first constants of the map unit file's .rodata (0x80367A58..0x80367AB0, see mapro.h), defined: for the
 * functions that address their constants as start of the section + offset (fn_800F98E4, fn_800FA590).
 *
 * Only they include this header, and they match in the link only when their object owns the section from
 * 0x80367A58 on, so the colour table fn_800F201C.c (another link unit) reads is defined here too.
 *
 * In a namespace: the other files of the unit declare the same labels in mapro.h, without const.
 */
namespace mapro {

typedef struct Colors {
    GXColor c[14];
} Colors;

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" const char lbl_80367A58[] = "etc/dummy.tpl";
#else
extern "C" const char lbl_80367A58[];
#endif
#if !TARGET_PC
extern "C" const Colors lbl_80367A68 = {{
    {0x80, 0x80, 0x80, 0xFF}, {0xFF, 0xFF, 0xE0, 0xFF}, {0x40, 0x40, 0x40, 0xFF}, {0xFF, 0xFF, 0xFF, 0x00},
    {0xFF, 0xFF, 0xFF, 0xFF}, {0x00, 0x00, 0x00, 0xFF}, {0x80, 0x00, 0x00, 0xFF}, {0x00, 0x80, 0x00, 0xFF},
    {0x00, 0x00, 0x80, 0xFF}, {0x80, 0x80, 0x00, 0xFF}, {0x80, 0x00, 0x80, 0xFF}, {0x40, 0x40, 0x40, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF, 0x00},
}};
extern "C" const Vec lbl_80367AA0 = {0.0f, 0.0f, -1.0f};
#else
extern "C" const Colors lbl_80367A68;
extern "C" const Vec lbl_80367AA0;
#endif

} /* namespace mapro */

/* the eye direction, as the camera inline (mapcam.h) takes it */
#define MAPRO_EYE_DIR (*(Vec*)&mapro::lbl_80367AA0)
/* the colour table, for the scaffolding of the two files */
#define MAPRO_COLORS (&mapro::lbl_80367A68)

#endif
