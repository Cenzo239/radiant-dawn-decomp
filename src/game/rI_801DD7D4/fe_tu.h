#ifndef RI_FE_TU_H
#define RI_FE_TU_H
/* Archive/file entry manager: what the files of one original translation unit share
   (0x802383F4..0x8023FC40; its last function, fn_8023FC24, is the static initialiser). The unit's
   variables are defined here once, at their original place and under their symbols.txt labels, so
   every file sees the whole blocks and the merged unit has them only once. Names are guesses.

   It has to be the first #include of each .cpp file of the unit: `#pragma ipa file` (the -ipa file
   option) is only accepted before the first declaration. The original unit was built that way:
   fn_802384F0 and fn_80238FB8 come out right only with it, and the other functions agree with it. */
#if TARGET_PC
#include "game/rI_801DD7D4/fn_fe.h"
extern "C" { extern u8 lbl_80390C58[]; extern char lbl_80390C64[]; }
#else
#pragma ipa file
#include "game/rI_801DD7D4/fn_thp.h"
#include "game/rI_801DD7D4/vobj.h"

/* one archive or file (0xA8 bytes, from the unit heap lbl_804CBF94) */
struct FE {
    void* vt;
    int a4;                /* 0x04, nw4r list link */
    int a8;
    char name[0x3F];       /* 0x0C, normalised path */
    s8 a4b;                /* heap */
    u32 hash;
    volatile u32 flags;    /* 0x50 */
    u16 rc;                /* reference count */
    s8 a56;                /* read priority */
    u8 p57;
    u32 a58;               /* time of the last use, in seconds */
    FE* parent;            /* 0x5C, the archive it was unpacked from */
    u32 data;
    u32 size;
    u32 pos;
    u8 task[0x98 - 0x6C];  /* 0x6C, DVDFileInfo; its userData is a98 */
    FE* a98;
};

/* .bss 0x80425478..0x80427810. The objects without a label of their own in symbols.txt are static;
   force_export keeps them in a file that doesn't use them (IPA drops unused statics). */
extern "C" {
u8 lbl_80425478[0xC];      /* sA: entries whose data is in MEM1 (nw4r::ut::List) */
__declspec(force_export) static u8 sB[0xC];           /* +0x0C entries whose data is in MEM2 */
u8 lbl_80425490[0xC];      /* sPad: the open archives */
u8 lbl_8042549C[0x1C];     /* sLock: the lock of the lists */
u8 lbl_804254B8[0x20];     /* sQ1: message queue to the loader thread */
u8 lbl_804254D8[0x20];     /* sQ2: queue of the free messages */
__declspec(force_export) static u8 sThread[0x318];    /* +0x80 the loader thread */
__declspec(force_export) static u8 sStack[0x2000];    /* +0x398 its stack */
}

/* .sbss 0x804CBF90..0x804CBFA8 */
extern "C" {
void* lbl_804CBF90;        /* MEM2 expanded heap */
void* lbl_804CBF94;        /* unit heap of the entries */
u8 lbl_804CBF98;           /* the loader thread is running */
void* lbl_804CBF9C;        /* 0x100 messages of 0xC bytes */
void* lbl_804CBFA0;        /* buffer of sQ1 */
void* lbl_804CBFA4;        /* buffer of sQ2 */
}

/* .sdata 0x804CAA98..0x804CAAB0; the two literals of fn_8023BB70 and the file name defined in
   fn_8023CD24.cpp follow these */
extern "C" {
u32 lbl_804CAA98 = 0x10000; /* largest read */
s8 lbl_804CAA9C = -1;       /* current heap */
}

/* .data 0x80390C58..0x80390C90: the entry's vtable (its destructor only) and the assertion text of
   nw4r's list accessor. The destructor is declared in a namespace because fn_8023DC38.cpp defines
   it with its types. */
namespace fe_tu { extern "C" { void fn_8023DC38(); } }
extern "C" {
void* lbl_80390C58[3] = { 0, 0, (void*)fe_tu::fn_8023DC38 };
char lbl_80390C64[0x25] = "NW4R:Pointer must not be NULL (list)";
}

#define sA lbl_80425478
#define sPad lbl_80425490
#define sLock lbl_8042549C
#define sQ1 lbl_804254B8
#define sQ2 lbl_804254D8
#endif
#endif
