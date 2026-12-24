#include "game/rE_800E5DE4/mapunit.h"

/* Callbacks of the map-unit effect processes E_MuBlend (fn_800FC550), E_MuTransfer (fn_800FC56C,
 * fn_800FC5AC) and E_MuFlag (fn_800FC5D4); the scripts are in fn_800FC5D8.c.
 * fn_800FC5AC and fn_800FC5D4 were one symbol of 0x2C bytes in symbols.txt ("a dead blr after the
 * tail call"). The blr is an empty function of its own: the script table in .data points to
 * 0x800FC5D4. Found by an anonymous donor. */
#pragma use_lmw_stmw off

typedef struct MuFxProc {
    u8 pad0[0x18];
    u32 unk18;       /* 0x18 */
    u8 pad1C[0x14];
    MapUnit* unit;   /* 0x30 */
    s32 unk34;       /* 0x34 */
    s32 unk38;       /* 0x38 */
    u8 pad3C[4];
    u16 flags40;     /* 0x40 */
} MuFxProc;

extern void fn_80008B50(void*);
extern void fn_80083B78(void*);
extern s32 fn_800FAE98(MapUnit*);
extern void fn_80102928(MapUnit*, s32, s32, s32, s32);

void fn_800FC550(MuFxProc* q) {
    if (!(q->flags40 & 0x100)) {
        fn_80008B50(q->unit->model);
    }
}

void fn_800FC56C(MuFxProc* q) {
    if (fn_800FAE98(q->unit)) {
        fn_80083B78(q);
    }
}

void fn_800FC5AC(MuFxProc* q) {
    u32 k = q->unk18;
    if (k == 3) {
        k = 0;
    }
    fn_80102928(q->unit, q->unk34, q->unk38, q->flags40, k);
}

/* a script step that does nothing */
void fn_800FC5D4(MuFxProc* q) {
}
