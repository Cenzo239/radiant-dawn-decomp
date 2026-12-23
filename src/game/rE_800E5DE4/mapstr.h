#ifndef RE_800E5DE4_MAPSTR_H
#define RE_800E5DE4_MAPSTR_H

/* The code strings of 800FC270-801059EC, which the compiler pools into one object (lbl_80367D50, 0x140 bytes; Shift-JIS
 * names of map-unit animations and effect ids). Use the macros instead of the label, so that the pool belongs to
 * the source like in the original. */
#pragma pool_strings on
#pragma readonly_strings on

#define STR_WALK "\x95\xe0\x82\xab"                          /* 0x00 "walk" */
#define STR_MOVE "\x88\xda\x93\xae"                          /* 0x05 "move" */
#define STR_CLIMB_UP "\x93o\x82\xe8"                         /* 0x0B "climb up" */
#define STR_CLIMB_DOWN "\x8d~\x82\xe8"                       /* 0x10 "climb down" */
#define STR_DAMAGE "\x83_\x83\x81\x81[\x83W"                 /* 0x15 "damage" */
#define STR_SMITE "EID_SMITE"                                /* 0x1E */
#define STR_TACKLE "EID_TACKLE"                              /* 0x28 */
#define STR_BUMP "\x91\xcc\x93\x96\x82\xbd\x82\xe8"          /* 0x33 "body blow" */
#define STR_SFX_TACKLE "SFX_BMP_DAMAGE_TACKLE1"              /* 0x3C */
#define STR_WARP_F1 "EID_QUICK_REWARP_F1"                    /* 0x53 */
#define STR_WARP_T1 "EID_QUICK_REWARP_T1"                    /* 0x67 */
#define STR_WARP_W1 "EID_QUICK_REWARP_W1"                    /* 0x7B */
#define STR_WARP1 "EID_QUICK_REWARP1"                        /* 0x8F */
#define STR_RESCUE1 "EID_RESCUE1"                            /* 0xA1 */
#define STR_WARP_F2 "EID_QUICK_REWARP_F2"                    /* 0xAD */
#define STR_WARP_T2 "EID_QUICK_REWARP_T2"                    /* 0xC1 */
#define STR_WARP_W2 "EID_QUICK_REWARP_W2"                    /* 0xD5 */
#define STR_WARP2 "EID_QUICK_REWARP2"                        /* 0xE9 */
#define STR_RESCUE2 "EID_RESCUE2"                            /* 0xFB */
#define STR_TRANSFORM "\x95\xcf\x90g"                        /* 0x107 "transform" */
#define STR_INCARNATION "EID_INCARNATION"                    /* 0x10C */
#define STR_DEATH "\x8e\x80\x96S"                            /* 0x11C "death" */
#define STR_SFX_DIE "SFX_BMP_FADE_DIE_AWAY1"                 /* 0x121 */
#define STR_WAIT "\x91\xd2\x8b@"                             /* 0x138 "wait" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void MapStrPool(const char** p) {
    p[0] = STR_WALK;
    p[1] = STR_MOVE;
    p[2] = "";
    p[3] = STR_CLIMB_UP;
    p[4] = STR_CLIMB_DOWN;
    p[5] = STR_DAMAGE;
    p[6] = STR_SMITE;
    p[7] = STR_TACKLE;
    p[8] = STR_BUMP;
    p[9] = STR_SFX_TACKLE;
    p[10] = STR_WARP_F1;
    p[11] = STR_WARP_T1;
    p[12] = STR_WARP_W1;
    p[13] = STR_WARP1;
    p[14] = STR_RESCUE1;
    p[15] = STR_WARP_F2;
    p[16] = STR_WARP_T2;
    p[17] = STR_WARP_W2;
    p[18] = STR_WARP2;
    p[19] = STR_RESCUE2;
    p[20] = STR_TRANSFORM;
    p[21] = STR_INCARNATION;
    p[22] = STR_DEATH;
    p[23] = STR_SFX_DIE;
    p[24] = STR_WAIT;
}
#endif

#endif
