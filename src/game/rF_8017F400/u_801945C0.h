/* The save file menu ("E_FileMenu", 0x801945C0..0x8019FDC0): the data and the inline methods that the per-function files of
 * this original file share.
 *
 * The strings of an inline method are writable objects of their own. The compiler puts them behind everything else in
 * .data (.sdata up to 8 bytes), last one first: "EID_DRAGONBALL" of the markers comes first there (0x80388864) and
 * "FM_CLEAR" of SaveSlot::setExample last (0x80388A00). So the methods that hold strings are here, in the order in which
 * the original file has them.
 *
 * It defines data, so only files whose functions are all in this unit include it. Names are guesses. */
#ifndef RF_8017F400_U_801945C0_H
#define RF_8017F400_U_801945C0_H
#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/fm_bss.h"

/* Process that waits a number of frames; fn_801945E8 starts it. */
struct WaitProc {
    u8 pad[0x30];
    f32 cur; /* 0x30 */
    f32 end; /* 0x34 */
};

extern "C" {
void fn_801945C0(WaitProc* p);
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_803886D8[0x14];
#else
#pragma push
#pragma readonly_strings on
/* Commands of the process scripts: 0x2003 name, 0x2004 call at the end of the process, 0x2005 call every frame, after the
   script, 0x200F call, 0x201A call every frame until fn_80083B78, 0x2010 go to a label if the function returns nonzero,
   0x1001 label, 0x100A wait n frames (0: one), 0x1104 wait for the end of the screen fade, 0x2102 screen fade (3: out;
   milliseconds), 0 end; the upper half of a word is n or the label. */
void* lbl_803886D8[] = {
    (void*)0x2003, (void*)"E_FileMenuWait",
    (void*)0x201A, (void*)fn_801945C0,
    0,
};
#pragma pop
#endif
}

#include "game/rF_8017F400/fm_win.h"

extern "C" {
extern s8 lbl_804CB938; /* is lbl_8041CA08 constructed? */
extern s8 lbl_804CB939; /* is lbl_8041DA88 constructed? */
extern int lbl_804CBFCC; /* result of the last file operation, 0 if it went well */
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB778;
#else
extern char lbl_804CB778[8]; /* the save files of Path of Radiance on the memory card */
#endif

extern void* memset(void*, int, u32);
extern char* strcpy(char*, const char*);
extern void __register_global_object(void*, void*, void*);
extern void* fn_8019FAC8(void*, int); /* destructor of a save object */
extern void fn_80245C88(void*);      /* its constructor */
#if TARGET_PC
extern FE10_PROTO void fn_8024B978(int, ptr32<const void>, p32arg);
extern FE10_PROTO void fn_8024BB8C(int, ptr32<const void>, p32arg);
#else
extern void fn_8024B978(int, void*, int); /* reads the info of a save file */
extern void fn_8024BB8C(int, void*, int); /* the same for a suspended game */
#endif
extern void fn_80246494(void);
extern int fn_80067FE8(int);
extern void* fn_80106A6C(void*, int); /* save file of Path of Radiance, or 0 */
extern int fn_80105B88(void*);        /* is it one ("FE8J")? */
extern int fn_80105BBC(void*);        /* is the game suspended? */
extern void fn_80105DC0(void*, int*, int*, int*); /* play time: hours, minutes, seconds */
extern void* fn_80105DB8(void*);
extern int fn_80105F94(void*);        /* number of the playthrough */

extern void fn_801BCA94(void);
extern void fn_800800D4(int);         /* starts a text */
extern void fn_80080308(void);        /* ends it */
extern void fn_80080330(f32, f32);    /* its position */
extern void fn_800804D4(int, int, int, int); /* its colour */
extern void fn_80080508(GXColor);
extern void fn_80080A94(f32);         /* its size */
extern void fn_80080C24(const char*); /* its characters */
extern u8* fn_800CD204(int);          /* colour of the palette */
extern char* fn_800D0864(const char*); /* text of a message id */
extern int fn_800CA3DC(const char*, int, f32); /* width of a text */
extern void fn_800CB278(s16, s16, int, const char*, ...);
extern int fn_80290DDC(char*, const char*, ...); /* sprintf */
}

