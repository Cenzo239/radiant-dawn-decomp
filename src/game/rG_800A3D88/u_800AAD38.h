#ifndef RG_U_800AAD38_H
#define RG_U_800AAD38_H

/* The code strings of the battle sequence (one original file, 0x800AAD38-0x800AE940), which the compiler pools into one
 * read-only object (lbl_80365488, 0x25D bytes). The functions write them as literals, so that the pool belongs to the
 * source like in the original. The Shift-JIS ones are names that the battle data file is searched for: motions
 * (fn_800A8208, fn_800B727C, fn_800B196C), settings that hold for all units (fn_800A84A4), values and flags of one unit
 * (fn_800A7370, fn_800A7460), skills (fn_800A7D44) and weapons (fn_800A8008). */
#pragma pool_strings on
#pragma readonly_strings on

/* Motions. */
#define STR_CRITICAL "\x95\x4B\x8E\x45"                              /* "critical"; also the name of a skill */
#define STR_GATHER "\x83\x60\x83\x83\x81\x5B\x83\x57"                /* "charge": gathers power for a skill */
#define STR_CHARGE "\x93\xCB\x8C\x82"                                /* "charge": runs at the opponent */
#define STR_STANCE_TIRED "\x94\xE6\x82\xEA\x8D\x5C\x82\xA6"          /* "tired stance" */
#define STR_STANCE "\x8D\x5C\x82\xA6"                                /* "stance" */
#define STR_APPEAL "\x83\x41\x83\x73\x81\x5B\x83\x8B"                /* "appeal": the pose before the fight */
#define STR_MASTERY1 "\x89\x9C\x8B\x60\x82\x50"                      /* "mastery skill 1" */
#define STR_MASTERY2 "\x89\x9C\x8B\x60\x82\x51"
#define STR_MASTERY3 "\x89\x9C\x8B\x60\x82\x52"
#define STR_MASTERY4 "\x89\x9C\x8B\x60\x82\x53"
#define STR_MASTERY5 "\x89\x9C\x8B\x60\x82\x54"
#define STR_GUARD "\x83\x4B\x81\x5B\x83\x68"                         /* "guard" */
#define STR_FLINCH "\x8B\xC2\x82\xAF\x94\xBD\x82\xE8"                /* "bend backwards" */
#define STR_DODGE2 "\x89\xF1\x94\xF0\x82\x51"                        /* "dodge 2" */
#define STR_DODGE1 "\x89\xF1\x94\xF0\x82\x50"                        /* "dodge 1" */
#define STR_RUN "\x91\x96\x82\xE8"                                   /* "run" */
#define STR_DEATH "\x8E\x80\x96\x53"                                 /* "death" */
#define STR_VICTORY "\x8F\x9F\x97\x98"                               /* "victory" */
#define STR_FALL "\x93\x7C\x82\xEA"                                  /* "fall" */
#define STR_BLOWN_AWAY "\x90\x81\x82\xC1\x94\xF2\x82\xD1"            /* "blown away" */

/* Flags of a unit. */
#define STR_APPEAL_FIRST "\x83\x41\x83\x73\x81\x5B\x83\x8B\x90\xD8\x91\xD6" /* "appeal switch" */
#define STR_DODGE_REPEL "\x89\xF1\x94\xF0\x92\x65\x82\xAB"           /* "dodge by repelling" */
#define STR_STANCE_FORCED "\x8B\xAD\x90\xA7\x8D\x5C\x82\xA6"         /* "forced stance" */

/* A value of a unit: where it stands when the fight starts. */
#define STR_START_POSITION "\x8F\x89\x8A\xFA\x88\xCA\x92\x75"        /* "initial position" */

/* The weapon that a unit with the skill SID_AURA_YUNE holds (fn_800AB41C). */
#define STR_RAGNELL_AURA "\x83\x89\x83\x4F\x83\x6C\x83\x8B(\x83\x49\x81\x5B\x83\x89)" /* "Ragnell(aura)" */

