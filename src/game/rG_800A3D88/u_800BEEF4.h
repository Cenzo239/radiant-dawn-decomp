#ifndef RG_U_800BEEF4_H
#define RG_U_800BEEF4_H

/* The code strings of the weapons of the battle characters (one original file, 0x800BEEF4-0x800C1220), which the
 * compiler pools into one read-only object (lbl_80365B64, 0xD4 bytes). The functions write them as literals, so that
 * the pool belongs to the source like in the original. The Shift-JIS ones are names of settings that the battle data
 * file is searched for (fn_800A84A4). */
#pragma pool_strings on
#pragma readonly_strings on

#define STR_ARROW_SPACING "\x96\xEE\x8A\xD4\x8A\x75"                              /* "arrow interval" */
/* Things in flight (fn_800C0478): speed, how far past the target they fly, rotation, height of the arc. */
#define STR_JAVELIN_SPEED "\x8E\xE8\x91\x84\x91\xAC\x93\x78"                      /* "javelin speed" */
#define STR_JAVELIN_OFFSET "\x8E\xE8\x91\x84\x95\xE2\x90\xB3"                     /* "javelin correction" */
#define STR_JAVELIN_TURN "\x8E\xE8\x91\x84\x89\xF1\x93\x5D"                       /* "javelin rotation" */
#define STR_JAVELIN_SWAY "\x8E\xE8\x91\x84\x97\x68\x82\xEA"                       /* "javelin sway" */
#define STR_HANDAXE_OFFSET "\x8E\xE8\x95\x80\x95\xE2\x90\xB3"                     /* "hand axe correction" */
#define STR_HANDAXE_TURN "\x8E\xE8\x95\x80\x89\xF1\x93\x5D"                       /* "hand axe rotation" */
#define STR_HANDAXE_SWAY "\x8E\xE8\x95\x80\x97\x68\x82\xEA"                       /* "hand axe sway" */
#define STR_ARROW_SPEED "\x96\xEE\x91\xAC\x93\x78"                                /* "arrow speed" */
#define STR_ARROW_OFFSET "\x96\xEE\x95\xE2\x90\xB3"                               /* "arrow correction" */
#define STR_ARROW_TURN "\x96\xEE\x89\xF1\x93\x5D"                                 /* "arrow rotation" */
#define STR_LIGHT_SPEED "\x8C\x79\x8A\xED\x91\xAC\x93\x78"                        /* "light weapon speed" */
#define STR_LIGHT_OFFSET "\x8C\x79\x8A\xED\x95\xE2\x90\xB3"                       /* "light weapon correction" */
#define STR_LIGHT_TURN "\x8C\x79\x8A\xED\x89\xF1\x93\x5D"                         /* "light weapon rotation" */
#define STR_TRAIL_SPEED "\x8B\x4F\x90\xD5\x88\xDA\x93\xAE\x91\xAC\x93\x78"        /* "trail movement speed" */
#define STR_WEAPON_FADE_TIME "\x95\x90\x8A\xED\x8F\x6F\x8C\xBB\x8E\x9E\x8A\xD4"   /* "weapon appearance time" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. Static, so that the generated unit keeps one copy. */
static void BattleWeaponStrPool(const char** p)
{
    *p++ = "xwp/%s/%s";             /* 0x00: files of a weapon, without the extension */
    *p++ = ".cmp";                  /* 0x0A: archive with the others */
    *p++ = ".gs";                   /* 0x0F */
    *p++ = ".g";                    /* 0x13 */
    *p++ = ".tpl";                  /* 0x16: textures */
    *p++ = ".ga";                   /* 0x1B: animation, not all weapons have one */
    *p++ = STR_ARROW_SPACING;       /* 0x1F */
    *p++ = "BW001";                 /* 0x26: first bone of a bow */
    *p++ = "BG001";                 /* 0x2C: first bone of a crossbow */
    *p++ = "SFX_BTL_HANDAXE_MOVE1"; /* 0x32: every second turn of a hand axe in flight */
    *p++ = STR_JAVELIN_SPEED;       /* 0x48 */
    *p++ = STR_JAVELIN_OFFSET;      /* 0x51 */
    *p++ = STR_JAVELIN_TURN;        /* 0x5A */
    *p++ = STR_JAVELIN_SWAY;        /* 0x63 */
    *p++ = STR_HANDAXE_OFFSET;      /* 0x6C */
    *p++ = STR_HANDAXE_TURN;        /* 0x75 */
    *p++ = STR_HANDAXE_SWAY;        /* 0x7E */
    *p++ = STR_ARROW_SPEED;         /* 0x87 */
    *p++ = STR_ARROW_OFFSET;        /* 0x8E */
    *p++ = STR_ARROW_TURN;          /* 0x95 */
    *p++ = STR_LIGHT_SPEED;         /* 0x9C */
    *p++ = STR_LIGHT_OFFSET;        /* 0xA5 */
    *p++ = STR_LIGHT_TURN;          /* 0xAE */
    *p++ = "tr";                    /* 0xB7: bone that the trail starts from */
    *p++ = STR_TRAIL_SPEED;         /* 0xBA */
    *p++ = STR_WEAPON_FADE_TIME;    /* 0xC7 */
}
#endif

#endif
