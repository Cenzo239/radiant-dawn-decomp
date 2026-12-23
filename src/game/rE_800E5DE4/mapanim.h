#ifndef RE_800E5DE4_MAPANIM_H
#define RE_800E5DE4_MAPANIM_H

#include "game/rE_800E5DE4/mapunit.h"

/* Entry points of the map-unit animation (fn_80102928) and turn (fn_80102E10) processes, defined in
 * fn_80102928.c and fn_801021D8.c. Many files still declare them with other parameter types; the merged
 * source of the link unit states these prototypes first and casts for the others. It can only repeat a
 * prototype made of basic types and struct tags, hence `struct MapUnit* const` instead of `MapUnit*`. */
#ifdef __cplusplus
extern "C" {
#endif
void* fn_80102928(struct MapUnit* const u, int anim, int blend, u16 flags, void* parent);
void* fn_80102E10(struct MapUnit* const u, int frames, void* mode, f32 angle, void* parent);
#ifdef __cplusplus
}
#endif

#endif
