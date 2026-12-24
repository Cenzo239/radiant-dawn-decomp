#ifndef RG_U_800A64AC_H
#define RG_U_800A64AC_H

#include "game/rG_800A3D88/types.h"

/* The battle data file (one original file, 0x800A64AC-0x800A8B80): its code strings and its variables, defined once so
 * that the generated unit has one copy. */

/* The compiler pools the code strings into one read-only object (lbl_803651B0, 0x191 bytes). The functions write them as
 * literals, so that the pool belongs to the source like in the original. */
#pragma pool_strings on
#pragma readonly_strings on

/* How far the two characters stand from each other (Shift-JIS; fn_800A64AC turns the name into 0..4). */
#define STR_DIST_NEAR "\x8B\xDF\x8B\x97\x97\xA3"        /* "short distance" */
#define STR_DIST_FAR "\x89\x93\x8B\x97\x97\xA3"         /* "long distance" */
#define STR_DIST_AIR_NEAR "\x8F\xE3\x8B\xF3\x8B\xDF"    /* "sky near" */
#define STR_DIST_AIR_FAR "\x8F\xE3\x8B\xF3\x89\x93"     /* "sky far" */
#define STR_DIST_WALL "\x95\xC7"                        /* "wall" */
/* Names of the texture sets that show the army of a unit (fn_800A6F98). */
#define STR_ARMY_PLAYER "\x8E\xA9\x8C\x52"              /* "own army" */
#define STR_ARMY_ENEMY "\x93\x47\x8C\x52"               /* "enemy army" */
#define STR_ARMY_NEUTRAL "\x92\x86\x97\xA7"             /* "neutral" */
#define STR_ARMY_ALLY "\x96\xA1\x95\xFB"                /* "ally" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. Static, so that the generated unit keeps one copy. */
static void BattleDataStrPool(const char** p)
{
    *p++ = STR_DIST_NEAR;       /* 0x00 */
    *p++ = STR_DIST_FAR;        /* 0x07 */
    *p++ = STR_DIST_AIR_NEAR;   /* 0x0E */
    *p++ = STR_DIST_AIR_FAR;    /* 0x15 */
    *p++ = STR_DIST_WALL;       /* 0x1C */
    *p++ = "xcam/%s.ga";        /* 0x1F: file of a camera */
    *p++ = "IID_%s";            /* 0x2A: of a function that the link dropped, before fn_800A6F98 */
    *p++ = STR_ARMY_PLAYER;     /* 0x31 */
    *p++ = STR_ARMY_ENEMY;      /* 0x36 */
    *p++ = STR_ARMY_NEUTRAL;    /* 0x3B */
    *p++ = STR_ARMY_ALLY;       /* 0x40 */
    *p++ = "FE10Battle.cms";    /* 0x45: the file; its sections follow */
    *p++ = "FE10BUnit";         /* 0x54 */
    *p++ = "FE10BAnimData";     /* 0x5E */
    *p++ = "FE10BFootEffect";   /* 0x6C */
    *p++ = "FE10BSFXList";      /* 0x7C */
    *p++ = "FE10BSFXData";      /* 0x89 */
    *p++ = "FE10BMapModel";     /* 0x96 */
    *p++ = "FE10BMapData";      /* 0xA4 */
    *p++ = "FE10BSky";          /* 0xB1 */
    *p++ = "FE10BSkill";        /* 0xBA */
    *p++ = "FE10BWeapon";       /* 0xC5 */
    *p++ = "FE10BWeaponType";   /* 0xD1 */
    *p++ = "FE10BMotion";       /* 0xE1 */
    *p++ = "FE10BCamFile";      /* 0xED */
    *p++ = "FE10BCamGroup";     /* 0xFA */
    *p++ = "FE10BCamEffect";    /* 0x108 */
    *p++ = "FE10BCamList";      /* 0x117 */
    *p++ = "FE10BCamType";      /* 0x124 */
    *p++ = "FE10BFlags";        /* 0x131 */
    *p++ = "FE10BParam";        /* 0x13C */
    *p++ = "FE10BSetup";        /* 0x147 */
    *p++ = "FE10BTex";          /* 0x152 */
    *p++ = "FE10BCamFileIndex"; /* 0x15B */
    *p++ = "FE10BCamFileRate";  /* 0x16D */
    *p++ = "FE10BCamGroupIndex"; /* 0x17E */
}
#endif

