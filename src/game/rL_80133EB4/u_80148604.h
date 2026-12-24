/* The talk window (one original file, 0x80148604..0x8014CAEC): the state of the running conversation and what else the
 * per-function files of the link unit share. All names are guesses except those of the processes. */
#ifndef U_80148604_H
#define U_80148604_H

#include "game/rL_80133EB4/map3d.h"

extern "C" {

/* The running conversation */
struct Talk {
    void* proc;        /* 0x000: the process E_Talk, 0 = no conversation */
    u32 str0;          /* 0x004: the text, a std::string: up to 10 characters are kept here (their number in the 7 low */
    u32 str1;          /* 0x008:   bits of the first byte, they begin at the second); a longer one has the top bit set, */
    char* strp;        /* 0x00C:   its length in str1 and its buffer in strp */
    char* cur;         /* 0x010: the next character of the text */
    void* x14;         /* 0x014: the background (process of a layout "RID_...") */
    void* x18;         /* 0x018: name of the layout the window belongs to */
    u8 slots[0x19C - 0x1C]; /* 0x01C: 16 face ids ("FID_...") of 0x18 bytes, set by the text code FL */
    s8 x19c[0x28];     /* 0x19C: for each of them the index in actor, -1 = not shown; +0x10: face id of the last speaker */
    void* x1c4[8];     /* 0x1C4: effects the text has started */
    void* x1e4;        /* 0x1E4: the next free entry of x1c4 */
    u8 x1e8;           /* 0x1E8: one window for everybody, that of the layout x18 */
    u8 x1e9;           /* 0x1E9: the scene changes and ends behind a screen fade */
    u8 x1ea;           /* 0x1EA: the text waits for a screen fade */
    u8 x1eb;
    s16 x1ec;          /* 0x1EC: mouth of the speaker: 0 moves, 8 closed, 0x20 open */
    s16 x1ee;          /* 0x1EE: the same one step ago */
    s16 x1f0;          /* 0x1F0: mouth while the text runs (text code m) */
    u8 x1f2;           /* 0x1F2: mode of the fade that brings the screen back */
    u8 x1f3;           /* 0x1F3: sound of the text, 0 to 4 (text code O) */
    u32 x1f4;          /* 0x1F4: frames until the next step */
    u32 x1f8;          /* 0x1F8: flags for the next face */
    u32 x1fc;
    s8 cur200;         /* 0x200: slot of the speaker */
    s8 x201;           /* 0x201: slot whose name is shown */
    s8 x202;           /* 0x202: window of the speaker */
    s8 x203;           /* 0x203: window of the speaker whose name is shown */
    s16 x204;          /* 0x204: length of a screen fade in ms (text code FT) */
    s16 x206;          /* 0x206: frames (text code s) */
    u8* actor[5];      /* 0x208: the faces */
    void* x21c[9];     /* 0x21C: the windows */
    void* x240;        /* 0x240: the window the text goes to */
};

/* Flags of the talk system and the number of text codes read so far */
struct TalkState {
    u32 f;
    u16 ctr;
};

/* The message log (its functions are the next original file, rM_8014C9F8/fn_8014EABC.cpp) */
struct TalkLog {
    char names[0x10][0x20];  /* 0x0000 */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;                 /* 0x4200 */
    int last;                /* 0x4204 */
    char cur[0x18];          /* 0x4208: face id of the speaker */
    u8 pad4220[0xC];
    int cnt;                 /* 0x422C: lines in use */
    int line;                /* 0x4230: line and column of the next character */
    int col;                 /* 0x4234 */
    u8 fresh;                /* 0x4238 */
    u8 pad4239;
    s16 h423A;
    s16 scroll;              /* 0x423C */
    s8 dir;                  /* 0x423E */
    s8 speed;                /* 0x423F */
    s16 alpha;               /* 0x4240 */
    s16 dalpha;              /* 0x4242 */
    void* obj;               /* 0x4244 */
    u8 b4248;
};

struct TColor { u8 r, g, b, a; };

/* The part of a layout that opens the window of the conversation (type 2 of the parts, rK_800CF8BC/fn_800D2690.cpp and layout.h) */
struct TalkPart {
    u8 type;
    u8 size;
    s16 z;
    struct TalkPartVt* vt; /* 0x04 */
    void* x08;     /* 0x08: name of a layout: its only window */
    void* x0c;     /* 0x0C: picture of the window */
    TColor x10;    /* 0x10: colour of the text */
    s16 x14, x16;  /* 0x14: position of the text */
    s16 x18, x1a;  /* 0x18: position of the picture */
    s16 x1c;       /* 0x1C: width of the text */
    s16 x1e, x20;  /* 0x1E: left and top edge of the box */
    s16 x22;       /* 0x22: its right edge */
    s16 x24;
    u8 x26, x27;   /* 0x26: height of a line, number of lines */
    u8 x28;        /* 0x28: speed */
    u8 x29;
    u8 x2a;        /* 0x2A: Talk::x1e9 */
    u8 x2b;
    u8 x2c;        /* 0x2C: style */
};

/* Its virtual table (the classes have no RTTI) */
struct TalkPartVt {
    void* rtti;
    void* offset;
    void (*load)(TalkPart*, int mode);
    void (*draw)(TalkPart*, int alpha);
    void (*free)(TalkPart*);
};

/* The record with which __register_global_object chains the destructor of a static object */
struct TalkDtorRecord {
    TalkDtorRecord* next;
    void* dtor;
    void* object;
};

/* The variables of the file (.sbss 0x804CB878, .bss 0x80413F10), once for the whole link unit: MWCC lays them out in the
 * order of the definitions. Other units use the first two, the message log and the conversation. */
extern TalkState lbl_804CB878;
extern void* lbl_804CB880;          /* window/talk.tpl */
extern TalkLog lbl_80413F10;
extern char lbl_80418160[0x40];     /* the argument that fn_80148728 has cut out */
extern TalkDtorRecord lbl_804181A0; /* of the conversation (fn_8014C9C8) */
extern Talk lbl_804181AC;
#if !TARGET_PC /* the port takes the data objects from the dtk split */
TalkState lbl_804CB878;
void* lbl_804CB880;
TalkLog lbl_80413F10;
char lbl_80418160[0x40];
TalkDtorRecord lbl_804181A0;
Talk lbl_804181AC;
#endif

/* Process scripts and the virtual table of TalkPart: defined in fn_80148604.cpp */
#if TARGET_PC
extern u8 lbl_80386A98[], lbl_80386B30[];
#else
extern void* lbl_80386A98[38]; /* E_Talk */
extern void* lbl_80386B30[8];  /* E_TalkAway */
extern TalkPartVt lbl_80386B50[1];
#endif

extern u32 lbl_804CB700;  /* flags of the event system; 1 and 2: skipping */
extern u8 lbl_803CA870[]; /* the action being carried out; +0: the unit */

/* functions of this file */
extern char* fn_80148728(u8** s); /* the next "...|" argument of the text */
extern void fn_8014B650(void*);
extern void fn_8014CF98(void);
extern void fn_8014CFEC(void);
extern int fn_8014D070(void*);
extern void fn_8014D220(u32*);
extern void fn_8014D310(u32*);
extern void fn_8014D350(u32*);
extern void fn_8014D364(u32*);
extern void fn_8014EEEC(void*);

/* processes */
extern void* fn_800811E4(void*, void*);
extern void fn_80081A90(void*);
extern void fn_80083174(void*);
extern void fn_80083B78(void*);
extern void* fn_80083B84(void*);
extern void fn_80083DC4(void*, int);
#if TARGET_PC
extern FE10_PROTO struct Proc* fn_80085708(const char*);
#else
extern struct Proc* fn_80085708(const char*); /* finds a process by its name */
#endif

/* layouts */
extern void fn_800D3BCC(void*, int);
extern void fn_800D3C90(void*, int);
extern u8 fn_800D3CF4(void*);
extern void* fn_800D4188(void*, void*); /* opens one */
extern void* fn_800D4228(void*);
extern void fn_800D42A0(void*);

extern void fn_80006A2C(void*);
struct Empty { Empty() {} char c; };
extern void fn_800250B0(u32*, int, u32, const char*, const char*, Empty); /* std::string::replace */
extern void fn_80068C08(void);
extern void fn_80068CBC(void);
extern int fn_80068D74(void);
#if TARGET_PC
extern FE10_PROTO void * fn_80076F54(void*);
#else
extern int fn_80076F54(void*); /* looks a loaded resource up by its name, 0 = there is none */
#endif
extern u8* fn_800C3558(void);
extern void fn_800C4240(void*);
extern void fn_800C7114(void*, void*);
extern void fn_800C71CC(void*, void*);
extern u32 fn_800C7FE8(void);
extern void fn_800C835C(int, int);
extern void fn_800C900C(int, int);
extern const char* fn_800D0864(const void*);
#if TARGET_PC
extern FE10_PROTO void fn_800DF6C8(ptr32<const void>);
#else
extern void fn_800DF6C8(void*);
#endif
extern char* fn_801246A4(void*); /* face id of a unit */
extern char* fn_8012486C(void*); /* face id of its large picture */
extern void* fn_8012CE54(const char*); /* finds a unit by its id */
extern void fn_80150C68(void*);
extern void fn_80150F0C(void*);
extern void fn_80151D28(void*, void*);
extern void* fn_8017F37C(const char*, const char*, const char*); /* joins two strings */
extern void fn_80253EE4(const char*, f32); /* plays a sound */
extern char* strcpy(char*, const char*);
extern u32 strlen(const char*);
extern char* fn_80291110(char*, const char*); /* strcat */
extern int fn_80291188(const char*, const char*); /* strcmp */
extern char* fn_802910CC(void*, const char*, int); /* strncpy */

struct PT { u8 pad0[0x30]; Talk* t; }; /* E_TalkAway */

}

