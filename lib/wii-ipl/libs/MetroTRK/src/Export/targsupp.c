#include <TRK_Hollywood_Revolution.h>

#pragma force_active on

// The IPL source is one asm function with four `entry` points. Entries are not function symbols and
// main.dol has four functions of 8 bytes here, so each one is its own asm function (same bytes).
// FE10: the block starts on a 16-byte boundary (0x8029A0F0; the object before it ends at 0x8029A0E4).
// The IPL objects align it by 32 (4.3U) or 8 (other versions).
#ifdef __MWERKS__
#pragma function_align 16
asm DSIOResult TRKAccessFile(MessageCommandID cmd, unsigned int handle, int* count, unsigned char* buffer) {
    nofralloc
    twi 31, r0, 0
    blr
}

#pragma function_align 8
asm DSIOResult TRKOpenFile() {
    nofralloc
    twi 31, r0, 0
    blr
}

asm DSIOResult TRKCloseFile() {
    nofralloc
    twi 31, r0, 0
    blr
}

asm DSIOResult TRKPositionFile() {
    nofralloc
    twi 31, r0, 0
    blr
}
#endif // __MWERKS__

#pragma force_active reset
