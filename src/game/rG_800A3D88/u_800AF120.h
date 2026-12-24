#ifndef RG_U_800AF120_H
#define RG_U_800AF120_H

/* The code strings of the battle characters (one original file, 0x800AF120-0x800BEEF4), which the compiler pools into
 * one read-only object (lbl_803657E8, 0x35E bytes). The functions write them as literals, so that the pool belongs to
 * the source like in the original. The Shift-JIS ones are names that the battle data file is searched for: settings
 * that hold for all units (fn_800A84A4), values and flags of one unit (fn_800A7370, fn_800A7460), motions
 * (fn_800A8208, fn_800B727C) and weapons (fn_800A7EEC). */
#pragma pool_strings on
#pragma readonly_strings on

/* Settings of the marks that feet leave (fn_800B1120). */
#define STR_FOOT_LOW "\x91\xAB\x8C\xB3\x8B\xAB\x8A\x45\x89\xBA"                       /* "foot limit, lower" */
#define STR_FOOT_HIGH "\x91\xAB\x8C\xB3\x8B\xAB\x8A\x45\x8F\xE3"                      /* "foot limit, upper" */
#define STR_RIPPLE_COUNT "\x94\x67\x96\xE4\x90\x94"                                   /* "number of ripples" */
#define STR_RIPPLE_INTERVAL "\x94\x67\x96\xE4\x8A\xD4\x8A\x75"                        /* "ripple interval" */

/* Head that follows the opponent (fn_800B0CD4). */
#define STR_GAZE_LIMIT "\x92\x8D\x96\xDA\x8C\xC0\x8A\x45"                             /* "gaze limit" */
#define STR_GAZE_SPEED "\x92\x8D\x96\xDA\x91\xAC\x93\x78"                             /* "gaze speed" */
#define STR_NECK_LINKED "\x8E\xF1\x89\xF1\x93\x5D\x82\xCC\x98\x41\x93\xAE"            /* "neck rotation linked" */

#define STR_LEFT_HANDED "\x8D\xB6\x97\x98\x82\xAB"                                    /* "left-handed" */
#define STR_BLINK_RATE "\x96\xDA\x83\x70\x83\x60\x94\xE4\x97\xA6"                     /* "blink ratio" */

/* Length of the blend into a new motion (fn_800B1B48). */
#define STR_BLEND_TIME "\x83\x75\x83\x8C\x83\x93\x83\x68\x8E\x9E\x8A\xD4"             /* "blend time" */
#define STR_MOVE_RATE "\x88\xDA\x93\xAE\x94\xE4\x97\xA6"                              /* "movement ratio" */
#define STR_BLEND_RATE "\x95\xE2\x8A\xD4\x94\xE4\x97\xA6"                             /* "interpolation ratio" */

/* Motions and flags; the functions that used most of these are not in the DOL. */
#define STR_REPELLED "\x92\x65\x82\xA9\x82\xEA"                                       /* "repelled" */
#define STR_CRITICAL "\x95\x4B\x8E\x45"                                               /* "critical" */
#define STR_MASTERY "\x89\x9C\x8B\x60"                                                /* "mastery skill" */
#define STR_FLYING "\x94\xF2\x8D\x73\x8C\x6E"                                         /* "flying type" */
#define STR_HEAVY "\x8F\x64\x97\xCA\x8B\x89"                                          /* "heavyweight" */
#define STR_FALL "\x93\x7C\x82\xEA"                                                   /* "fall" */
#define STR_BLOWN_AWAY "\x90\x81\x82\xC1\x94\xF2\x82\xD1"                             /* "blown away" */

/* Where a character stands, by distance (fn_800B2810). */
#define STR_PLACE_NEAR "\x8B\xDF\x8B\x97\x97\xA3\x94\x7A\x92\x75"                     /* "short distance placement" */
#define STR_PLACE_FAR "\x89\x93\x8B\x97\x97\xA3\x94\x7A\x92\x75"                      /* "long distance placement" */
#define STR_PLACE_AIR_NEAR "\x8F\xE3\x8B\xF3\x8B\xDF\x94\x7A\x92\x75"                 /* "sky near placement" */
#define STR_PLACE_AIR_FAR "\x8F\xE3\x8B\xF3\x89\x93\x94\x7A\x92\x75"                  /* "sky far placement" */
#define STR_PLACE_WALL "\x95\xC7\x94\x7A\x92\x75"                                     /* "wall placement" */

