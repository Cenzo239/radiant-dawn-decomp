/* Event script containers: the running script VM and the error of the last script operation. */
#include "game/rG_800A3D88/cmb.h"

#pragma auto_inline off

extern "C" {

ScriptVm* fn_800C3558() {
    return lbl_804CB6B4;
}

void fn_800C3560(ScriptVm* vm) {
    lbl_804CB6B4 = vm;
}

void fn_800C3568(ScriptVm* vm) {
    lbl_804CB6B4->replaced = 1;
    lbl_804CB6B4 = vm;
}

u32 fn_800C357C() {
    return lbl_804CB6B8;
}

void fn_800C3584(u32 error) {
    lbl_804CB6B8 = error;
}

} // extern "C"