/* Settings: times in frames, distances, and the scale of the time while a blow is shown in slow motion. */
#define STR_MASTERY_DELAY "\x89\x9C\x8B\x60\x83\x58\x83\x4C\x83\x8B\x92\x78\x89\x84"      /* "mastery skill delay" */
#define STR_START_WAIT "\x8A\x4A\x8E\x6E\x91\x4F\x91\xD2\x82\xBF\x8E\x9E\x8A\xD4"         /* "wait before the start" */
#define STR_DODGE_WAIT "\x89\xF1\x94\xF0\x8C\xE3\x91\xD2\x82\xBF\x8E\x9E\x8A\xD4"         /* "wait after a dodge" */
#define STR_COUNTER_WAIT "\x94\xBD\x8C\x82\x91\x4F\x91\xD2\x82\xBF\x8E\x9E\x8A\xD4"       /* "wait before a counter" */
#define STR_RUN_START_DISTANCE "\x91\x96\x82\xE8\x8A\x4A\x8E\x6E\x8B\x97\x97\xA3"         /* "run start distance" */
#define STR_RUN_CAM_DISTANCE "\x91\x96\x82\xE8\x83\x4A\x83\x81\x83\x89\x8B\x97\x97\xA3"   /* "run camera distance" */
#define STR_SHOT_CAM_DELAY "\x94\xAD\x8E\xCB\x83\x4A\x83\x81\x83\x89\x92\x78\x89\x84"     /* "shot camera delay" */
#define STR_COUNTER_DELAY "\x83\x4A\x83\x45\x83\x93\x83\x5E\x81\x5B\x92\x78\x89\x84"      /* "counter delay" */
#define STR_DEATH_FADE_TIME "\x8E\x80\x96\x53\x83\x74\x83\x46\x81\x5B\x83\x68\x8E\x9E\x8A\xD4" /* "death fade time" */
#define STR_VICTORY_FADE_TIME "\x8F\x9F\x97\x98\x83\x74\x83\x46\x81\x5B\x83\x68\x8E\x9E\x8A\xD4" /* "victory fade time" */
#define STR_GROWTH_WAIT "\x90\xAC\x92\xB7\x8C\xE3\x91\xD2\x82\xBF\x8E\x9E\x8A\xD4"        /* "wait after growth" */
#define STR_END_WAIT "\x90\xED\x93\xAC\x8C\xE3\x91\xD2\x82\xBF\x8E\x9E\x8A\xD4"           /* "wait after the fight" */
#define STR_MASTERY_SLOW_RATE "\x89\x9C\x8B\x60\x83\x58\x83\x8D\x81\x5B\x94\xE4\x97\xA6"  /* "mastery skill slow ratio" */
#define STR_MASTERY_SLOW_TIME "\x89\x9C\x8B\x60\x83\x58\x83\x8D\x81\x5B\x8E\x9E\x8A\xD4"  /* "mastery skill slow time" */
#define STR_MASTERY_SLOW_DELAY "\x89\x9C\x8B\x60\x83\x58\x83\x8D\x81\x5B\x92\x78\x89\x84" /* "mastery skill slow delay" */
#define STR_KILL_SLOW_RATE "\x8E\x7E\x82\xDF\x83\x58\x83\x8D\x81\x5B\x94\xE4\x97\xA6"     /* "last blow slow ratio" */
#define STR_KILL_SLOW_TIME "\x8E\x7E\x82\xDF\x83\x58\x83\x8D\x81\x5B\x8E\x9E\x8A\xD4"     /* "last blow slow time" */
#define STR_KILL_SLOW_DELAY "\x8E\x7E\x82\xDF\x83\x58\x83\x8D\x81\x5B\x92\x78\x89\x84"    /* "last blow slow delay" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. Static, so that the generated unit keeps one copy.
 * The strings 0x10C-0x15F stand before those of fn_800AD068, but most of their users come after it (fn_800ADE58,
 * fn_800AE0A8, fn_800AE230, fn_800AE368): the original probably had that code in earlier functions, inlined there. */
