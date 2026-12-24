/* The face resource cache at lbl_803E7200: up to 8 loaded faces, used by fn_800C7850, fn_800C78FC, fn_800C79A0 and
   fn_800C7A98 (one translation unit in the original). It is four file statics (one pooled .bss base, per-array addi):
   res +0x00, key +0x20, del +0x40, ref +0x50. Include it only from the files that hold those functions. */
#ifndef RG_FACECACHE_H
#define RG_FACECACHE_H

#include "game/rG_800A3D88/types.h"

static void* sRes[8]; // loaded resource
static void* sKey[8]; // record of the face (what fn_800C3FD0 finds for its name)
static s16 sDel[8];   // calls of fn_800C78FC left before a face without users is freed
static s16 sRef[8];   // users

#endif
