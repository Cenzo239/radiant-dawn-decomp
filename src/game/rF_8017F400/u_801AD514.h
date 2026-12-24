/* The timed texts of the events (processes "E_Timei", 0x801AD514..0x801ADE00): a line of text that fades in, stays for a
 * while and fades out, alone or on a dark bar. The type of the process and its two scripts, which the per-function files
 * of this original file share. Names are guesses. */
#ifndef RF_8017F400_U_801AD514_H
#define RF_8017F400_U_801AD514_H
#include "game/rF_8017F400/types.h"

extern "C" {

/* The process. The functions that start one (0x801ADA54..0x801ADCE4) fill it in. */
typedef struct TimedText {
    u8 proc[0x30];
    s8 id;            /* 0x30: fn_801ADD1C ends the texts of an id; -1: none */
    u8 state;         /* 0x31: 0 fades in, 5 stays, 10 fades out */
    u8 alpha;         /* 0x32 */
    u8 align;         /* 0x33: 2: x is the right end of the text (without a bar) */
    s16 time;         /* 0x34: frames since the start of the state */
    s16 fadeIn;       /* 0x36: frames that each state takes */
    s16 wait;         /* 0x38: -1: it stays until fn_801ADD1C or fn_801ADD8C, and no key ends it */
    s16 fadeOut;      /* 0x3A */
    s16 x;            /* 0x3C: of the text, or of the bar */
    s16 y;            /* 0x3E */
    u8 pad40[4];
    const char* text; /* 0x44: its message id */
    u8 unk48;         /* 0x48: only set to 0 */
} TimedText;

/* defined in fn_801AD7D8.cpp */
extern void* lbl_80389210[]; /* script of a text alone */
extern void* lbl_80389234[]; /* script of a text on a bar */

extern void fn_801AD514(TimedText* p);
extern void fn_801AD5A4(TimedText* p);
extern void fn_801AD614(TimedText* p);
extern void fn_801AD7D8(TimedText* p);

}

#endif
