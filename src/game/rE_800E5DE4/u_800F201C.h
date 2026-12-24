#ifndef RE_U_800F201C_H
#define RE_U_800F201C_H

#include "game/rE_800E5DE4/types.h"

/* The string pool and the variables of the map unit file (0x800F201C..0x800FC270), defined once for its per-function
 * files. The file looks after the models of the units on the map and draws what belongs to them: shadows, markers,
 * status icons, HP bars and the marks they leave on the ground. Its constants are in mapro.h and mapro_def.h.
 * C and C++ files share this header. It defines data: only files whose functions are all in that link unit may
 * include it. */

/* The strings of the file, which the compiler pools into one object (lbl_80367BA4). */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Not game code (dead-stripped at link time): the strings in their original order, so that each one has its original
 * offset in every file that includes this header. */
#pragma push
#pragma force_active off
#ifdef __cplusplus
extern "C"
#endif
void fe10_pool_order_800F201C(const char** p) {
    *p++ = "zmap/common.tpl"; /* fn_800F35AC: textures of shadow, marker and marks */
    *p++ = "";                /* fn_800F416C: a unit without a name for its animation data */
    *p++ = "AID_DUMMY";       /* fn_800F43F0: animation data for a unit that has none */
    /* fn_800F5090: joints of the weapons a model carries, by weapon type */
    *p++ = "sw";
    *p++ = "sp";
    *p++ = "ja";
    *p++ = "ax";
    *p++ = "ha";
    *p++ = "bw";
    *p++ = "ar";
    *p++ = "rd";
    *p++ = "bg";
    *p++ = "ex";
    *p++ = "long";
    *p++ = "short";
    /* fn_800F634C: materials that get their own draw callbacks */
    *p++ = "m_haze";
    *p++ = "m_haze1";
    *p++ = "m_haze2";
    *p++ = "m_light1";
    /* fn_800F6AEC and fn_800FBDF0: motions in the name table, and the joint fn_800F7790 takes as position */
    *p++ = "\x8D\x5C\x82\xA6"; /* ready to fight */
    *p++ = "\x8E\x80\x96\x53"; /* death */
    *p++ = "root";
}
#pragma pop
#endif

/* A mark on the ground (fn_800FB904 makes one, fn_800FB824 takes it away after 180 frames, fn_800FB398 draws it) */
typedef struct Mark {
    struct Mark* next; /* 0x0 */
    struct Mark* prev; /* 0x4 */
    u8 age;            /* 0x8: frames */
    u8 pad9;
    s16 angle;         /* 0xA: degrees */
    s16 x;             /* 0xC: position on the map (fn_8001E094) */
    s16 y;             /* 0xE */
} Mark;

#ifdef __cplusplus
extern "C" {
extern void* fn_80078CCC(u32 size, const char* name, int heap);
extern void DCFlushRange(void*, u32);
}
#endif

/* The marks: an array of them, the stack of the free ones and the list of those in use. The literals of the methods
 * are the empty names at 0x804CA4B4..0x804CA4C0 (.sdata, one for each allocation, the last one first). */
typedef struct MarkList {
    Mark* pool;  /* 0x00 */
    Mark** free; /* 0x04: n entries and a NULL */
    Mark** top;  /* 0x08: next free one */
    Mark* head;  /* 0x0C: oldest mark in use */
    Mark* tail;  /* 0x10 */
    int count;   /* 0x14: in use */
    int n;       /* 0x18: in all */
#ifdef __cplusplus
    MarkList() {
        pool = 0;
        free = 0;
        top = 0;
        count = 0;
        head = 0;
        tail = 0;
    }
    void Reset() {
        int i;
        count = 0;
        for (i = 0; i < n; i++) {
            Mark* m = &pool[i];
            m->next = 0;
            m->prev = 0;
            free[i] = &pool[i];
        }
        top = free;
        free[n] = 0;
        head = 0;
        tail = 0;
    }
    void Create(int num) {
        n = num;
        pool = (Mark*)fn_80078CCC(num * sizeof(Mark), "", 0);
        free = (Mark**)fn_80078CCC((num + 1) * sizeof(Mark*), "", 0);
        DCFlushRange(pool, num * sizeof(Mark));
        DCFlushRange(free, (num + 1) * sizeof(Mark*));
        Reset();
    }
#if TARGET_PC
    static void* operator new(__SIZE_TYPE__ size) { return fn_80078CCC(size, "", 0); }
#else
    static void* operator new(unsigned long size) { return fn_80078CCC(size, "", 0); }
#endif
#endif
} MarkList;

extern const char lbl_80367A58[]; /* "etc/dummy.tpl", mapro_def.h */

typedef struct Rgb {
    u8 r, g, b;
} Rgb;

#if !TARGET_PC /* the port takes the data objects from the dtk split */

char* lbl_804CA4A8 = (char*)lbl_80367A58; /* texture for a unit whose own is missing */
u8 lbl_804CA4AC = 100;                    /* size of the models in percent (the debug menu changes it) */
Rgb lbl_804CA4B0 = {0xFF, 0xFF, 0xFF};    /* colour of the marks */

void* lbl_804CB730;     /* zmap/common.tpl */
void* lbl_804CB734;     /* 0x260 x 0x1C0 copy of the screen (fn_800F3984) */
void* lbl_804CB738;     /* 0x98 x 0x70 texture: fn_800F8430 draws it, fn_800F8810 makes a texture object of it */
u8 lbl_804CB73C;        /* draw the markers under the units (fn_800FAD48) */
u8 lbl_804CB73D;        /* draw the status icons (fn_800F8880) */
u8 lbl_804CB73E;        /* draw the HP bars (fn_800F8C2C) */
u8 lbl_804CB73F;        /* draw the units into lbl_804CB738 (fn_800F8430) */
u8 lbl_804CB740;        /* draw units outside the screen too (fn_800F7890) */
u8 lbl_804CB741;        /* alpha of the icons and HP bars */
s8 lbl_804CB742;        /* change of that alpha in a frame (fn_800F9890) */
u8 lbl_804CB743;        /* how fn_800F3984 puts the copy of the screen back: argument and colour of fn_8017659C */
GXColor lbl_804CB744;
MarkList* lbl_804CB748;

Vec lbl_803E8FD8;       /* corners of the part of the screen the units take up: upper left (z not used) */
Vec lbl_803E8FE4;       /* lower right */

#else

extern char* lbl_804CA4A8;
extern u8 lbl_804CA4AC;
extern Rgb lbl_804CA4B0;
extern void *lbl_804CB730, *lbl_804CB734, *lbl_804CB738;
extern u8 lbl_804CB73C, lbl_804CB73D, lbl_804CB73E, lbl_804CB73F, lbl_804CB740, lbl_804CB741;
extern s8 lbl_804CB742;
extern u8 lbl_804CB743;
extern GXColor lbl_804CB744;
extern MarkList* lbl_804CB748;
extern Vec lbl_803E8FD8, lbl_803E8FE4;

#endif

#endif