/* What the menu reads of a save object (lbl_8041CA08, lbl_8041DA88) */
struct SaveInfo {
    u8 pad[0x28];
    s64 time;       /* 0x28: play time, in ticks of the timer */
    u8 x30[4];
    u8 round;       /* 0x34: number of the playthrough, the first is 1 */
    u8 difficulty;  /* 0x35 */
    u8 chapter;     /* 0x36 */
    u8 place;       /* 0x37: where the game was saved, see SaveSlot::read */
    u8 pad38[8];
    u32 flags;      /* 0x40 */
};

/* A slot of the list, 0x7C bytes */
struct SaveSlot {
    s16 flags;      /* 0x00: 1 shown, 2 chosen, 4 has a file, 8 with a suspended game, 0x10 game completed, 0x20 flashes
                             (just saved), 0x40 no second part of the chapter's name */
    s16 kind;       /* 0x02: 0 save file of this game, 1 of Path of Radiance (memory card) */
    s16 idx;        /* 0x04 */
    s16 flash;      /* 0x06: frames left */
    s16 x, y;       /* 0x08 */
    u8 padc[0x14 - 0xc];
    s16 moveMode;   /* 0x14 */
    u8 pad16[0x1a - 0x16];
    s16 alpha;      /* 0x1A */
    u8 pad1c[0x26 - 0x1c];
    s16 chapter;    /* 0x26 */
    int hours;      /* 0x28: play time */
    int minutes;
    int seconds;
    s16 difficulty; /* 0x34 */
    s16 cleared;    /* 0x36: playthroughs before this one */
    char place[0x40]; /* 0x38: message id of the place where the game was saved */
    f32 frame;      /* 0x78: of the suspend icon */

    void setLabel(s16 chapter_, const char* place_, int h, int m, int s);
    void setExample(int i);
    void read();
    /* the texts of a slot; fn_80198CC0 draws the rest of it */
    void drawSuspended();
    void drawCompleted();
    void drawTime(char* buf);
    void drawCardSuspended();
    void printCardChapter(char* id);
    void printCardTitle(char* id);
    void drawCardMode();
    void drawCardTime(char* buf);
};

inline void SaveSlot::setLabel(s16 chapter_, const char* place_, int h, int m, int s)
{
    flags |= 4;
    chapter = chapter_;
    strcpy(place, place_);
    hours = h;
    minutes = m;
    seconds = s;
    difficulty = 0;
    cleared = 0;
}

/* Fixed contents instead of a file, when the menu runs in mode 3 (fn_8019F85C with bit 0x10 of lbl_804CB700): slots 0, 3
   and 4 look used, the others empty. */
inline void SaveSlot::setExample(int i)
{
    memset(this, 0, 0x7C);
    kind = 0;
    flags = 1;
    idx = i;
    kind = 0;
    moveMode = 0;
    frame = 0.0f;
    alpha = 0xFF;
    flags = 1;
    switch (idx) {
    case 0:
        setLabel(2, "FM_CLEAR", 0, 0x37, 0x21);
        break;
    case 3:
        setLabel(5, "FM_BASES", 2, 0xD, 0x33);
        break;
    case 4:
        setLabel(4, "FM_CLEAR", 1, 0x2D, 5);
        break;
    }
}

#define OS_BUS_CLOCK (*(u32*)0x800000F8)

/* Info of save file `slot`, or 0 */
static inline SaveInfo* SaveInfo_File(int slot)
{
    if (!lbl_804CB938) {
        fn_80245C88(s_b1);
        __register_global_object(s_b1, fn_8019FAC8, s_c1);
        lbl_804CB938 = 1;
    }
    fn_8024B978(slot, s_b1, 0);
    fn_80246494();
    if (lbl_804CBFCC == 0) {
        return (SaveInfo*)(s_b1);
    }
    return 0;
}