/* Values of a unit's model. */
#define STR_SCALE_X "\x83\x58\x83\x50\x81\x5B\x83\x8B\x82\x77"                        /* "scale X" */
#define STR_SCALE_Y "\x83\x58\x83\x50\x81\x5B\x83\x8B\x82\x78"                        /* "scale Y" */
#define STR_SCALE_Z "\x83\x58\x83\x50\x81\x5B\x83\x8B\x82\x79"                        /* "scale Z" */
#define STR_ROTATION "\x89\xF1\x93\x5D"                                               /* "rotation" */
#define STR_HIT_HEIGHT "\x96\xBD\x92\x86\x8D\x82\x93\x78"                             /* "hit height" */
#define STR_HIT_POSITION "\x96\xBD\x92\x86\x88\xCA\x92\x75"                           /* "hit position" */
#define STR_CAM_HEIGHT "\x83\x4A\x83\x81\x83\x89\x8D\x82\x93\x78"                     /* "camera height" */
#define STR_REACH "\x8A\xD4\x8D\x87\x82\xA2"                                          /* "distance to the opponent" */

/* What the hands hold (fn_800B4744). */
#define STR_ARROW "\x96\xEE"                                                          /* "arrow" */
#define STR_BARE_HANDS "\x8B\xAD\x90\xA7\x91\x66\x8E\xE8"                             /* "forced bare hands" */
#define STR_REVERSE_GRIP "\x8B\x74\x8E\xE8\x8E\x9D\x82\xBF"                           /* "reverse grip" */
#define STR_BOLT "\x83\x7B\x83\x45\x83\x4B\x83\x93\x96\xEE"                           /* "crossbow arrow" */
#define STR_TWO_SWORDS "\x93\xF1\x93\x81\x97\xAC"                                     /* "two swords" */

#define STR_STANCE "\x8D\x5C\x82\xA6"                                                 /* "stance" */
#define STR_SKIP_TIME "\x83\x58\x83\x4C\x83\x62\x83\x76\x8E\x9E\x8A\xD4"              /* "skip time" */
#define STR_MOVE_SPEED "\x88\xDA\x93\xAE\x91\xAC\x93\x78"                             /* "movement speed" */
#define STR_CHARGE_DISTANCE "\x93\xCB\x8C\x82\x8B\x97\x97\xA3"                        /* "charge distance" */
#define STR_RUN_STOP_DISTANCE "\x91\x96\x82\xE8\x92\xE2\x8E\x7E\x8B\x97\x97\xA3"      /* "run stop distance" */

/* Attack motions (fn_800B75FC) and what the attacker does if they are repelled (fn_800B79AC). */
#define STR_BEAST "\x8F\x62\x8C\x6E"                                                  /* "beast type" */
#define STR_CRITICAL_KILL_UPPER "\x95\x4B\x8E\x45\x8E\x7E\x82\xDF\x8F\xE3\x8B\x89"    /* "critical, last blow, upper class" */
#define STR_CRITICAL_UPPER "\x95\x4B\x8E\x45\x8F\xE3\x8B\x89"                         /* "critical, upper class" */
#define STR_CRITICAL_KILL "\x95\x4B\x8E\x45\x8E\x7E\x82\xDF"                          /* "critical, last blow" */
#define STR_ATTACK1 "\x8D\x55\x8C\x82\x82\x50"                                        /* "attack 1" */
#define STR_DODGE_ATTACK "\x89\xF1\x94\xF0\x8D\x55\x8C\x82"                           /* "dodge attack" */
#define STR_ATTACK3 "\x8D\x55\x8C\x82\x82\x52"                                        /* "attack 3" */
#define STR_ATTACK4 "\x8D\x55\x8C\x82\x82\x53"                                        /* "attack 4" */
#define STR_ATTACK2 "\x8D\x55\x8C\x82\x82\x51"                                        /* "attack 2" */
#define STR_REPELLED1 "\x92\x65\x82\xA9\x82\xEA\x82\x50"                              /* "repelled 1" */
#define STR_REPELLED2 "\x92\x65\x82\xA9\x82\xEA\x82\x51"                              /* "repelled 2" */
#define STR_REPELLED3 "\x92\x65\x82\xA9\x82\xEA\x82\x52"                              /* "repelled 3" */

/* Throwing the opponent up and back (fn_800B7F98, fn_800B99DC). */
#define STR_LAUNCH_RATE "\x91\xC5\x82\xBF\x8F\xE3\x82\xB0\x94\xE4\x97\xA6"            /* "launch ratio" */
#define STR_FIXED "\x88\xCA\x92\x75\x8C\xC5\x92\xE8"                                  /* "position fixed" */
#define STR_PUSH_RATE "\x89\x9F\x82\xB5\x8F\x6F\x82\xB5\x94\xE4\x97\xA6"              /* "push ratio" */
#define STR_GRAVITY "\x8F\x64\x97\xCD\x89\xC1\x91\xAC\x93\x78"                        /* "gravity" */
#define STR_FRICTION "\x96\x80\x8E\x43\x8C\x57\x90\x94"                               /* "coefficient of friction" */

