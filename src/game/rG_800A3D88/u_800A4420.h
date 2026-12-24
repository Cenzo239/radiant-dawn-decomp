#ifndef RG_U_800A4420_H
#define RG_U_800A4420_H

/* The code strings of the battle camera (one original file, 0x800A4420-0x800A64AC), which the compiler pools into one
 * read-only object (lbl_80365064, 0x145 bytes). The functions write them as literals, so that the pool belongs to the
 * source like in the original. The Shift-JIS ones are names that the battle data file is searched for: values that
 * hold for all units (fn_800A84A4), values and flags of one unit (fn_800A7370, fn_800A7460), and the names of the
 * cameras (fn_800A8324). */
#pragma pool_strings on
#pragma readonly_strings on

#define STR_CAM_SPEED "\x83\x4A\x83\x81\x83\x89\x95\xE2\x8A\xD4\x91\xAC\x93\x78"    /* "camera interpolation speed" */
#define STR_CAM_FLIP "\x83\x4A\x83\x81\x83\x89\x94\xBD\x93\x5D"                     /* "camera flip" */
#define STR_HIT_TIME "\x92\xCA\x8F\xED\x97\x68\x82\xEA\x8E\x9E\x8A\xD4"             /* "normal shake time" */
#define STR_HIT_SIZE "\x92\xCA\x8F\xED\x97\x68\x82\xEA\x83\x54\x83\x43\x83\x59"     /* "normal shake size" */
#define STR_HIT_PAD "\x92\xCA\x8F\xED\x97\x68\x82\xEA\x83\x70\x83\x62\x83\x68"      /* "normal shake pad" */
#define STR_CRITICAL_TIME "\x95\x4B\x8E\x45\x97\x68\x82\xEA\x8E\x9E\x8A\xD4"        /* "critical shake time" */
#define STR_CRITICAL_SIZE "\x95\x4B\x8E\x45\x97\x68\x82\xEA\x83\x54\x83\x43\x83\x59"
#define STR_CRITICAL_PAD "\x95\x4B\x8E\x45\x97\x68\x82\xEA\x83\x70\x83\x62\x83\x68"
#define STR_GUARD_TIME "\x96\x68\x8C\xE4\x97\x68\x82\xEA\x8E\x9E\x8A\xD4"           /* "guard shake time" */
#define STR_GUARD_SIZE "\x96\x68\x8C\xE4\x97\x68\x82\xEA\x83\x54\x83\x43\x83\x59"
#define STR_GUARD_PAD "\x96\x68\x8C\xE4\x97\x68\x82\xEA\x83\x70\x83\x62\x83\x68"
#define STR_CAM_LEAN "\x83\x4A\x83\x81\x83\x89\x8A\xF1\x82\xE8\x94\xE4\x97\xA6"     /* "camera lean ratio" */
#define STR_CAM_NEAR "\x83\x4A\x83\x81\x83\x89\x8C\xC0\x8A\x45\x8B\xDF"             /* "camera limit near" */
#define STR_CAM_FAR "\x83\x4A\x83\x81\x83\x89\x8C\xC0\x8A\x45\x89\x93"              /* "camera limit far" */
#define STR_CAM_SCALE "\x83\x4A\x83\x81\x83\x89\x94\xE4\x97\xA6"                    /* "camera ratio" */
#define STR_CAM_HEIGHT "\x83\x4A\x83\x81\x83\x89\x92\xC7\x94\xF6\x8D\x82\x93\x78"   /* "camera follow height" */
#define STR_FOCUS_NEAR "\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x58\x8B\xDF\x8B\x97\x97\xA3" /* "focus short distance" */
#define STR_FOCUS_FAR "\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x58\x89\x93\x8B\x97\x97\xA3"  /* "focus long distance" */
#define STR_FOCUS_AIR_NEAR "\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x58\x8B\xF3\x8B\xDF"     /* "focus sky near" */
#define STR_FOCUS_AIR_FAR "\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x58\x8B\xF3\x89\x93"      /* "focus sky far" */
#define STR_FOCUS_WALL "\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x58\x95\xC7"                 /* "focus wall" */
#define STR_MIDDLE "(\x92\x86)"                                                     /* "(middle)" */
#define STR_LARGE "(\x91\xE5)"                                                      /* "(large)" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. Static, so that the generated unit keeps one copy. */
static void BattleCamStrPool(const char** p)
{
    *p++ = STR_CAM_SPEED;      /* 0x00 */
    *p++ = STR_CAM_FLIP;       /* 0x0F */
    *p++ = STR_HIT_TIME;       /* 0x1A */
    *p++ = STR_HIT_SIZE;       /* 0x27 */
    *p++ = STR_HIT_PAD;        /* 0x36 */
    *p++ = STR_CRITICAL_TIME;  /* 0x45 */
    *p++ = STR_CRITICAL_SIZE;  /* 0x52 */
    *p++ = STR_CRITICAL_PAD;   /* 0x61 */
    *p++ = STR_GUARD_TIME;     /* 0x70 */
    *p++ = STR_GUARD_SIZE;     /* 0x7D */
    *p++ = STR_GUARD_PAD;      /* 0x8C */
    *p++ = STR_CAM_LEAN;       /* 0x9B */
    *p++ = STR_CAM_NEAR;       /* 0xAA */
    *p++ = STR_CAM_FAR;        /* 0xB7 */
    *p++ = STR_CAM_SCALE;      /* 0xC4 */
    *p++ = STR_CAM_HEIGHT;     /* 0xCF */
    *p++ = "xcam/cam";         /* 0xDE: model file of the camera */
    *p++ = ".gs";              /* 0xE7 */
    *p++ = ".g";               /* 0xEB */
    *p++ = STR_FOCUS_NEAR;     /* 0xEE */
    *p++ = STR_FOCUS_FAR;      /* 0xFF */
    *p++ = STR_FOCUS_AIR_NEAR; /* 0x110 */
    *p++ = STR_FOCUS_AIR_FAR;  /* 0x11F */
    *p++ = STR_FOCUS_WALL;     /* 0x12E */
    *p++ = STR_MIDDLE;         /* 0x13B */
    *p++ = STR_LARGE;          /* 0x140 */
}
#endif

#endif
