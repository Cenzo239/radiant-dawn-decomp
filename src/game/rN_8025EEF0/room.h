#ifndef RN_8025EEF0_ROOM_H
#define RN_8025EEF0_ROOM_H
#include "game/rN_8025EEF0/calls.h"

/* The conversation room (0x80272A14..0x8027D7CC): the list of the base conversations of this game (process
   "E_ConversationRoom") and of the support conversations of "The Sacred Stones" (process "E_ConversationRoomFe8"). This
   header has the string pool, the types and the variables of the original file. Only files of the link unit
   0x80272A14..0x8027D784 may include it, because it defines the variables. The scripts stand in fn_8027CC3C.cpp. */

/* The strings of the functions are one pool, lbl_8037359C, in the order in which the file first uses them. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): it gives each string its original offset in every file that
   includes this header. */
extern "C" void RoomStrPool(const char** p) {
    p[0] = "E_ConversationRoom";                        /* 0x000 */
    p[1] = "E_ConversationRoomFe8";                     /* 0x013 */
    p[2] = "%s %s";                                     /* 0x029 */
    p[3] = "OTHER";                                     /* 0x02F */
    p[4] = "MCR_OTHER";                                 /* 0x035 */
    p[5] = "%3d \x81\x93";                              /* 0x03F with a wide percent sign */
    p[6] = "/";                                         /* 0x046 */
    p[7] = "A";                                         /* 0x048 */
    p[8] = "B";                                         /* 0x04A */
    p[9] = "C";                                         /* 0x04C */
    p[10] = "MCR_NAVI_SELECT";                          /* 0x04E */
    p[11] = "MCR_NAVI_SELECT_FE8";                      /* 0x05E */
    p[12] = "%s%s %s%s %s%s";                           /* 0x072 */
    p[13] = "MCR_SELECT";                               /* 0x081 */
    p[14] = "MCR_CANCEL";                               /* 0x08C */
    p[15] = "MCR_DECIDE";                               /* 0x097 */
    p[16] = "SFX_SYS_CANCEL1";                          /* 0x0A2 */
    p[17] = "SFX_SYS_CURSOR_WINDOW_MOVE1";              /* 0x0B2 */
    p[18] = "SFX_SYS_SELECT1";                          /* 0x0CE */
    p[19] = "SFX_SYS_MISS1";                            /* 0x0DE */
    p[20] = "conversationroom.bin";                     /* 0x0EC */
    p[21] = "window/conversationroom/conversationroom"; /* 0x101 */
    p[22] = ".cms";                                     /* 0x12A */
    p[23] = "CONV_INFO_DATA";                           /* 0x12F */
    p[24] = "Mess/e_yell_fe8.m";                        /* 0x13E */
    p[25] = "CONVERSATION_FE8_YELL_DATA";               /* 0x150 */
    p[26] = "";                                         /* 0x16B */
}
#endif

/* The part that both processes have. The lists: 0 chapters or characters, 1 the chapters, 2 the characters, 3 and 4 the
   conversations of one of them, 5 the support conversations. */
struct Room {
    s16 m0;         /* 0x00 the screen: 0 two lists, 1 conversations, 2 support conversations */
    u8 pad2[2];
    f32 m4[4];      /* 0x04 first line shown of each list */
    f32 m14;
    f32 m18;
    s16 m1C;        /* 0x1C the list scrolls from, to */
    s16 m1E;
    s16 m20;        /* 0x20 frames left, frames in all */
    s16 m22;
    s16 m24[4];     /* 0x24 line of the cursor in each list */
    s16 m2C;
    u8 pad2E[2];
    s16 m30;        /* 0x30 the list with the cursor */
    s16 m32;        /* 0x32 the cursor */
    s16 m34;
    s16 m36;        /* 0x36 frames left of its move */
    s16 m38;        /* 0x38 it moves from */
    s16 m3A;
    s16 m3C;        /* 0x3C to */
    s16 m3E;
    s16 m40;        /* 0x40 the window, from its centre */
    s16 m42;
    s16 m44;        /* 0x44 its size */
    s16 m46;
    f32 m48;        /* 0x48 its centre */
    f32 m4C;
    f32 m50;        /* 0x50 its scale */
    s16 m54;        /* 0x54 frames until it is open */
    u8 pad56[2];
    void* m58;      /* 0x58 the scroll bar */
    void* m5C;      /* 0x5C window/conversationroom/conversationroom.cms */
};
struct ConvItem { char* m0; char* m4; int m8; int mC; };
/* The state of E_ConversationRoom, 0x1F0 bytes */
struct ConvSt {
    s16 m0;         /* 0x000 bit 0: a conversation runs, nothing is drawn */
    u8 pad2[2];
    void* m4;       /* 0x004 conversationroom.bin */
    void* m8;       /* 0x008 save data */
    int n;          /* 0x00C CONV_INFO_DATA: the conversations, 0x30 bytes each */
    u8* tbl;        /* 0x010 */
    int m14;        /* 0x014 the chapters */
    char** names;   /* 0x018 */
    int m1C;        /* 0x01C the characters */
    char** names2;  /* 0x020 */
    void* items[0x28]; /* 0x024 the conversations of the chosen chapter or character */
    int count;      /* 0x0C4 */
    char text[0x40]; /* 0x0C8 its title */
    Room room;      /* 0x108 */
    char help[0x80]; /* 0x168 the help line */
    s16 m1E8;       /* 0x1E8 opacity */
    int m1EC;       /* 0x1EC percent of the conversations that were heard */
};
/* An entry of CONVERSATION_FE8_YELL_DATA: a pair of characters and what to call for the conversations at C, B and A */
struct Fe8Item {
    char* a;        /* 0x00 first character */
    char* b;        /* 0x04 second character */
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int k20;        /* 0x20 flag ids of the C / B / A conversations */
    int k24;
    int k28;
};
/* The state of E_ConversationRoomFe8, 0xF4 bytes */
struct Fe8St {
    void* flags;    /* 0x00 save data */
    int n;          /* 0x04 */
    Fe8Item* items; /* 0x08 */
    Room room;      /* 0x0C */
    char help[0x80]; /* 0x6C the help line */
    s16 mEC;        /* 0xEC opacity */
    int mF0;        /* 0xF0 percent of the conversations that were heard */
};
struct ConvProc { u8 pad[0x30]; ConvSt* m30; };
struct Fe8Proc { u8 pad[0x30]; Fe8St* m30; };
struct RC { s16 x, y, w, h; };