/* Camera shake that a mark of a motion starts (fn_800B9D18). */
#define STR_MARK_SHAKE_TIME "\x83\x74\x83\x89\x83\x4F\x97\x68\x82\xEA\x8E\x9E\x8A\xD4"     /* "flag shake time" */
#define STR_MARK_SHAKE_SIZE "\x83\x74\x83\x89\x83\x4F\x97\x68\x82\xEA\x83\x54\x83\x43\x83\x59" /* "flag shake size" */

#define STR_WATER_AHEAD "\x90\x85\x96\xCA\x90\xE6\x93\xC7\x82\xDD"                    /* "water surface, read ahead" */
#define STR_DODGE_REPEL "\x89\xF1\x94\xF0\x92\x65\x82\xAB"                            /* "dodge by repelling" */
#define STR_FLASH_TIME "\x8D\x55\x8C\x82\x93\x5F\x96\xC5\x8E\x9E\x8A\xD4"             /* "attack flash time" */
#define STR_KILL_STOP "\x8E\x7E\x82\xDF\x92\xE2\x8E\x7E"                              /* "stop at the last blow" */

/* How far apart the two stand after a jump (fn_800BD294, fn_800BD86C, fn_800BDD94). */
#define STR_JUMP_DISTANCE "\x83\x57\x83\x83\x83\x93\x83\x76\x8B\x97\x97\xA3"          /* "jump distance" */
#define STR_OVER_DISTANCE "\x94\xF2\x82\xD1\x89\x7A\x82\xA6\x8B\x97\x97\xA3"          /* "jump over distance" */
#define STR_BACK_DISTANCE "\x96\xDF\x82\xE8\x8B\x97\x97\xA3"                          /* "return distance" */

