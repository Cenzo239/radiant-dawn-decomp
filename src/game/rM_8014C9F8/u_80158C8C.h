/* AI scripts (unit 80158C8C-8015F65C): what the per-function files of the original file share: a command, the table of the
 * commands and the state of the script that runs. Table and state are defined in fn_80158C8C.cpp.
 *
 * A unit has four scripts (Unit 0x394: their names, for fn_80076F54), each with the number of its next command (Unit
 * 0x3B0): 0 chooses the action, 1 the move, 2 the second move of a unit that acts twice; nothing runs 3. A script is an
 * array of commands. The functions 80158CA0..80159244 run one command: they look its number up in the table and call its
 * function, which also moves the script on, to the next command (fn_80129550) or to a label (fn_8015960C). The names of
 * the commands are those of the table, the others are guesses. */
#ifndef U_80158C8C_H
#define U_80158C8C_H

#include "game/rM_8014C9F8/types.h"

struct Unit;

/* The commands. CP_NAME, CP_INDEX, CP_LABEL, CP_NOATTACK, CP_PARAMATTACK, CP_RUNAWAYMOVE and the two CP_TERRAIN... only go on
 * to the next command. */
enum {
    CP_NAME = -2, /* x: name of the script */
    CP_INDEX,
    CP_LABEL,  /* number c */
    CP_IF,     /* to label d if result a is > (b 0), >= (1), == (2), <= (3), < (4) or != (5) c */
    CP_CALL,   /* calls the function x, by a chance of a percent */
    CP_CHANGE, /* gives the unit new scripts: x, y, z, w */
    CP_BRANCH, /* to label d, 0: to the start */
    CP_POKEEVENT,
    CP_IFDONE,  /* to label d if an action is chosen (a 1) or none (a 0) */
    CP_CANCEL,  /* drops the chosen action */
    CP_IFMOVED, /* CP_IFDONE, but only if the action is on another tile */

    /* actions */
    CP_PERSONATK = 100,
    CP_ALLUNITATK,
    CP_NOATTACK,
    CP_NOMOVEATK,
    CP_ALLJOBATK,
    CP_ALLUNITROD,
    CP_NOMOVEROD,
    CP_ALLUNITSTEAL,
    CP_NOMOVESTEAL,
    CP_PARAMATTACK,
    CP_ALLUNITSKILL,
    CP_NOMOVESKILL,
    CP_ALLUNITSHOOT,
    CP_ALLUNITROCK,
    CP_FORCEROCK,
    CP_ALLUNITTACKLE,
    CP_ALLUNITATK_DIRECT,
    CP_ALLUNITCROSSFIRE,
    CP_ALLUNITATK_TEAMMOVE,
    CP_ALLUNITATK_FLYING,
    CP_ALLUNITATK_ONDST,
    CP_ALLUNITROD_ONDST,
    CP_ALLUNITATK_NETUZO,
    CP_ALLUNITRESCUE,
    CP_ALLUNITFORCERESCUE,

    /* moves */
    CP_POINTMOVE = 200,
    CP_PERSONMOVE,
    CP_NOMOVE,
    CP_NEARESTJOBMOVE,
    CP_LOOTERMOVE,
    CP_SAFETYMOVE,
    CP_NEARESTUNITMOVE,
    CP_NEARESTUNIVEMOVENOCOST,
    CP_RUNAWAYMOVE,
    CP_EVENTMOVE,
    CP_RANDOMMOVE,
    CP_ESCAPEMOVE,
    CP_BREAKMOVE,
    CP_TERRAINMOVE,
    CP_TERRAINGROUPMOVE,
    CP_TALKMOVE,
    CP_ROUTEMOVE,
    CP_NEARESTUNITMOVEINDIRECT,
    CP_TALKNOMOVE,
    CP_TEAMCOMMANDERMOVE,
    CP_ATTACKABLEUNITMOVE,
    CP_FLYINGUNITMOVE,
    CP_RETURNMOVE,
    CP_DETACHUNITMOVE,
    CP_NEARESTUNITRESCUEMOVE,
    CP_NEARESTUNITFORCERESCUEMOVE,
    CP_NEARESTTORCHMOVE,
    CP_RANDOMREWARPMOVE,
    CP_SAFETYREWARPMOVE,
    CP_NEARESTUNITSTEALMOVE,

    /* tests, which set a result (AiCfg::res), and the use of items */
    CP_CHECKINVADE = 500,
    CP_CHECKLYCANTHROPE,
    CP_USEITEM,
    CP_USETRAPITEM,
    CP_CHECKHP,
    CP_CHECKREADYTOLYCANTHROPE,
    CP_CHECKBEASTPOINT,
    CP_METAMORPHOSE,
    CP_CHECKLINKUNIT,
    CP_CHECKDISTANCE,

    /* the unit's move */
    CP_ADJUSTIDO = 600,
    CP_ADJUSTTEAMIDO,
    CP_RESTOREIDO,

    /* the script stops for this time */
    CP_RET = 1000,
    CP_END,
    CP_YIELD
};

/* One command of a script. What the arguments mean depends on the command; the comments give the usual ones. */
struct AiCmd {
    int op; /* 0x00: CP_xxx */
    int a;  /* 0x04: percent chance that an action is tried; tests: number of a result (AiCfg::res) */
    int b;  /* 0x08: most danger (fn_801676D8) that the unit accepts on a tile, -1: its HP (fn_8016D11C) */
    int c;  /* 0x0C: a number: label, range, side, value to compare with, tile (x << 16 | y) */
    int d;  /* 0x10: label to go on at */
    u32 fl; /* 0x14: options; bit 0: x says which units are left out */
    u32 x;  /* 0x18: what it is about: a name (unit, item, function, script), a list of names or of tiles; NULL: any unit */
    u32 y;  /* 0x1C */
    u32 z;  /* 0x20 */
    u32 w;  /* 0x24 */
};

/* A record of the table of commands */
struct AiCmdInfo {
    int op;              /* 0x0: CP_xxx; the table is sorted by it */
    void (*fn)(Unit* u); /* 0x4: runs the command lbl_804CB8B8 for the unit */
    const char* name;    /* 0x8 */
};

extern "C" {

extern const AiCmdInfo lbl_8036A780[0x52];

extern u8 lbl_804CB8B0;     /* 1: the script stops for this time, result of 80158CA0..80159244 */
extern AiCmd* lbl_804CB8B8; /* the command that runs */
#if !TARGET_PC              /* the port's files declare it with types of their own */
extern int lbl_804CB8B4;    /* the script that runs, 0..3 */
#endif

}

/* The first record whose number is not below `key`: the lower_bound of the C++ library. */
static inline const AiCmdInfo* LowerBound(const AiCmdInfo* first, int n, const int& key) {
    int k = key;
    int len = n;
    while (len > 0) {
        const AiCmdInfo* i = first;
        int len2 = len / 2;
        i += len2;
        if (i->op < k) {
            first = ++i;
            len -= len2 + 1;
        } else {
            len = len2;
        }
    }
    return first;
}

static inline const AiCmdInfo* FindOp(AiCmd* c) { return LowerBound(lbl_8036A780, 0x52, c->op); }

#endif
