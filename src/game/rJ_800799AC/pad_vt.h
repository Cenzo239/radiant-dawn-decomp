#ifndef RJ_800799AC_PAD_VT_H
#define RJ_800799AC_PAD_VT_H

/* Class tables of the controller classes, typed slot by slot. `Pad` in pad.h declares the same virtual functions for
 * the callers; the functions themselves are still fn_ functions, so a table here is an initialiser with them. A slot is
 * named after its offset in the table, as in pad.h.
 *
 * Buttons are masks in the common layout of Pad::raw. Types: 0 Wii Remote, 1 Wii Remote with Nunchuk, 2 Classic
 * Controller, 3 GameCube controller, 4 no controller. */

typedef void (*PadFn)(void);

/* 0xEC bytes */
struct PadVt {
    void* rtti; /* 0x00 no RTTI */
    int offset; /* 0x04 */
    PadFn v08;  /* destructor */
    PadFn v0C;  /* (channel) reset the object */
    PadFn v10;  /* clear the latched state */
    PadFn v14;  /* type of the object */
    PadFn v18;  /* type of the controller whose input came last */
    PadFn v1C;  /* button combination of the soft reset, -1: none */
    PadFn v20;  /* button combination that does not start the game at the title, -1: none */
    PadFn v24;  /* sample: buttons, buttons of the sample before, new ones, released ones */
    PadFn v28;
    PadFn v2C;
    PadFn v30;
    PadFn v34;  /* latched state: buttons held */
    PadFn v38;  /* held in the frame before */
    PadFn v3C;  /* pressed, with key repeat */
    PadFn v40;  /* pressed, with a repeat twice as fast */
    PadFn v44;  /* calls v40 */
    PadFn v48;  /* pressed in this frame */
    PadFn v4C;  /* released in this frame */
    PadFn v50;  /* sticks: left x, left y, right x, right y */
    PadFn v54;
    PadFn v58;
    PadFn v5C;
    PadFn v60;  /* left trigger */
    PadFn v64;
    PadFn v68;  /* right trigger */
    PadFn v6C;
    PadFn v70;  /* calls v60 */
    PadFn v74;  /* calls v68 */
    PadFn v78;  /* set what vD8, vDC and vE0 return */
    PadFn v7C;
    PadFn v80;
    PadFn v84;  /* (mask) add buttons to the latched state */
    PadFn v88;  /* (mask) take buttons out of it */
    PadFn v8C;  /* (mask) disable buttons */
    PadFn v90;  /* (mask) enable them */
    PadFn v94;  /* (mask) the disabled ones */
    PadFn v98;  /* (mask) set, clear and test the flags at 0x10 */
    PadFn v9C;
    PadFn vA0;
    PadFn vA4;  /* can it rumble? */
    PadFn vA8;  /* (frames) rumble */
    PadFn vAC;  /* stop the rumble */
    PadFn vB0;  /* set and get the state: 0 connected, negative: error */
    PadFn vB4;
    PadFn vB8;  /* clear the sample */
    PadFn vBC;  /* begin a new sample */
    PadFn vC0;  /* no new sample: keep the last one */
    PadFn vC4;  /* (Wii Remote data, PADStatus) read a sample */
    PadFn vC8;  /* latch the sample */
    PadFn vCC;  /* key repeat and rumble timer */
    PadFn vD0;  /* set what v14 and v18 return */
    PadFn vD4;
    PadFn vD8;  /* key repeat: frames until it starts, frames between two */
    PadFn vDC;
    PadFn vE0;  /* stick value from which a direction counts as a button */
    PadFn vE4;  /* (PADStatus) add the sample of the GameCube controller on the same channel */
    PadFn vE8;  /* is there any input in the sample? */
};

/* Class table of the lock that keeps interrupts off (IntGuard) */
struct IntGuardVt {
    void* rtti;
    int offset;
    PadFn dtor; /* 0x08 */
};

/* All virtual functions of these classes are inline in the original, so the tables are weak: code reaches them by name.
 * They are defined in fn_8007A868.cpp. */
extern "C" {
extern PadVt lbl_80380978; /* 3 GameCube controller */
extern PadVt lbl_80380A64; /* 2 Classic Controller */
extern PadVt lbl_80380B50; /* 1 Wii Remote with Nunchuk */
extern PadVt lbl_80380C3C; /* 0 Wii Remote */
extern PadVt lbl_80380D28; /* 4 no controller */
extern PadVt lbl_80380E14; /* base class: the destructor and vC4 are pure */
extern IntGuardVt lbl_80380F00;
}

#endif
