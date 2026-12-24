/* Face files by name: start reading one, and is it read. */
#include "game/rG_800A3D88/types.h"

#pragma auto_inline off

extern "C" {

void* fn_800C3FD0(void*);
void fn_800C3EE0(void*, u16);
void fn_800C3F64(void*);

void fn_800C7B14() {
}

void fn_800C7B18(void* name, int f) {
    fn_800C3EE0(fn_800C3FD0(name), (u16)(f | 0x2000));
}

void fn_800C7B50(void* name) {
    fn_800C3F64(fn_800C3FD0(name));
}

} // extern "C"
