#ifndef RE_800E5DE4_MAPRO_H
#define RE_800E5DE4_MAPRO_H

#include "game/rE_800E5DE4/types.h"

/*
 * Constants of the map unit file (0x800F201C..) in .rodata that its functions read through their labels.
 * The file's section, in order:
 *
 *   80367A58  "etc/dummy.tpl"                     lbl_804CA4A8; start of the section for fn_800F98E4, fn_800FA590
 *   80367A68  14 colours                          fn_800F201C, fn_800F3B90, fn_800F93E4
 *   80367AA0  {0, 0, -1}  eye direction           fn_800F33A4, fn_800F98E4, fn_800FA590, fn_800FB398
 *   80367AB0  {0, 1, 1, 0}, {0, 0, 1, 1}          fn_800F2B04
 *   80367AD0  {0, 1, 0}  up                       fn_800F33A4
 *   80367AE0  {"s1", "s2", "s3", "s4"}            fn_800F6AEC
 *   80367AF0  4 x 4 colours                       fn_800F8C2C
 *   80367B30  {1, 0, 0}, 4 x {0, 1, 0}  up        fn_800F98E4
 *   80367B70  4 colours, {0, 1, 0}  up            fn_800FA590
 *   80367B8C  {0, 1, 0}  up                       fn_800FB398
 *   80367B98  {0, 1, 0}                           no function of the DOL (see fn_800FB824)
 *   80367BA4  the strings                         u_800F201C.h
 *
 * In the original they are initialisers of locals and a few constants at the head of the file. Those, which several
 * of the per-function files share, are objects defined in mapro_def.h (an initialiser would make a second copy).
 *
 * Declared without const on purpose: MWCC moves loads of const objects out of loops (fn_800FB398) and keeps their
 * values across calls, which it does not do with the initialisers of the original.
 */
typedef struct ColorTable {
    GXColor c[14];
} ColorTable;

#ifdef __cplusplus
extern "C" {
#endif
extern ColorTable lbl_80367A68;
extern Vec lbl_80367AA0;
#ifdef __cplusplus
}
#endif

#endif