/* Info of the game suspended in save file `slot`, or 0 */
static inline SaveInfo* SaveInfo_Suspended(int slot)
{
    if (!lbl_804CB939) {
        fn_80245C88(s_b2);
        __register_global_object(s_b2, fn_8019FAC8, s_c2);
        lbl_804CB939 = 1;
    }
    fn_8024BB8C(slot, s_b2, 0);
    fn_80246494();
    if (lbl_804CBFCC == 0) {
        return (SaveInfo*)(s_b2);
    }
    return 0;
}

static inline void SaveSlot_ReadCard(SaveSlot* e)
{
    void* p = fn_80106A6C(lbl_804CB778, e->idx);
    if (p == 0) {
        return;
    }
    if (fn_80105B88(p) == 0) {
        return;
    }
    e->flags |= 4;
    if (fn_80105BBC(p)) {
        e->flags |= 8;
    }
    e->chapter = *((u8*)p + 0x64);
    fn_80105DC0(p, &e->hours, &e->minutes, &e->seconds);
    if (e->hours >= 99) {
        e->hours = 99;
        e->minutes = 59;
        e->seconds = 59;
    }
    e->difficulty = *((u8*)p + 0x66);
    e->cleared = (u8)fn_80105F94(fn_80105DB8(p)) - 1;
    if (e->cleared < 0) {
        e->cleared = 0;
    }
    if (e->chapter == 0x20) {
        e->flags |= 0x10;
    }
}

/* Fills the slot from its file; the place strings are message ids. */
inline void SaveSlot::read()
{
    if (kind == 0) {
        SaveInfo* s = SaveInfo_File(idx);
        SaveInfo* s2 = SaveInfo_Suspended(idx);
        if (s == 0) {
            return;
        }
        flags |= 4;
        if (s2) {
            flags |= 8;
            s = s2;
        }
        chapter = s->chapter;
        switch (s->place) {
        case 3:
            flags |= 0x40;
            break;
        case 1:
            strcpy(place, "FM_BASES");
            break;
        case 2:
            if (s->flags & 8) {
                strcpy(place, "FM_SALLY_PART2");
            } else if (s->flags & 0x10) {
                strcpy(place, "FM_SALLY_PART3");
            } else if (s->flags & 0x20) {
                strcpy(place, "FM_SALLY_PART4");
            } else if (s->flags & 0x40) {
                switch (chapter) {
                case 0x32:
                    strcpy(place, "FM_PTSALLY");
                    break;
                case 0x34:
                    strcpy(place, "FM_PDSALLY");
                    break;
                case 0x33:
                default:
                    strcpy(place, "FM_PRESALLY");
                    break;
                }
            } else {
                strcpy(place, "FM_SALLY");
            }
            break;
        case 5:
            strcpy(place, "FM_PART2");
            break;
        case 6:
            strcpy(place, "FM_PART3");
            break;
        case 7:
            strcpy(place, "FM_PART4");
            break;
        case 9:
            if (chapter != 0x37) {
                chapter = (u8)fn_80067FE8(chapter);
                strcpy(place, "FM_CLEAR");
            } else {
                place[0] = 0;
            }
            break;
        case 8:
            if (s->flags & 8) {
                strcpy(place, "FM_PART2");
            } else if (s->flags & 0x10) {
                strcpy(place, "FM_PART3");
            } else if (s->flags & 0x20) {
                strcpy(place, "FM_PART4");
            } else {
                place[0] = 0;
            }
            break;
        default:
            place[0] = 0;
            break;
        }
        {
            u32 sec = s->time / (OS_BUS_CLOCK / 4);
            seconds = sec % 60;
            minutes = (sec / 60) % 60;
            hours = sec / 3600;
            if (hours > 99) {
                hours = 99;
                minutes = 59;
                seconds = 59;
            }
        }
        difficulty = s->difficulty;
        cleared = s->round - 1;
        if (s->flags & 4) {
            flags |= 0x10;
        }
    } else {
        SaveSlot_ReadCard(this);
    }
}

