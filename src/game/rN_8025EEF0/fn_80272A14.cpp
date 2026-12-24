/* Conversation room: the lookups for the functions that serve both processes */
#include "game/rN_8025EEF0/room.h"

#pragma use_lmw_stmw on

extern "C" {

Room* fn_80272A14(void) { return roomData(); }
s16* fn_80272A8C(void) { return roomData()->m24; }
f32* fn_80272B08(void) { return roomData()->m4; }
int fn_80272B84(void) { return curS(); }
void fn_80272C68(int v) { setCurS(v); }
f32 fn_80272D58(void) { return curF(); }
int fn_80272E3C(int k) { return roomFlag(k); }

}
