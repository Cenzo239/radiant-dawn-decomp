#include "game/rE_800E5DE4/slottbl.h"

typedef struct GameCfg {
    u8 pad0[0x8A];
    u8 unk8A; /* 0x8A */
} GameCfg;

extern void fn_80110D38(SlotEnt*);
extern u8 lbl_803CAB38[];
extern GameCfg* fn_8006074C(void*);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_803856A0[];
#else
/* The slot table of each side (guessed), by GameCfg.unk8A; the last .data object of the original source file. */
extern SlotTbl lbl_804CB750;
extern SlotTbl lbl_804CB758;
extern SlotTbl lbl_804CB760;
extern SlotTbl lbl_804CB768;
extern SlotTbl lbl_804CB770;
SlotTbl* lbl_803856A0[6] = {
    NULL, &lbl_804CB758, &lbl_804CB760, &lbl_804CB768, &lbl_804CB770, &lbl_804CB750
};
#endif

void fn_80105154(void) {
}

int fn_80105158(SlotTbl* t) {
    int n = 0;
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key) {
            n++;
        }
    }
    return n;
}

int fn_80105194(SlotTbl* t) {
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key == NULL) {
            return i;
        }
    }
    return -1;
}

int fn_80105328(SlotTbl* t, void* key) {
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key == key) {
            return i;
        }
    }
    return -1;
}

void fn_801053DC(SlotTbl* t, int i) {
    fn_80110D38(&t->ents[i]);
}

void* fn_8010599C(u8 i) {
    return lbl_803856A0[i];
}

void* fn_801059B0(void) {
    return lbl_803856A0[fn_8006074C(lbl_803CAB38)->unk8A];
}
