#ifndef U_802020AC_H
#define U_802020AC_H
/* helpbar.h for link unit 802020AC-80205584, with HbRc declaring its own v0.

   HbRc (hb_widget.h) only inherits a virtual function, so MWCC writes a weak copy of its virtual table (0xC bytes)
   at the end of the .data of every object that constructs a widget. Other units drop it at link time. This one keeps
   it, because fn_80204348 refers to its .data section as a whole, and 0x8038E720 already belongs to the next
   translation unit. With a v0 of its own the class has its table where that function is defined, that is, not here.
   The macro only matches the constructor `HbRc()`. When HbRc declares v0 in hb_widget.h itself, include
   game/helpbar.h directly and drop this file. */
#if !TARGET_PC
#define HbRc() virtual void v0(); HbRc()
#endif
#include "game/helpbar.h"
#undef HbRc
#endif