/* next to the icon of a suspended game */
inline void SaveSlot::drawSuspended()
{
    const char* s;
    fn_801BCA94();
    fn_800800D4(5);
    if (difficulty == 2) {
        s = fn_800D0864("FM_INTR");
    } else {
        s = fn_800D0864("FM_INTR_N");
    }
    {
        int w = fn_800CA3DC(s, -1, 1.0f);
        f32 fx = x + 0x1cd - w / 2;
        fn_80080330(fx, y + 0x18);
    }
    fn_800804D4(0xa4, 0x39, 0x39, 0xff);
    fn_80080C24(fn_800D0864(s));
    fn_80080308();
}

/* instead of the chapter's name */
inline void SaveSlot::drawCompleted()
{
    fn_800CB278(x + 0xcc, y + 4, 1, fn_800D0864("FM_COMPLETE"));
}

/* play time (with wide colons) and playthroughs */
inline void SaveSlot::drawTime(char* buf)
{
    fn_80290DDC(buf, "%02d\x81\x46%02d\x81\x46%02d", hours, minutes, seconds);
    fn_800CB278(x + 0xa0, y + 0x18, 1, fn_800D0864(buf));
    fn_80290DDC(buf, "%d", cleared);
    fn_800CB278(x + 0x16b, y + 0x18, 1, fn_800D0864(buf));
}

/* next to that icon, for a file of Path of Radiance */
inline void SaveSlot::drawCardSuspended()
{
    fn_801BCA94();
    fn_800800D4(5);
    {
        int w = fn_800CA3DC(fn_800D0864("FM_INTR"), -1, 1.0f);
        f32 fx = x + 0x1db - w / 2;
        fn_80080330(fx, y + 0x18);
    }
    fn_800804D4(0xa4, 0x39, 0x39, 0xff);
    fn_80080C24(fn_800D0864("FM_INTR"));
    fn_80080308();
}

/* message ids of the chapter's number and title */
inline void SaveSlot::printCardChapter(char* id) { fn_80290DDC(id, "FM_FE8_C%02d", chapter); }
inline void SaveSlot::printCardTitle(char* id) { fn_80290DDC(id, "FM_FE8_C%02d_NAME", chapter); }

/* (own inline call: the copies of the colours take their stack slots in the order of the calls) */
static inline void SaveSlot_TextColor(int col) { fn_80080508(*(GXColor*)fn_800CD204(col)); }

/* the difficulty */
inline void SaveSlot::drawCardMode()
{
    switch (difficulty) {
    case 3:
        SaveSlot_TextColor(4);
        fn_80080C24(fn_800D0864("FM_FE8_MODE_NORMAL"));
        break;
    case 0:
        SaveSlot_TextColor(7);
        fn_80080C24(fn_800D0864("FM_FE8_MODE_HARD"));
        break;
    case 1:
        SaveSlot_TextColor(3);
        fn_80080C24(fn_800D0864("FM_FE8_MODE_MANIAC"));
        break;
    case 2:
    default:
        break;
    }
}

inline void SaveSlot::drawCardTime(char* buf)
{
    fn_80290DDC(buf, "%02d\x81\x46%02d\x81\x46%02d", hours, minutes, seconds);
    fn_800CB278(x + 0x18b, y + 4, 1, fn_800D0864(buf));
    fn_80290DDC(buf, "%d", cleared);
    fn_800CB278(x + 0x18b, y + 0x18, 1, fn_800D0864(buf));
}

/* The window where the difficulty is chosen, and its cursor: 0x28 bytes */
struct RankWindow {
    s16 flags;    /* 0x00: 1 shown */
    s16 state;    /* 0x02: 1 opens, 2 fades in, 3 open, 4 fades out, 5 closes */
    s16 left;     /* 0x04: frames left of the fade (of 5) */
    s16 x, y;     /* 0x06 */
    s16 curX, curY; /* 0x0A: the cursor */
    u8 pade[0x1a - 0xe];
    s16 sel;      /* 0x1A: normal, hard, maniac */
    f32 scale;    /* 0x1C: 0 to 1 while it opens */
    void* arrow[2]; /* 0x20: the arrows at both sides of the cursor */

