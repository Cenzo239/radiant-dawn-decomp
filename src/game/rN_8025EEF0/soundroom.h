/* The sound room (process "E_SoundRoom", 0x8026D470..0x8026FC38): a list of songs over changing pictures. This header has
   the types, the string pool and the variables of the original file. Only files of the link unit 0x8026D470..0x8026FBC8
   may include it, because it defines the variables. The initialised data stands in fn_8026F630.cpp. */
#ifndef RN_8025EEF0_SOUNDROOM_H
#define RN_8025EEF0_SOUNDROOM_H
#include "game/rN_8025EEF0/calls.h"

/* The strings of the functions are one pool, lbl_8037340C, in the order in which the file first uses them. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): it gives each string its original offset in every file that
   includes this header. */
extern "C" void SoundRoomStrPool(const char** p) {
    p[0] = "MSR_NAVI_SELECT";            /* 0x00 */
    p[1] = "MSR_";                       /* 0x10 */
    p[2] = "%02d";                       /* 0x15 */
    p[3] = "MSR_???";                    /* 0x1A */
    p[4] = "%s%s %s%s %s%s %s%s %s%s";   /* 0x22 */
    p[5] = "MSR_SELECT";                 /* 0x3B */
    p[6] = "MSR_END";                    /* 0x46 */
    p[7] = "MSR_PLAY";                   /* 0x4E */
    p[8] = "MSR_RND";                    /* 0x57 */
    p[9] = "MSR_BACK";                   /* 0x5F */
    p[10] = "MSR_STOP";                  /* 0x68 */
    p[11] = "SFX_SYS_CANCEL1";           /* 0x71 */
    p[12] = "soundroom.bin";             /* 0x81 */
    p[13] = "window/soundroom/soundroom"; /* 0x8F */
    p[14] = ".cms";                      /* 0xAA */
    p[15] = "/window/fence.tpl";         /* 0xAF */
    p[16] = "";                          /* 0xC1 */
}
#endif

/* soundroom.bin: the number of pictures, the pictures, the number of songs, the songs */
struct RoomPicture { const char* name; s16 x; s16 y; s16 s; }; /* s: size in percent */
struct RoomSong { const char* name; const char* b; };

struct Rect16 { s16 x, y, w, h; };

/* The state of the process, 0x170 bytes */
struct SoundRoom {
    void* tex;              /* 0x000 window/soundroom/soundroom.cms */
    void* tex2;             /* 0x004 /window/fence.tpl, only on a wide screen */
    int* file;              /* 0x008 soundroom.bin */
    int n;                  /* 0x00C number of pictures */
    int m10;                /* 0x010 number of songs */
    RoomPicture* items;     /* 0x014 */
    RoomSong* e2;           /* 0x018 */
    int m1C;                /* 0x01C the picture on the screen */
    int m20;                /* 0x020 frames until the chosen song starts, -1: none is waiting */
    int m24;                /* 0x024 the song under the cursor */
    int m28;                /* 0x028 the song that plays, -1: none */
    int m2C;                /* 0x02C position in m34 */
    int m30;                /* 0x030 number of songs the player can hear */
    u8* m34;                /* 0x034 these songs in random order */
    const char* m38;        /* 0x038 name of the picture on the screen */
    const char* m3C;        /* 0x03C name of the picture before it, which fades out */
    s16 m40, m42;           /* 0x040 opacity of the list, now and at the end of the fade */
    void* bar;              /* 0x044 the scroll bar */
    char txt[2][0x80];      /* 0x048 the help line while no song plays and while one plays */
    f32 m148;               /* 0x148 first line of the list */
    s16 m14C, m14E;         /* 0x14C it scrolls from, to */
    s16 m150, m152;         /* 0x150 frames left, frames in all */
    s16 m154, m156;         /* 0x154 the cursor */
    s16 m158;               /* 0x158 frames left of its move */
    s16 m15A, m15C;         /* 0x15A it moves from */
    s16 m15E, m160;         /* 0x15E to */
    s16 m162, m164;         /* 0x162 the window of the list */
    s16 m166, m168;         /* 0x166 its size */
    s16 m16A, m16C;         /* 0x16A the name plate of the song that plays */
    s16 m16E;               /* 0x16E its opacity */
};

struct SoundRoomProc { u8 pad[0x30]; SoundRoom* m30; };

/* The variables of the original file, .sbss 0x804CC040..0x804CC068, in its order. */
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern SoundRoomProc* lbl_804CC040;
extern SoundRoom* lbl_804CC044;
extern s8 lbl_804CC048;
extern Rect16 lbl_804CC050;
extern s8 lbl_804CC058;
extern Rect16 lbl_804CC060;
#else
SoundRoomProc* lbl_804CC040;
SoundRoom* lbl_804CC044;
s8 lbl_804CC048;            /* lbl_804CC050 is constructed (it is a static of fn_8026D73C) */
Rect16 lbl_804CC050;        /* clip rectangle of the name plate */
s8 lbl_804CC058;            /* lbl_804CC060 is constructed (the same) */
Rect16 lbl_804CC060;        /* clip rectangle of the list */
#endif
}

#endif