static void BattleSeqStrPool(const char** p)
{
    *p++ = STR_CRITICAL;           /* 0x00 */
    *p++ = STR_MASTERY_DELAY;      /* 0x05 */
    *p++ = STR_GATHER;             /* 0x14 */
    *p++ = STR_APPEAL_FIRST;       /* 0x1D */
    *p++ = STR_RAGNELL_AURA;       /* 0x2A */
    *p++ = STR_CHARGE;             /* 0x3B */
    *p++ = STR_STANCE_TIRED;       /* 0x40 */
    *p++ = STR_STANCE;             /* 0x49 */
    *p++ = STR_APPEAL;             /* 0x4E */
    *p++ = STR_START_WAIT;         /* 0x57 */
    *p++ = STR_DODGE_WAIT;         /* 0x66 */
    *p++ = STR_COUNTER_WAIT;       /* 0x75 */
    *p++ = STR_MASTERY1;           /* 0x84 */
    *p++ = STR_MASTERY2;           /* 0x8B */
    *p++ = STR_MASTERY3;           /* 0x92 */
    *p++ = STR_MASTERY4;           /* 0x99 */
    *p++ = STR_MASTERY5;           /* 0xA0 */
    *p++ = STR_GUARD;              /* 0xA7 */
    *p++ = STR_FLINCH;             /* 0xAE */
    *p++ = STR_DODGE2;             /* 0xB7 */
    *p++ = STR_DODGE1;             /* 0xBE */
    *p++ = STR_DODGE_REPEL;        /* 0xC5 */
    *p++ = STR_RUN;                /* 0xCE */
    *p++ = STR_RUN_START_DISTANCE; /* 0xD3 */
    *p++ = STR_RUN_CAM_DISTANCE;   /* 0xE0 */
    *p++ = STR_SHOT_CAM_DELAY;     /* 0xEF */
    *p++ = "SFX_BTL_MISS1";        /* 0xFE */
    *p++ = STR_COUNTER_DELAY;      /* 0x10C */
    *p++ = STR_DEATH;              /* 0x11B */
    *p++ = STR_DEATH_FADE_TIME;    /* 0x120 */
    *p++ = STR_VICTORY;            /* 0x131 */
    *p++ = STR_STANCE_FORCED;      /* 0x136 */
    *p++ = STR_VICTORY_FADE_TIME;  /* 0x13F */
    *p++ = STR_GROWTH_WAIT;        /* 0x150 */
    *p++ = STR_END_WAIT;           /* 0x15F */
    *p++ = STR_FALL;               /* 0x16E */
    *p++ = STR_BLOWN_AWAY;         /* 0x173 */
    *p++ = STR_MASTERY_SLOW_RATE;  /* 0x17C */
    *p++ = STR_MASTERY_SLOW_TIME;  /* 0x18B */
    *p++ = STR_MASTERY_SLOW_DELAY; /* 0x19A */
    *p++ = STR_KILL_SLOW_RATE;     /* 0x1A9 */
    *p++ = STR_KILL_SLOW_TIME;     /* 0x1B8 */
    *p++ = STR_KILL_SLOW_DELAY;    /* 0x1C7 */
    *p++ = "SFX_BTL_DAMAGE_SPECIAL1"; /* 0x1D6 */
    *p++ = "SFX_BTL_DAMAGE_DOWN1"; /* 0x1EE */
    *p++ = "SFX_BTL_DAMAGE_FINISH1"; /* 0x203 */
    *p++ = "SFX_BTL_NO_DAMAGE1";   /* 0x21A */
    *p++ = STR_START_POSITION;     /* 0x22D */
    *p++ = "LastBattlePreMovie";   /* 0x236: names of event scripts, this one and the next */
    *p++ = "LastBattlePostMovie";  /* 0x249 */
}
#endif

#endif