    const char* titleId();
};

inline const char* RankWindow::titleId() { return "FM_Q_SELECT_RANK"; }

/* Message ids of the difficulties and of what is said about each. ("FM_HARD", 8 bytes, is .sdata2: fn_801945C0.cpp has
   it at its place.) */
struct RankTexts {
    const char* id[3];
};
#pragma push
#pragma readonly_strings on
extern "C" { extern const char lbl_804CE8E0[8]; }
static const RankTexts sRankNames = { { "FM_NORMAL", lbl_804CE8E0, "FM_MANIAC" } };
static const RankTexts sRankHelp = { { "FM_NORMAL_EX", "FM_HARD_EX", "FM_MANIAC_EX" } };
#pragma pop

struct EffectNode {
    u8 pad[8];
    s16 layer;  /* 0x08 */
    u8 padA[0x18 - 0xA];
    u32 flags;  /* 0x18 */
};

struct Effect {
    u8 pad[0x30];
    EffectNode* node; /* 0x30 */
};

extern "C" {
extern Effect* fn_800E3C04(const char* name, void* archive);
extern void fn_800E4AD4(Effect* m, f32 v);
}

/* A marker beside the chosen entry (0x1C bytes): kind 0 is an effect, kind 1 the hand */
struct MenuMarker {
    s16 flags;    /* 0x00: 1 shown */
    s16 kind;     /* 0x02 */
    s16 idx;      /* 0x04 */
    s16 x, y;     /* 0x06 */
    s16 fromX, fromY; /* 0x0A */
    s16 toX, toY; /* 0x0E */
    s16 t;        /* 0x12: frames left of the move */
    s16 dur;      /* 0x14 */
    u8 pad16[2];
    Effect* effect; /* 0x18 */

    void init(int idx_, s16 kind_);
};

inline void MenuMarker::init(int idx_, s16 kind_)
{
    flags = 1;
    kind = kind_;
    idx = idx_;
    if (!kind && effect == NULL) {
        effect = fn_800E3C04("EID_DRAGONBALL", NULL);
        effect->node->layer = 0x71;
        fn_800E4AD4(effect, 0.1f);
        effect->node->flags |= 0x1004;
    }
    y = fromY = toY = -1000;
    x = fromX = toX = -1000;
    t = 0;
    dur = 0;
}

/* Memory streams. Their class tables, lbl_80380940 and lbl_80380928, belong to rJ_800799AC/fn_800799AC.cpp. A class with a
 * table in the DOL is defined once for the whole unit: in the merged source each file has a namespace of its own, and a
 * class of its own would refer to a table that nothing defines. fn_801959A0.symbols.json ties the compiler's names of the
 * tables to the labels. */
extern "C" void fn_80078E24(void*); /* free */

class MemStream {
public:
    void* base;
    void* cur;
    int size;
    u8 owned; /* the destructor frees the buffer */
    virtual void v08();
    MemStream() { owned = 0; }
    ~MemStream()
    {
        if (owned) {
            fn_80078E24(base);
            base = 0;
            owned = 0;
        }
    }
};

class MemWriter : public MemStream {
public:
    int x14;
    virtual void v08();
    MemWriter(void* b, int n)
    {
        owned = 0;
        base = b;
        cur = b;
        size = n;
        x14 = 0;
    }
    ~MemWriter() {}
};

/* What fn_8026C1C8 fills with the data of a Path of Radiance file. The only virtual function of the original is the
 * destructor, fn_8019FD1C (fn_8019F5E8.cpp). Its slot is declared here as an inline function without a body: the compiler
 * then makes the class table (lbl_80388858) where the class is used, behind the scripts of the menu, and the destructor
 * itself can still be inlined. */
class CardData {
public:
    MemWriter buf;
    virtual inline void destroy(int del); /* the slot of the destructor */
    CardData(void* b, int n) : buf(b, n) {}
    ~CardData() {}
};

