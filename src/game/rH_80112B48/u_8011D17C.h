/* Terrains: the variable of the original file 8011D17C..8011D580, .bss 0x80413098-0x804133B8, defined once for its
 * per-function files (fn_8011D17C.cpp, fn_8011D1E4.cpp, fn_8011D3A4.cpp). */
#ifndef RH_80112B48_U_8011D17C_H
#define RH_80112B48_U_8011D17C_H
#include "game/rH_80112B48/types.h"

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u32 lbl_80413098[0xc7];
#else
u32 lbl_80413098[0xc7]; /* hash of each terrain's name, by terrain id (filled by fn_8011D17C) */
#endif
}

#endif
