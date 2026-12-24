/* The class change of a unit: the process "E_CCProc" and its scene "E_CCActor" (0x80185C8C..0x80186F8C): the types and
 * the string pool (.rodata 0x8036BCAC) that the per-function files of this original file share. The scripts are defined
 * in fn_801868E8.cpp. Only files whose functions are all in this unit include it. Names are guesses. */
#ifndef RF_8017F400_U_80185C8C_H
#define RF_8017F400_U_80185C8C_H
#include "game/rF_8017F400/types.h"

typedef struct CCJob {
    u8 pad[0x14];
    void* next;   /* 0x14: the class that follows it, or NULL */
    u8 pad18[0x24 - 0x18];
    u8 skills[1]; /* 0x24: list for fn_8011B77C (SID_HIGHER, SID_HIGHEST) */
} CCJob;

typedef struct CCUnit {
    u8 pad[0xF0];
    CCJob* job; /* 0xF0: its class */
} CCUnit;

/* E_CCProc: leaves what is on the screen for the scene and comes back to it */
typedef struct CCProc {
    u8 proc[0x30];
    u8 mode;             /* 0x30: started 0 on the map, 1 and 2 in the base ("BaseProc"), 3 and 4 in the preparations of
                            a battle ("BMapSallyProc"), 5 by an event */
    u8 pad31[3];
    CCUnit* unit;        /* 0x34 */
    u32 savedFlag;       /* 0x38: bit 4 of lbl_804CB700 before it */
    u8 unk3C;            /* 0x3C */
    u8 inMenu;           /* 0x3D: mode is 1..4 */
    u8 hasMap;           /* 0x3E: there is a map: it is freed for the scene and loaded again */
    u8 pad3F;
    s16 unk40;           /* 0x40: what fn_80068CF8 gave, for fn_80068D34 */
} CCProc;

/* The parts of the scene are those of a battle scene (rG_800A3D88/battle.h): the ground, two figures and a camera. */
typedef struct CCMapModel {
    u8 pad[8];
    u8 flags; /* 0x8: 2 = without weather and sky */
} CCMapModel;

typedef struct CCStage {
    u8 proc[0x30];
    u8 pad30[0x24];
    CCMapModel* model; /* 0x54: its record in the battle data */
} CCStage;

typedef struct CCWords3 { u32 a, b, c; } CCWords3; /* a Vec that is copied word by word */

typedef struct CCActor {
    u8 proc[0x30];
    u8 pad30[0x14];
    CCWords3 pos;      /* 0x44 */
    int flags;         /* 0x50 */
    s8 unk54;          /* 0x54 */
    u8 pad55[2];
    u8 unk57;          /* 0x57 */
    s16 angle;         /* 0x58 */
    u8 pad5A[0x78 - 0x5A];
    void* data;        /* 0x78: the unit's record in the battle data (fn_800A75E8) */
    u8 pad7C[4];
    int unk80;         /* 0x80 */
} CCActor;

typedef struct CCCamera {
    u8 proc[0x30];
    u8 pad30[0x18];
    Vec rot;           /* 0x48 */
    u8 pad54[0x75 - 0x54];
    u8 unk75;          /* 0x75 */
    u8 unk76;          /* 0x76 */
} CCCamera;

/* E_CCActor: the scene */
typedef struct CCScene {
    u8 proc[0x30];
    CCStage* stage;      /* 0x30 */
    void* sky;           /* 0x34 */
    u8 pad38[4];
    CCActor* actor[2];   /* 0x3C: the unit before and after */
    CCCamera* camera;    /* 0x44 */
    u8 pad48[4];
    u8 unk4C;            /* 0x4C */
    u8 pad4D[7];
    CCUnit* unit;        /* 0x54 */
    void* saved;         /* 0x58: the battle as it was (lbl_803C8E80); fn_8006CE30 makes one for the scene */
} CCScene;

/* scripts of the processes, defined in fn_801868E8.cpp */
extern "C" {
extern void* lbl_803880A0[]; /* E_CCActor */
extern void* lbl_80388140[]; /* E_CCProc */
}

#if !TARGET_PC
/* The strings of the functions, in the order in which the functions of the original file first use them. This is
 * scaffolding, not game code: it gives each per-function file the original offsets into the pool. Nothing calls it, so
 * the linker drops it. */
extern "C" {
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void ClassChangeStrings(const char** p) {
    p[0] = "BGM_EVT_CLASS_CHANGE1";                    /* 0x00 */
    p[1] = "\x8D\x5C\x82\xA6";                         /* 0x16: kamae, "stance", an animation */
    p[2] = "\x83\x4E\x83\x89\x83\x58\x8F\xE3\x8B\x89"; /* 0x1B: kurasu joukyuu, "class, advanced", a camera */
    p[3] = "EID_CLASSCHANGE1";                         /* 0x26 */
    p[4] = "EID_CLASSCHANGE1_ROOT";                    /* 0x37 */
    p[5] = "SFX_FF_LEVEL_UP1";                         /* 0x4D */
    p[6] = "EID_CLASSCHANGE1_F";                       /* 0x5E */
}
#pragma pop
}
#endif

#endif
