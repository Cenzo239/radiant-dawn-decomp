/* AI: healing, retreat and items (0x80163178..0x80165718, one original file): what its per-function files share. */
#ifndef RQ_80163178_U_80163178_H
#define RQ_80163178_U_80163178_H
#include "game/rQ_80163178/types.h"

extern "C" {

s16 fn_801237EC(Unit*);            /* maximum HP */
void* fn_8010B228(const char* id); /* item by its id */
int fn_801C8858(void* item);       /* HP that a healing item restores */

/* Ids of the healing items, defined in fn_801633C0.cpp. In the original they are most likely the literals of ItemHeal: MWCC
 * makes the literals of a non-static inline weak, writable objects, the last one first, behind everything else in the
 * .data of the file. As they lie in front of lbl_80387380 here, the link must have kept the copies of the file before. */
extern char lbl_80387348[];
extern char lbl_80387354[];
extern char lbl_80387364[];
extern char lbl_80387374[];

}

/* HP that `item` gives back to `u`, 0 when it is not a healing item (name guessed) */
static inline int ItemHeal(Unit* u, void* item) {
    int r = 0;
    if (item == fn_8010B228(lbl_80387374)) {
        r = fn_801C8858(item);
    } else if (item == fn_8010B228(lbl_80387364)) {
        r = fn_801C8858(item);
    } else if (item == fn_8010B228(lbl_80387354)) {
        r = fn_801C8858(item);
    } else if (item == fn_8010B228(lbl_80387348)) {
        r = fn_801237EC(u);
    }
    return r;
}

#endif
