/* A slot of the save file menu: fn_80196E14 sets it up and reads its file, fn_801972FC reads the file again.
   (The four save buffers of fm_bss.h are addressed through one base register, that of the first.) */
#include "game/rF_8017F400/u_801945C0.h"
extern "C" {
void fn_80196E14(SaveSlot* e, int idx, int kind) {
    memset(e, 0, 0x7c);
    e->flags = 1;
    e->idx = idx;
    e->kind = kind;
    e->moveMode = 0;
    e->frame = 0.0f;
    e->alpha = 0xff;
    e->flags = 1;
    e->read();
}
void fn_801972FC(SaveSlot* e) {
    e->flags &= ~4;
    e->flags &= ~8;
    e->flags &= ~0x10;
    e->flags &= ~0x40;
    e->read();
}
}
