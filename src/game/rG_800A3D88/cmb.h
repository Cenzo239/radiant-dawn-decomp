/* Event script containers (.cmb files): their layout and the variables of the original translation unit
   0x800C3558-0x800C3CF0, which are its whole .sbss (0x804CB6A0-0x804CB6C0), in address order.
   Include it only from the files that hold those functions. */
#ifndef RG_CMB_H
#define RG_CMB_H

#include "game/rG_800A3D88/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One command (script function) of a file; also an entry of the native command table, 16 bytes there. */
typedef struct CmbCmd {
    const char* name;
    const char* name2;
    struct CmbFile* file;
    s8 mc;
    u8 md;
    s8 me;
    u8 pad_f;
    s16 m10;
    u16 m12;
    u16 args[1];
} CmbCmd;

/* A loaded file. Numbers are big-endian on disk except for files with the byte-swapped flag. */
typedef struct CmbFile {
    char magic[4];
    char title[0x18];
    struct CmbFile* next;
    u16 m20;
    u16 m22;
    u32 m24;
    CmbCmd** cmds;
} CmbFile;

/* The script VM (rR_80175E5C/fn_801D0EC0.cpp runs it), only what this file needs. */
typedef struct ScriptVm {
    u8 pad[0x1F];
    u8 replaced; /* another VM took its place as the running one (fn_800C3568) */
} ScriptVm;

#if TARGET_PC /* the port takes the data objects from the dtk split */
#define CMB_VAR extern
#else
#define CMB_VAR
#endif

CMB_VAR CmbFile* lbl_804CB6A0;  /* list of the loaded files */
CMB_VAR u16 lbl_804CB6A4;       /* size of the array of global script variables */
CMB_VAR u16 lbl_804CB6A6;       /* global script variables in use */
CMB_VAR int* lbl_804CB6A8;      /* the global script variables */
CMB_VAR s16 lbl_804CB6AC;       /* size of the native command table */
CMB_VAR s16 lbl_804CB6AE;       /* native commands registered */
CMB_VAR CmbCmd* lbl_804CB6B0;   /* the native command table */
CMB_VAR ScriptVm* lbl_804CB6B4; /* the running VM */
CMB_VAR u32 lbl_804CB6B8;       /* error of the last script operation (0 none, 4 no memory, 5 no such command, ...) */

#ifdef __cplusplus
}
#endif

#endif