/* The inline functions with string literals. MWCC keeps the strings of an inline function apart from the string pool,
 * writable, and puts them behind the other data of the file: the function defined last comes first, and in a function
 * the last literal (.data 0x80386B64..0x80386C79, .sdata 0x804CA740..0x804CA795). That is why these functions stand
 * together here and in this order. */

/* the sound of a step of the text */
inline void TalkSound(u8 style) {
    switch (style) {
    case 0: break;
    case 1: fn_80253EE4("SFX_SYS_MSG1", 0.0f); break;
    case 2: fn_80253EE4("SFX_SYS_MSG2", 0.0f); break;
    case 3: fn_80253EE4("SFX_SYS_MSG3", 0.0f); break;
    case 4: fn_80253EE4("SFX_SYS_MSG4", 0.0f); break;
    }
}

/* text code R: opens a layout; a scene does it behind a screen fade (label 1 of E_Talk) */
inline int TalkOpenLayout(Talk* t, u8** s) {
    fn_800D4188(fn_8017F37C("RID_", fn_80148728(s), 0), t->proc);
    if (t->x1e9 && !(lbl_804CB700 & 3)) {
        fn_80083DC4(t->proc, 1);
        return 2;
    }
    if (t->x18) fn_800D3BCC(fn_800D4188(t->x18, t->proc), 8);
    return 1;
}

