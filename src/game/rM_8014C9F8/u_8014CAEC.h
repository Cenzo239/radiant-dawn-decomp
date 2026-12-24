/* Name plate of the speaking face and the brightness fades of the faces (unit 8014CAEC-8014D370): what the
 * per-function files of the unit share. Names are guesses except the process names. */
#ifndef U_8014CAEC_H
#define U_8014CAEC_H

#include "game/rM_8014C9F8/types.h"

/* E_FaceName: the name plate over the speaking face */
struct Banner : Proc {
    char str[0x20];  /* 0x30: the name */
    u32 id;          /* 0x50: face id (a "FID_..." string) the name belongs to */
    s16 x;           /* 0x54 */
    s16 y;           /* 0x56 */
    u8 fadeFrom;     /* 0x58 */
    u8 fadeTo;       /* 0x59 */
    u8 fadeCur;      /* 0x5A */
    u8 fadeLen;      /* 0x5B */
    u8 alpha;        /* 0x5C */
    u8 width;        /* 0x5D */
};

/* E_BriFader: takes the brightness of a face to a new value */
struct Fade : Proc {
    u8* target;      /* 0x30: the face; its brightness is the byte at +0x41 */
    u8 from;         /* 0x34 */
    u8 to;           /* 0x35 */
    u8 cur;          /* 0x36 */
    u8 len;          /* 0x37 */
};

/* state of the talk window: flags and a count of the script tokens read */
struct Saved {
    u32 w;
    u16 h;
};

extern "C" {

extern u32 lbl_804CB700;
extern Saved lbl_804CB878;

/* Scripts of the two processes: command words, some followed by an operand. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80386C80[];
extern u8 lbl_80386CBC[];
#else
extern void* lbl_80386C80[15]; /* E_FaceName */
extern void* lbl_80386CBC[5];  /* E_BriFader */
#endif

}

#endif
