#include "game/auto/m2c_prelude.h"
/* One side of a battle. fn_801CE6A0 fills it in from the unit, fn_801CE760 copies it. Names are guesses. */
typedef struct BattleSide {
    void *unit;    /* 0x00 */
    u8 army;       /* 0x04: 0 if the unit's byte 0x48B is set, else 1 */
    u8 index;      /* 0x05: its place in BattleState.side */
    s16 hp;        /* 0x06, 0x08, 0x0A: hit points; fn_801CEC98 starts with 0x0A in all three */
    s16 x8;
    s16 xA;
    s16 hpMax;     /* 0x0C */
    s16 hpChange;  /* 0x0E: change of 0x0A by the events that fn_801CEC98 reads */
    s16 x10;       /* 0x10..0x16: the unit's halfwords 0x448, 0x44A, 0x44E and 0x458, then set by events */
    s16 x12;
    s16 x14;
    s16 x16;
    s16 x18;
    s16 x1A;
    s16 x1C;
    s16 x1E;
} BattleSide;

/* The state of the running battle, read from the event queue at lbl_803C8E80 + 0xDE0: fn_801CE800 resets it, fn_801CEAE0
 * and fn_801CEC98 move it on, fn_801D0518 copies it. */
typedef struct BattleState {
    s8 actor;             /* 0x00: index of the acting side; -1 none */
    u8 x1;
    s16 x2;
    s16 x4;
    s16 x6;               /* 0x06: event that chose the acting side (0x25..0x28) */
    u8 isOver;            /* 0x08: side 0 or 1 has no hit points left */
    u8 x9;
    u8 xA;
    u8 xB;
    u8 skillCount;        /* 0x0C */
    u16 skills[32];       /* 0x0E: the skill events up to the next turn, in the order of fn_801CF3E4 */
    BattleSide side[3];   /* 0x50 */
    s16 event;            /* 0xB0: position in the event queue */
} BattleState;

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern BattleState lbl_8041EC58;
#else
BattleState lbl_8041EC58;
#endif

BattleState *fn_801CE7F4(void) {
    return &lbl_8041EC58;
}
