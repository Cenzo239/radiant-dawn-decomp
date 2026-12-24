/* AI: staves and skill commands (0x80169510..0x8016CB18, one original file): what its per-function files share.
 * Include game/rQ_80163178/common.h first: it has no include guard. */
#ifndef RQ_80163178_U_80169510_H
#define RQ_80163178_U_80169510_H

/* A staff and the routine with which the AI uses it: record of lbl_80387690. Names are guesses. */
struct StaffAct {
    const char* id; /* 0x0: item id */
    void* item;     /* 0x4: the item, looked up by fn_80169510 */
    /* 0x8: use the staff in `slot` from a tile that passes `tile`, on the best unit that passes `target` (a healing staff:
     * on the best one that does not); nonzero when the AI's action is chosen */
    BOOL (*func)(Unit* u, int slot, Filter* target, Filter* tile);
};

extern "C" {
extern StaffAct lbl_80387690[]; /* the last record is empty */
int fn_8012BB48(Unit*, void*);  /* can the unit use the staff? */
}

/* the record of staff `it` when the unit can use it, else 0 */
static inline StaffAct* FindAct(Unit* u, u8* it) {
    if (fn_8012BB48(u, it)) {
        StaffAct* e;
        for (e = lbl_80387690; e->id; e++) {
            if (it == e->item && e->func) {
                return e;
            }
        }
    }
    return 0;
}

#endif