#if !TARGET_PC
/* The string pool of the functions (lbl_8036C5E8), in the order in which the functions of the original file first use the
 * strings. This is scaffolding, not game code: it gives each per-function file the original offsets into the pool.
 * Nothing calls it, so the linker drops it. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void SaveMenuStrings(const char** p)
{
    /* fn_80194840 */
    p[0] = "FM_SELECT";
    p[1] = "FM_DECIDE";
    p[2] = "FM_CANCEL";
    p[3] = "FM_CHECK";
    p[4] = "FM_REMAIN";
    p[5] = "FM_SUSPEND";
    p[6] = "FM_WIIMENU";
    p[7] = "%s%s  %s%s  %s%s";
    p[8] = "%s%s  %s%s";
    /* fn_80194D58 */
    p[9] = "SFX_SYS_MISS1";
    p[10] = "SFX_SYS_SELECT1";
    p[11] = "SFX_SYS_CANCEL1";
    p[12] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    /* fn_801959A0 */
    p[13] = "FM_Q_INHERIT";
    p[14] = "FM_Q_INHERIT2";
    p[15] = "FM_EXP_INHERIT";
    p[16] = "FM_ERR_COMPLETE_ZERO";
    p[17] = "FM_Q_SURE_INHERIT";
    p[18] = "FM_Q_SURE_INHERIT_SUSPEND";
    p[19] = "FE8Data.bin";
    p[20] = "FM_ERR_INHERIT";
    p[21] = "FM_ERR_WRONG";
    p[22] = "FM_ERR_N8192";
    p[23] = "FM_ERR_BROKEN";
    p[24] = "FM_ERR_IO";
    p[25] = "FM_ERR_NOCARD";
    p[26] = "FM_ERR_NOFILE_FE8";
    /* fn_8019AEA8 */
    p[27] = "FM_ERR_CORRUPT";
    p[28] = "FM_ERR_ECC_CRIT";
    p[29] = "FM_Q_FEFILE_CREATE";
    p[30] = "FM_CREATING";
    p[31] = "FM_CREATE_END";
    p[32] = "FM_ERR_CREATE";
    p[33] = "FM_ERR_OVER_DATASIZE";
    p[34] = "FM_ERR_OVER_FILENUM";
    p[35] = "FM_Q_START_NO_SAVE";
    p[36] = "FM_EXP_START";
    p[37] = "FM_INTR_DELETING";
    p[38] = "SFX_SYS_SAVE_ERROR1";
    p[39] = "FM_ERR_SELETE_INTR";
    p[40] = "FM_SAVING";
    p[41] = "SFX_SYS_SAVE_OK1";
    p[42] = "FM_ERR_SAVE";
    p[43] = "FM_ERR_START";
    p[44] = "FM_EXP_LOAD";
    p[45] = "FM_Q_SURE_INTR_DELETE";
    p[46] = "FM_ERR_DELETE_INTR";
    p[47] = "FM_ERR_LOAD";
    p[48] = "FM_EXP_INTR";
    p[49] = "FM_INTRING";
    p[50] = "FM_ERR_CONTINUE";
    p[51] = "FM_EXP_SAVE";
    p[52] = "FM_SAVE_COMP";
    p[53] = "FM_Q_SURE_SAVE";
    p[54] = "FM_Q_END_SAVE_COMP";
    p[55] = "FM_EXP_COPY_SRC";
    p[56] = "FM_EXP_COPY_DST";
    p[57] = "FM_ERR_COPY";
    p[58] = "FM_EXP_DELETE";
    p[59] = "FM_Q_SURE_DELETE";
    p[60] = "FM_DELETING";
    p[61] = "SFX_SYS_SAVE_DELETE1";
    p[62] = "FM_ERR_DELETE";
    /* fn_8019F534 */
    p[63] = "window/filemenu/filemenu";
    p[64] = ".cms";
    p[65] = "";
}
#pragma pop
#endif

#endif
