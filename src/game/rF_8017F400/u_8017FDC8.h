/* The arrows that the event scripts draw on the map (process "E_EventArrowManager"), the original file
 * 0x8017FDC8..0x80180FC4: what its constructor and its update share. The script commands are the next original file
 * (fn_80180FC4.cpp). Names are guesses.
 *
 * The file owns .rodata 0x8036B618-0x8036B640 (the name of the process, then the one string of its functions), .data
 * 0x80387CD0-0x80387CF8 (the script, fn_80180E40.cpp), .sdata 0x804CA7D0-0x804CA7D8 (the colour below), .sbss
 * 0x804CB900-0x804CB908 (a texture, fn_8017FE30.cpp) and .sdata2 0x804CE558-0x804CE598. */
#ifndef RF_8017F400_U_8017FDC8_H
#define RF_8017F400_U_8017FDC8_H
#include "game/rF_8017F400/types.h"

extern "C" {

extern GXColor lbl_804CA7D0; /* colour of a track until fn_80180C98 sets another one */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
GXColor lbl_804CA7D0 = { 0x00, 0x40, 0x80, 0xFF };
#endif

/* The colour is passed by value: the original keeps the copy on the stack. */
static inline void Track_SetColor(Track* t, GXColor c)
{
    t->color = c;
}

static inline void Track_Reset(Track* t)
{
    t->count = 0;
    t->unkA = 0;
    t->unkC = 0.0f;
    t->unk10 = 0.0f;
    t->unk14 = 0.0f;
    t->unk18 = 0.0f;
    t->unk1C = 0.0f;
    t->unk4 = 0;
    t->unk6 = 0;
    Track_SetColor(t, lbl_804CA7D0);
}

}

#endif
