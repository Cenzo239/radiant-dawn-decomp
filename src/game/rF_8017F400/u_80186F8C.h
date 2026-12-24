/* The options screen (process "E_ConfigMode", 0x80186F8C..0x801912E0): the types, the table of options and the string
 * pool that the per-function files of this original file share. The table is defined in fn_80186FA4.cpp, the process
 * script in fn_80191134.cpp. Names are guesses; those of the options come from their message ids. */
#ifndef RF_8017F400_U_80186F8C_H
#define RF_8017F400_U_80186F8C_H
#include "game/rF_8017F400/types.h"

extern "C" {

/* The options: ConfigItem.id, and the cases of fn_801875CC (draws the setting) and fn_8018F4F4 (changes it) */
enum {
    CFG_ANIM,        /*  0: battle animations; confirmed on "per unit", it opens the list of the units */
    CFG_BTLCAM,      /*  1: camera of the battles */
    CFG_GAMESPEED,   /*  2 */
    CFG_MESSSPEED,   /*  3 */
    CFG_GRID,        /*  4: grid of the map, percent */
    CFG_TERWIN,      /*  5: terrain window */
    CFG_UNITWIN,     /*  6: unit window, one of six kinds or none */
    CFG_BTLWIN,      /*  7: battle window */
    CFG_CTRLINFO,    /*  8: help text of the buttons (0x801912E0) */
    CFG_HP_GAUGE,    /*  9 */
    CFG_UNITMASK,    /* 10 */
    CFG_UNITCIRCLE,  /* 11 */
    CFG_HELP,        /* 12 */
    CFG_REMOTE_DIR,  /* 13: how the remote is held */
    CFG_CAMUD,       /* 14: camera up and down */
    CFG_CAMLR,       /* 15: camera left and right */
    CFG_WIDE,        /* 16: wide screen; never in the list */
    CFG_ADJUST,      /* 17: confirmed, it opens the adjustment of the screen */
    CFG_AUTOCUR,     /* 18 */
    CFG_AUTOTURNEND, /* 19 */
    CFG_TALKSFX,     /* 20 */
    CFG_SND_OUTPUT,  /* 21: mono, stereo, surround */
    CFG_BGM,         /* 22: the volumes, percent */
    CFG_SE,          /* 23 */
    CFG_ENV,         /* 24 */
    CFG_VOICE,       /* 25 */
    CFG_RUMBLE,      /* 26 */
    CFG_ACHIEVE,     /* 27 */
    CFG_DEFAULT      /* 28: confirmed, it sets every option back */
};

/* An option: record of lbl_803881E8. The lines of the screen (+0x7D of the process) are indices into that table. */
typedef struct ConfigItem {
    u8 id;            /* 0x0: CFG_xxx */
    u8 show;          /* 0x1: it has a line as long as the game was never cleared */
    u8 showCleared;   /* 0x2: it has a line once the game was cleared on any difficulty (system save, +0x20) */
    u8 unk3;          /* 0x3: set for the battle animations, the adjustment and the sound; no function reads it */
    u8 unk4;          /* 0x4: set for the battle animations; no function reads it */
    const char* name; /* 0x8: message id of the name */
    const char* help; /* 0xC: message id of the explanation */
} ConfigItem;

extern ConfigItem lbl_803881E8[29];

/* The part of the screen that the list may draw on; fn_80186F8C passes it to GXSetScissor */
struct ClipRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    ClipRect() {} /* the static one of fn_8018732C has a flag for it: lbl_804CB918 */
};

/* The string pool of the original file, lbl_8036C0A8, in the order in which its functions first use the strings.
 * ConfigStringPool is scaffolding: it gives each string its pool offset in every file that includes this header and is
 * not game code (dead-stripped at link time). */
#if !TARGET_PC
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
void ConfigStringPool(const char** p) {
    p[0] = "%s %s %s";                     /* 0x000 */
    p[1] = "MCFG_SELE_ITEMS";              /* 0x009 */
    p[2] = "MCFG_SELE_CONTENTS";           /* 0x019 */
    p[3] = "MCFG_RETURN";                  /* 0x02C */
    p[4] = "MCFG_CHANGE";                  /* 0x038 */
    p[5] = "[%s]";                         /* 0x044 */
    p[6] = "MCFG_MAP";                     /* 0x049 */
    p[7] = "MCFG_IDENT";                   /* 0x052 */
    p[8] = "dummy";                        /* 0x05D */
    p[9] = "MCFG_OFF";                     /* 0x063 */
    p[10] = "MCFG_NORMAL_2";               /* 0x06C */
    p[11] = "MCFG_HORIZON";                /* 0x07A */
    p[12] = "MCFG_NORMAL";                 /* 0x087 */
    p[13] = "MCFG_MANUAL";                 /* 0x093 */
    p[14] = "MCFG_FAST";                   /* 0x09F */
    p[15] = "MCFG_SLOW";                   /* 0x0A9 */
    p[16] = "MCFG_MAXSPEED";               /* 0x0B3 */
    p[17] = "MCFG_ON";                     /* 0x0C1 */
    p[18] = "1";                           /* 0x0C9 */
    p[19] = "2";                           /* 0x0CB */
    p[20] = "3";                           /* 0x0CD */
    p[21] = "4";                           /* 0x0CF */
    p[22] = "5";                           /* 0x0D1 */
    p[23] = "6";                           /* 0x0D3 */
    p[24] = "MCFG_SIMPLE";                 /* 0x0D5 */
    p[25] = "MCFG_DETAIL";                 /* 0x0E1 */
    p[26] = "MCFG_CAPTION";                /* 0x0ED */
    p[27] = "MCFG_RM_VERTICAL";            /* 0x0FA */
    p[28] = "MCFG_RM_HORIZON";             /* 0x10B */
    p[29] = "MCFG_NORMAL_E";               /* 0x11B */
    p[30] = "MCFG_REVERSE";                /* 0x129 */
    p[31] = "MCFG_WIDE";                   /* 0x136 */
    p[32] = "MCFG_ADJUST_A";               /* 0x140 */
    p[33] = "MCFG_MONO";                   /* 0x14E */
    p[34] = "MCFG_STEREO";                 /* 0x158 */
    p[35] = "MCFG_SURROUND";               /* 0x164 */
    p[36] = "MCFG_AUTO";                   /* 0x172 */
    p[37] = "window/configmode/configmode"; /* 0x17C */
    p[38] = ".cms";                        /* 0x199 */
    p[39] = "SFX_SYS_CURSOR_WINDOW_MOVE2"; /* 0x19E */
    p[40] = "SFX_SYS_CANCEL1";             /* 0x1BA */
    p[41] = "SFX_SYS_CURSOR_WINDOW_MOVE1"; /* 0x1CA */
    p[42] = "SFX_SYS_SELECT1";             /* 0x1E6 */
}
#pragma pop
#endif

}

#endif