/* text codes B and b: another background, the dummy ("RID_" + katakana "damii") if there is none of this name */
inline void TalkSetBackground(Talk* t, u8** s) {
    void* p;
    if (t->x14) {
        fn_80081A90(t->x14);
        t->x14 = 0;
    }
    p = fn_8017F37C("RID_", fn_80148728(s), 0);
    if (fn_80076F54(p) == 0) p = (void*)"RID_\x83_\x83~\x81[";
    t->x14 = fn_800D4188(p, t->proc);
}

/* An id that stands for whatever face the unit has at the moment (L: the large picture); ME is the unit that acts. */
#define TALK_FACE(alias, unit, face) \
    if (fn_80291188(d, alias) == 0) { void* v = unit; if (v) d = face(v); }
/* text code FL: the face ids of the speakers */
inline void TalkReadFaces(Talk* t, u8** s) {
    char buf[0x40];
    char* d;
    char* w;
    int i;
    u8* q;
    q = t->slots;
    for (i = 0; i < 16; i++, q += 0x18) {
        w = fn_80148728(s);
        if (w == 0) return;
        d = buf;
        strcpy(d, "FID_");
        fn_80291110(d, w);
        TALK_FACE("FID_IKE", fn_8012CE54("PID_IKE"), fn_801246A4);
        TALK_FACE("FID_MICAIAH", fn_8012CE54("PID_MICAIAH"), fn_801246A4);
        TALK_FACE("FID_SOTHE", fn_8012CE54("PID_SOTHE"), fn_801246A4);
        TALK_FACE("FID_LUCHINO", fn_8012CE54("PID_LUCHINO"), fn_801246A4);
        TALK_FACE("FID_MEG", fn_8012CE54("PID_MEG"), fn_801246A4);
        TALK_FACE("FID_L_IKE", fn_8012CE54("PID_IKE"), fn_8012486C);
        TALK_FACE("FID_L_MICAIAH", fn_8012CE54("PID_MICAIAH"), fn_8012486C);
        TALK_FACE("FID_L_SOTHE", fn_8012CE54("PID_SOTHE"), fn_8012486C);
        TALK_FACE("FID_L_LUCHINO", fn_8012CE54("PID_LUCHINO"), fn_8012486C);
        TALK_FACE("FID_L_MEG", fn_8012CE54("PID_MEG"), fn_8012486C);
        TALK_FACE("FID_ME", *(void**)lbl_803CA870, fn_801246A4);
        TALK_FACE("FID_LME", *(void**)lbl_803CA870, fn_8012486C);
        fn_802910CC(q, d, 0x18);
    }
}
#undef TALK_FACE

/* a window scrolls or fades: the text waits */
inline struct Proc* TalkScrolls() { return fn_80085708("E_TalkScroller"); }
inline struct Proc* TalkFades() { return fn_80085708("E_TalkFader"); }

#endif