/* .sbss 0x804CB650-0x804CB6A0: the tables of the battle data file, set by fn_800A8660. Each one starts with two numbers
 * that fn_80109A2C reads (the first is the number of entries); the entries follow. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8* lbl_804CB650;
extern u8* lbl_804CB654;
extern u8* lbl_804CB658;
extern u8* lbl_804CB65C;
extern u8* lbl_804CB660;
extern u8* lbl_804CB664;
extern u8* lbl_804CB668;
extern u8* lbl_804CB66C;
extern u8* lbl_804CB670;
extern u8* lbl_804CB674;
extern u8* lbl_804CB678;
extern u8* lbl_804CB67C;
extern u8* lbl_804CB680;
extern u8* lbl_804CB684;
extern u8* lbl_804CB688;
extern u8* lbl_804CB68C;
extern u8* lbl_804CB690;
extern u8* lbl_804CB694;
extern u8* lbl_804CB698;
extern u8* lbl_804CB69C;
#else
u8* lbl_804CB650; /* FE10BUnit, 0x154 each: model, values and flags of a unit (fn_800A7528) */
u8* lbl_804CB654; /* FE10BAnimData, 0x14: which entry of FE10BUnit a unit uses (fn_800A7770) */
u8* lbl_804CB658; /* FE10BFootEffect, 0x18: five effects by kind of ground (fn_800A7948) */
u8* lbl_804CB65C; /* FE10BSFXList, 0x14: eight indices into FE10BSFXData (fn_800A85CC) */
u8* lbl_804CB660; /* FE10BSFXData, 0x14 */
u8* lbl_804CB664; /* FE10BMapModel, 0x18: model of a battle map (fn_800A66C4) */
u8* lbl_804CB668; /* FE10BMapData, 0x10: a battle map, one FE10BMapModel per distance (fn_800A7B38) */
u8* lbl_804CB66C; /* FE10BSky, 8: name and file of a sky (fn_800A7CE8) */
u8* lbl_804CB670; /* FE10BSkill, 0x14: effects of a skill (fn_800A7D44) */
u8* lbl_804CB674; /* FE10BWeapon, 0x24 (fn_800A7FAC) */
u8* lbl_804CB678; /* FE10BWeaponType, 8 (fn_800A81AC) */
u8* lbl_804CB67C; /* FE10BMotion, 0xC: the motions by name (fn_800A8208) */
u8* lbl_804CB680; /* FE10BCamFile, 0xC: name, file and flags of a camera (fn_800A8324) */
u8* lbl_804CB684; /* FE10BCamGroup, 0x14: cameras to choose from, with their rates (fn_800A6C38) */
u8* lbl_804CB688; /* FE10BCamEffect, 0x10: a camera effect, one FE10BCamGroup per distance (fn_800A83E4) */
u8* lbl_804CB68C; /* FE10BCamList, 0x48: sixteen rows with one FE10BCamGroup per motion (fn_800A6F34) */
u8* lbl_804CB690; /* FE10BCamType: nothing reads it */
u8* lbl_804CB694; /* FE10BFlags: names of the flags of a unit, in bit order (fn_800A7460) */
u8* lbl_804CB698; /* FE10BParam: names of the values of a unit (fn_800A7370) */
u8* lbl_804CB69C; /* FE10BSetup, 8: name and value of a setting for all units (fn_800A84A4) */
#endif

#endif