/* The variables of the original file, .sbss 0x804CC068..0x804CC0A8, in its order. */
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern ConvProc* lbl_804CC068;
extern ConvSt* lbl_804CC06C;
extern Fe8Proc* lbl_804CC070;
extern Fe8St* lbl_804CC074;
extern s8 lbl_804CC078;
extern RC lbl_804CC080;
extern s8 lbl_804CC088;
extern RC lbl_804CC090;
extern s8 lbl_804CC098;
extern RC lbl_804CC0A0;
FE10_PROTO int fn_80245368(void* p, p32arg);
#else
ConvProc* lbl_804CC068;     /* the process E_ConversationRoom */
ConvSt* lbl_804CC06C;       /* its state */
Fe8Proc* lbl_804CC070;      /* the process E_ConversationRoomFe8 */
Fe8St* lbl_804CC074;        /* its state */
s8 lbl_804CC078;            /* lbl_804CC080 is constructed (it is a static of fn_80275FD4) */
RC lbl_804CC080;            /* clip rectangle of the two lists */
s8 lbl_804CC088;            /* lbl_804CC090 is constructed (a static of fn_80277E10) */
RC lbl_804CC090;            /* clip rectangle of the conversations */
s8 lbl_804CC098;            /* lbl_804CC0A0 is constructed (a static of fn_8027970C) */
RC lbl_804CC0A0;            /* clip rectangle of the support conversations */
int fn_80245368(void* p, int k);
#endif
}

/* Which of the two processes runs? One function for each name (fn_8027D6C4 is the first one): as the parameter of an
   inline function the name would be hoisted out of the loops of fn_80275FD4. */
static inline BOOL isRoom(void) { return fn_80085708("E_ConversationRoom") != 0; }
static inline BOOL isRoomFe8(void) { return fn_80085708("E_ConversationRoomFe8") != 0; }
static inline Room* roomData(void) {
    if (isRoom()) {
        return &lbl_804CC06C->room;
    }
    if (isRoomFe8()) {
        return &lbl_804CC074->room;
    }
    return 0;
}
static inline void* roomTex(void) {
    if (isRoom()) {
        return lbl_804CC06C->room.m5C;
    }
    if (isRoomFe8()) {
        return lbl_804CC074->room.m5C;
    }
    return 0;
}
/* Was conversation k heard? */
static inline int roomFlag(int k) {
    if (isRoom()) {
        return fn_80245368(lbl_804CC06C->m8, k);
    }
    if (isRoomFe8()) {
        return fn_80245368(lbl_804CC074->flags, k);
    }
    return 0;
}
/* Current-page values. The local pointer keeps the addi in a saved register across the second roomData(). */
static inline f32 curF(void) { f32* q = roomData()->m4; return q[roomData()->m30]; }
static inline void setCurF(f32 v) { f32* q = roomData()->m4; q[roomData()->m30] = v; }
static inline s16 curS(void) { s16* q = roomData()->m24; return q[roomData()->m30]; }
static inline void setCurS(int v) { s16* q = roomData()->m24; q[roomData()->m30] = v; }
#endif
