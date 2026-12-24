#ifndef RS_8023FD30_SAVEJOB_H
#define RS_8023FD30_SAVEJOB_H
#include "game/rS_8023FD30/types.h"

/* State of the save worker, the file statics of the original TU (0x80242920..0x8024CCF8): the two
   blocks of the save file kept in memory, the worker thread with its stack, and its argument.
   Included by the per-function files that work on the whole objects or address them off the pool
   base; the others declare the labels they need as extern. docs/formats/save.md describes both
   blocks. */

/* Bit set with virtual save (slot +8) and load (+0xC); each writes or reads N / 8 raw bytes. */
template <int N> struct BitSet {
    const void* vt;
    u32 w[N / 32];
    void Clear() {
        for (int i = 0; i < N / 32; i++) {
            w[i] = 0;
        }
    }
};

struct Pair { s16 a, b; };

/* One finished playthrough. */
struct ClearRecord {
    u64 id;
    s8 difficulty;             /* +0x08: -1 = empty record */
    u8 number;
    u16 xA;
    u32 turns;
    u64 seconds;
    void Clear();              /* fn_8024CCAC: difficulty = -1 */
};

struct SysExtra {              /* 0x48 bytes */
    BitSet<128> x00;
    BitSet<64> x14;
    BitSet<64> x20;
    BitSet<64> x2C;
    s16 x38, x3A, x3C;
    Pair x3E, x42;
    s16 x46;

    void ClearX3E();
    void ClearX42();
    void ClearSets() {
        x00.Clear();
        x14.Clear();
        x20.Clear();
        x2C.Clear();
        x38 = -1;
        x3A = -1;
        x3C = -1;
    }
    /* Clear() as fn_80244D90 and the static initialiser have it. The inline level more around the
       first position only orders the stack slots of the two temporaries (the first one lower). */
    void ClearX3EDeeper() { ClearX3E(); }
    void Clear() {
        ClearSets();
        ClearX3EDeeper();
        ClearX42();
        x46 = -1;
    }
    /* The same with the two slots swapped, as in the functions that inline fn_80244D90. (The
       original probably expanded that function completely before inlining it: a call to one shared
       body gives them this code except for the two slots.) */
    void ClearMirrored() {
        ClearSets();
        ClearX3E();
        ClearX42();
        x46 = -1;
    }
};

/* The five functions that reset the system block inline these and share the two initializers (.sdata2
   lbl_804D0018 and lbl_804D001C), so each has one definition. They stand after the class for the order
   of the two: it does not depend on the calls, and with both bodies inside the class the second one's
   comes first. */
inline void SysExtra::ClearX3E() { Pair none = {-1, -1}; x3E = none; }
inline void SysExtra::ClearX42() { Pair none = {-1, -1}; x42 = none; }

/* The named flags fn_801E74CC registers. */
struct FlagTable {
    const char* names[0x300];
    u32 hashes[0x300];
    u8 bits[0x60];
    void Clear() {
        for (int i = 0; i < 0x300; i++) {
            names[i] = 0;
            hashes[i] = 0;
        }
        for (int i = 0; i < 0x60; i++) {
            bits[i] = 0;
        }
    }
};

struct SysData {               /* 0x1BD0 bytes, magic FE10ASYS */
    u64 magic;
    u32 date;
    u32 revision;
    s64 created;
    u32 crc;
    BitSet<64> x1C;
    BitSet<128> x28;
    FlagTable flags;           /* +0x003C */
    BitSet<128> x189C;
    SysExtra extra;            /* +0x18B0 */
    ClearRecord records[30];   /* +0x18F8 */
    u8 x1BC8;
    s8 lastSlot;
    u16 x1BCA;
    u32 bannerCrc;

    /* What Clear() (fn_80244D90) resets before `extra`. */
    void ClearStart() {
        magic = 0xFFFFFFFFFFFFFFFFULL;
        date = -1;
        revision = -1;
        created = 0;
        x1C.Clear();
        x28.Clear();
        flags.Clear();
        x189C.Clear();
    }
};

struct SlotHeader {            /* 0x1070 bytes, magic FE10ADAT */
    u64 magic;
    u32 date;
    u32 revision;
    s64 id;
    u32 crc;
    s32 saveCount;
    s64 saved;
    s64 played;
    u8 slot;
    u8 suspended;
    s8 suspendSlot;            /* +0x32 */
    u8 x33, x34, difficulty, chapter, x37;
    u16 turn, x3A;
    BitSet<32> x3C;
    u8 options[0x2C];          /* +0x44 */
    u8 transfer[0x1000];       /* +0x70: Path of Radiance data */

    /* Clear() (fn_80245DC4) without its last step, filling `transfer` with 0xFF. */
    void ClearStart() {
        magic = 0xFFFFFFFFFFFFFFFFULL;
        date = -1;
        revision = -1;
        id = 0;
        suspendSlot = -1;
        x3C.Clear();
    }
};

/* std::mem_fun_ref and std::for_each */
struct ClearRecordFn {
    void (ClearRecord::*fn)();
    ClearRecordFn(void (ClearRecord::*f)()) { fn = f; }
    void operator()(ClearRecord& r) { (r.*fn)(); }
};
static inline void ForEach(ClearRecord* first, ClearRecord* last, ClearRecordFn f) {
    for (; first != last; first++) {
        f(*first);
    }
}

/* Argument of a save job; which fields count depends on the job. */
struct JobArg {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
    s32 d;
    s32 e;
    s32 f;
};

/* What the compiler allocates for each global object with a destructor. */
struct DtorRecord { void* next; void* dtor; void* obj; };

/* The block at lbl_80427810 ("...bss.0" of every file including this header), in the original's
   order. The objects that start at a symbols.txt label carry it as their name, because the other
   files of the unit declare it extern; they sit in a namespace because the C files declare them
   with other types at global scope. force_active: MWLD drops unreferenced statics, which would
   move the rest. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
extern DtorRecord lbl_80427810;
extern SysData lbl_80427820;
extern SlotHeader lbl_80429400;
extern u8 lbl_8042A470[0x4328];
}
#define sSysDataRecord lbl_80427810
#define sSysData lbl_80427820
#define sSlotHeaderRecord (*(DtorRecord*)((u8*)&lbl_80427820 + 0x1BD0))
#define sSlotHeader lbl_80429400
#define sThread lbl_8042A470
#define sStack (lbl_8042A470 + 0x318)
#define sArg (*(JobArg*)(lbl_8042A470 + 0x4318))
#else
#pragma push
#pragma force_active on
static DtorRecord sSysDataRecord;      /* +0x0000 lbl_80427810 */
namespace savejob_bss {
extern "C" {
SysData lbl_80427820;                  /* +0x0010 */
}
}
static DtorRecord sSlotHeaderRecord;   /* +0x1BE0 */
namespace savejob_bss {
extern "C" {
SlotHeader lbl_80429400;               /* +0x1BF0 */
u8 lbl_8042A470[0x318];                /* +0x2C60 OSThread */
}
}
static u8 sStack[0x4000];              /* +0x2F78 its stack */
static JobArg sArg;                    /* +0x6F78 its argument */
#pragma pop
#define sSysData savejob_bss::lbl_80427820
#define sSlotHeader savejob_bss::lbl_80429400
#define sThread savejob_bss::lbl_8042A470
#endif

#endif
