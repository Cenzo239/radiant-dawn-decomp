/* GAnim types and externs shared by fn_8000BD3C.c and fn_8000BC20.c (one link unit: defined once). */
#ifndef GAME_RA_GANIM_H
#define GAME_RA_GANIM_H
#include "game/rA_800068A0/types.h"

/* GAnim.c: resource acquire/release wrappers (fn_8023F1A4 = resource get,
 * fn_8023F1A8 = release, fn_8023F7B8/fn_8023F7EC = get/set resource flags;
 * flag 0x400000 marks the data as already relocated by fn_8000BC20). */

typedef struct GAnim GAnim;

typedef struct GChunk {
    u32 type;
    void* data;
    struct GChunk* next;
} GChunk;

typedef struct GEvent {
    s32 frame;
    u8 x4[0xC];
} GEvent;


typedef struct GLayer {
    struct GActor* actor;
    GAnim* anim;
    GEvent* cur;
    u8 idx;
    u8 pad[3];
} GLayer;

typedef struct GActor {
    u8 x0[0x74];
    struct GActor* child;
} GActor;

struct GAnim {
    GChunk* chunks;     /* 0x00 */
    void* x4;
    u8 nChunks;         /* 0x08 */
    u8 x9[3];
    u32 flags;          /* 0x0C */
    u8 x10[0xC];
    s32 nEvents;        /* 0x1C */
    GEvent* events;     /* 0x20 */
    void* x24;
    void* x28;
    void* x2C;
};

extern GAnim* fn_8023F1A4(void* res, u32 x);
#if TARGET_PC
extern FE10_PROTO void fn_8023F1A8(unsigned int);
#else
extern void fn_8023F1A8(void* res);
#endif
extern u32 fn_8023F7B8(void* res);
extern void fn_8023F7EC(void* res, u32 flags);
extern void fn_8000BC20(GAnim* an); /* GAnim_Relocate, see wip/ */
extern GAnim* fn_80007F10(GActor* a);
extern char lbl_80360B08[];
extern void fn_8001E008(const char* file, int line, const char* msg);

#endif