#define STR_SOUND_CHECK "\x83\x54\x83\x45\x83\x93\x83\x68\x94\xBB\x92\xE8"            /* "sound check" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. Static, so that the generated unit keeps one copy. */
static void BattleCharStrPool(const char** p)
{
    *p++ = STR_FOOT_LOW;            /* 0x00 */
    *p++ = STR_FOOT_HIGH;           /* 0x0B */
    *p++ = STR_RIPPLE_COUNT;        /* 0x16 */
    *p++ = STR_RIPPLE_INTERVAL;     /* 0x1D */
    *p++ = "root";                  /* 0x26: bones; the position of this one is the character's */
    *p++ = "head";                  /* 0x2B */
    *p++ = "top";                   /* 0x30 */
    *p++ = STR_GAZE_LIMIT;          /* 0x34 */
    *p++ = STR_GAZE_SPEED;          /* 0x3D */
    *p++ = STR_NECK_LINKED;         /* 0x46 */
    *p++ = "zu/%s/pack.cmp";        /* 0x53: archive of a unit; the files in it follow */
    *p++ = "zu/%s/%s.tpl";          /* 0x62: textures for an army */
    *p++ = "zu/%s/%s.pak";          /* 0x6F: motions for a weapon type */
    *p++ = "zu/%s/%s_%s.ga";        /* 0x7C: one motion */
    *p++ = "zu/%s/body.gs";         /* 0x8B */
    *p++ = "zu/%s/skeleton.g";      /* 0x99 */
    *p++ = "eyema";                 /* 0xAA: material of the eyes */
    *p++ = STR_LEFT_HANDED;         /* 0xB0 */
    *p++ = STR_BLINK_RATE;          /* 0xB7 */
    *p++ = "range";                 /* 0xC2: bone, its distance to the root is the reach */
    *p++ = STR_BLEND_TIME;          /* 0xC8 */
    *p++ = STR_MOVE_RATE;           /* 0xD5 */
    *p++ = STR_BLEND_RATE;          /* 0xDE */
    *p++ = STR_REPELLED;            /* 0xE7 */
    *p++ = STR_CRITICAL;            /* 0xEE */
    *p++ = STR_MASTERY;             /* 0xF3 */
    *p++ = STR_FLYING;              /* 0xF8 */
    *p++ = STR_HEAVY;               /* 0xFF */
    *p++ = STR_FALL;                /* 0x106 */
    *p++ = STR_BLOWN_AWAY;          /* 0x10B */
    *p++ = STR_PLACE_NEAR;          /* 0x114 */
    *p++ = STR_PLACE_FAR;           /* 0x11F */
    *p++ = STR_PLACE_AIR_NEAR;      /* 0x12A */
    *p++ = STR_PLACE_AIR_FAR;       /* 0x135 */
    *p++ = STR_PLACE_WALL;          /* 0x140 */
    *p++ = STR_SCALE_X;             /* 0x147 */
    *p++ = STR_SCALE_Y;             /* 0x152 */
    *p++ = STR_SCALE_Z;             /* 0x15D */
    *p++ = STR_ROTATION;            /* 0x168 */
    *p++ = STR_HIT_HEIGHT;          /* 0x16D */
    *p++ = STR_HIT_POSITION;        /* 0x176 */
    *p++ = "cam";                   /* 0x17F: bone that the camera looks at */
    *p++ = STR_CAM_HEIGHT;          /* 0x183 */
    *p++ = STR_REACH;               /* 0x18E */
    *p++ = STR_ARROW;               /* 0x195 */
    *p++ = STR_BARE_HANDS;          /* 0x198 */
    *p++ = STR_REVERSE_GRIP;        /* 0x1A1 */
    *p++ = STR_BOLT;                /* 0x1AA */
    *p++ = STR_TWO_SWORDS;          /* 0x1B5 */
    *p++ = STR_STANCE;              /* 0x1BC */
    *p++ = STR_SKIP_TIME;           /* 0x1C1 */
    *p++ = STR_MOVE_SPEED;          /* 0x1CE */
    *p++ = STR_CHARGE_DISTANCE;     /* 0x1D7 */
    *p++ = STR_RUN_STOP_DISTANCE;   /* 0x1E0 */
    *p++ = STR_BEAST;               /* 0x1ED */
    *p++ = STR_CRITICAL_KILL_UPPER; /* 0x1F2 */
    *p++ = STR_CRITICAL_UPPER;      /* 0x1FF */
    *p++ = STR_CRITICAL_KILL;       /* 0x208 */
    *p++ = STR_ATTACK1;             /* 0x211 */
    *p++ = STR_DODGE_ATTACK;        /* 0x218 */
    *p++ = STR_ATTACK3;             /* 0x221 */
    *p++ = STR_ATTACK4;             /* 0x228 */
    *p++ = STR_ATTACK2;             /* 0x22F */
    *p++ = STR_REPELLED1;           /* 0x236 */
    *p++ = STR_REPELLED2;           /* 0x23F */
    *p++ = STR_REPELLED3;           /* 0x248 */
    *p++ = STR_LAUNCH_RATE;         /* 0x251 */
    *p++ = STR_FIXED;               /* 0x25E */
    *p++ = STR_PUSH_RATE;           /* 0x267 */
    *p++ = "long";                  /* 0x274: two bones, fn_800B9884 updates one of them */
    *p++ = "short";                 /* 0x279 */
    *p++ = STR_GRAVITY;             /* 0x27F */
    *p++ = STR_FRICTION;            /* 0x28A */
    *p++ = STR_MARK_SHAKE_TIME;     /* 0x293 */
    *p++ = STR_MARK_SHAKE_SIZE;     /* 0x2A2 */
    *p++ = "eff";                   /* 0x2B3: bones that effects of a motion start from */
    *p++ = "eff%d";                 /* 0x2B7 */
    *p++ = STR_WATER_AHEAD;         /* 0x2BD */
    *p++ = "EID_K_POISON_H";        /* 0x2C8: hit effects */
    *p++ = "EID_K_GUARD";           /* 0x2D7 */
    *p++ = STR_DODGE_REPEL;         /* 0x2E3 */
    *p++ = "EID_K_CRIT1";           /* 0x2EC */
    *p++ = "EID_K_ATTK1";           /* 0x2F8 */
    *p++ = "shield";                /* 0x304: bone */
    *p++ = "target";                /* 0x30B: bone of an effect that has to reach the opponent */
    *p++ = "magic";                 /* 0x312: bone that magic starts from */
    *p++ = STR_FLASH_TIME;          /* 0x318 */
    *p++ = STR_KILL_STOP;           /* 0x325 */
    *p++ = STR_JUMP_DISTANCE;       /* 0x32E */
    *p++ = STR_OVER_DISTANCE;       /* 0x33B */
    *p++ = STR_BACK_DISTANCE;       /* 0x348 */
    *p++ = STR_SOUND_CHECK;         /* 0x351: of a function that is not in the DOL */
}
#endif

#endif
