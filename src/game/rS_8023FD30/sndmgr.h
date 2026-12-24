#ifndef RS_8023FD30_SNDMGR_H
#define RS_8023FD30_SNDMGR_H
#include "game/rS_8023FD30/types.h"
#include "game/rS_8023FD30/sndlit.h"
#include "game/rS_8023FD30/sndclass.h"
#include "game/rS_8023FD30/sndvar.h"
#include "game/rS_8023FD30/snd_archive_player.h"

/* The sound manager's state, written as the file statics the original seems to have used.
   CodeWarrior pools statics of one file behind a shared base register, which is what the
   `addi rN, rBase, 0x0` in the original comes from. sMutex is at lbl_8042E798. */
/* The two locks: classes with virtual functions (vtable pointer at +0, OSMutex at +4). The
   original constructs them in the unit's __sinit (fn_8025EBF0, hand-written). So that the block
   needs no compiler-made constructor, the storage is a POD (SndLockRaw) and sMutex/sCmdMutex
   name it through the class type, which keeps the virtual calls as the original makes them. */
struct SndLockRaw {
    void* vt;
    u8 mutex[0x18];        /* OSMutex */
};

class SndLockable {
public:
    virtual void lock();   /* +0x08 */
    virtual void v0C();
    virtual void unlock(); /* +0x10 */
    u8 mutex[0x18];
};

class SndPlayer {
public:
    virtual void destroy(int); /* +0x08 */
    virtual void v0C();
    virtual int isActive();    /* +0x10 */
    virtual void v14();
    virtual int isReady();     /* +0x18 */
    virtual void v1C();
    virtual void v20();
    virtual void stop(s32);    /* +0x24 */
    virtual void setA(s32);    /* +0x28 */
    virtual void setB(s32);    /* +0x2C */
    virtual void v30();
    virtual int canSetB();     /* +0x34 */
    u8 pad04[8];
    const char** name;         /* +0x0C */
};

struct SndFader {
    s32 t;
    s32 frames;
    f32 cur;
    f32 from;
    f32 to;
};

/* A queued command for the sound thread. */
struct SndCmd {
    u8 type;
    s8 busy;
    s8 cancel;
    u8 pad03;
    s32 result;
    u32 id;
    u32 arg;
};

class SndCmdLock {
public:
    virtual void lock();
    virtual void v0C();
    virtual void unlock();
    u8 mutex[0x18];
};

/* nw4r::snd::SoundHeap (0x2C bytes) with the inline members fn_8024CCF8 uses. The block below
   holds an object of the class, not its bytes: from a u8 array and a cast the compiler hoists
   &mMutex and &mFrameHeap out of that function's loop; from the object it hoists only &sHeap and
   forms the member addresses at each use, like the original. */
struct SndOSMutex {
    u8 pad[0x18];
};
struct SndFrameHeap {
    u8 pad[0x10];
};
struct SndHeap;
extern "C" {
void fn_8031DD44(SndOSMutex* mutex);        /* OSLockMutex */
void fn_8031DE20(SndOSMutex* mutex);        /* OSUnlockMutex */
int fn_802A5ED8(const SndFrameHeap* heap);  /* FrameHeap::GetCurrentLevel */
int fn_802B17BC(SndHeap* heap);             /* SoundHeap::SaveState */
void fn_802B1810(SndHeap* heap, s32 level); /* SoundHeap::LoadState */
}
/* nw4r::ut::detail::AutoLock<OSMutex> */
struct SndMutexLock {
    SndOSMutex& mLock;
    SndMutexLock(SndOSMutex& lock) : mLock(lock) { fn_8031DD44(&mLock); }
    ~SndMutexLock() { fn_8031DE20(&mLock); }
};
struct SndHeap {
    void* vt;
    SndOSMutex mMutex;        /* +0x04 */
    SndFrameHeap mFrameHeap;  /* +0x1C */

    int GetCurrentLevel() {
        SndMutexLock lock(mMutex);
        return fn_802A5ED8(&mFrameHeap);
    }
    int SaveState() { return fn_802B17BC(this); }
    void LoadState(s32 level) { fn_802B1810(this, level); }
};

/* The block at lbl_8042E798 ("...bss.0" of every file including this header), in the
   original's order. The sChain... arrays are the compiler's destructor-chain records that
   fn_8025EBF0 (__sinit) registers; the byte arrays stand for library objects whose classes are
   not declared here.
   The objects that start at a symbols.txt label are global and carry that label as their name,
   so that a generated TU that also holds the files declaring them `extern` (audio.h, the
   pools/faders of fn_8024F3FC.cpp, fn_8025095C.cpp, ...) defines each label once. MWCC pools
   globals and statics of one section alike (same code as all statics). The TU holds fn_8024CCF8
   (the thread fn_8024CF54 starts) too. lbl_8042E798 sits in a namespace because audio.h
   declares it with its class type at global scope (MWCC accepts the other declaration there).
   force_active: the whole block must stay in the object (MWLD keeps every symbol of an
   object's .bss once code references "...bss.0", and drops unreferenced statics otherwise; the
   statics only asm functions use would be dropped and shift the rest). */
#pragma push
#pragma force_active on
namespace sndmgr_bss {
extern "C" {
SndLockRaw lbl_8042E798;            /* +0x000 sMutexRaw */
}
}
#define sMutexRaw sndmgr_bss::lbl_8042E798
static u32 sChain01C[3];            /* +0x01C */
static SndHeap sHeap;               /* +0x028 */
static u32 sChain054[3];            /* +0x054 */
static u8 sMember60[0x88 - 0x60];   /* +0x060 passed to fn_802AB9E4 */
static u32 sChain088[4];            /* +0x088 */
extern "C" {
u8 lbl_8042E830[0xF0 - 0x98];       /* +0x098 sPad098 */
}
#define sPad098 lbl_8042E830
static u32 sChain0F0[3];            /* +0x0F0 */
extern "C" {
u8 lbl_8042E894[0x288 - 0xFC];      /* +0x0FC sGroups; size not 8-divisible or it aligns to 8 */
}
#define sGroups lbl_8042E894
static u32 sChain288[3];            /* +0x288 */
/* +0x294 sEffect, the archive player. fn_8025EBF0 is the block's static initialiser, written by hand; the two
   pragmas keep the compiler from making one for this object, and the destructor record that goes with it. */
#if TARGET_PC
static u8 sEffectRaw[0x380 - 0x294];
#define sEffect (*(SndArchivePlayer*)sEffectRaw)
#else
#pragma suppress_init_code on
#pragma no_static_dtors on
static SndArchivePlayer sEffect;
#pragma no_static_dtors reset
#pragma suppress_init_code reset
#endif
static u32 sChain380[3];            /* +0x380 */
extern "C" {
u8 lbl_8042EB24[0x518 - 0x38C];     /* +0x38C sEffA */
}
#define sEffA lbl_8042EB24
static u32 sChain518[3];            /* +0x518 */
extern "C" {
u8 lbl_8042ECBC[0x5F0 - 0x524];     /* +0x524 sEffB */
SndPlayer* lbl_8042ED88[4];         /* +0x5F0 sPoolA */
SndPlayer* lbl_8042ED98[16];        /* +0x600 sPoolB */
SndPlayer* lbl_8042EDD8[16];        /* +0x640 sPoolC */
SndPlayer* lbl_8042EE18[4];         /* +0x680 sPoolD */
}
#define sEffB lbl_8042ECBC
#define sPoolA lbl_8042ED88
#define sPoolB lbl_8042ED98
#define sPoolC lbl_8042EDD8
#define sPoolD lbl_8042EE18
static SndFader sFaderDefault;      /* +0x690 */
static SndFader sFader6A4;          /* +0x6A4 */
static SndFader sFader6B8;          /* +0x6B8 */
static SndFader sFader6CC;          /* +0x6CC */
extern "C" {
SndFader lbl_8042EE78;              /* +0x6E0 */
SndFader lbl_8042EE8C;              /* +0x6F4 */
SndFader lbl_8042EEA0;              /* +0x708 */
SndFader lbl_8042EEB4;              /* +0x71C */
SndFader lbl_8042EEC8;              /* +0x730 */
SndFader lbl_8042EEDC;              /* +0x744 */
SndFader lbl_8042EEF0[8];           /* +0x758 sChanA */
SndFader lbl_8042EF90[8];           /* +0x7F8 sChanB */
SndFader lbl_8042F030[8];           /* +0x898 sChanC */
SndFader lbl_8042F0D0[8];           /* +0x938 sChanD */
SndFader lbl_8042F170;              /* +0x9D8 */
SndFader lbl_8042F184;              /* +0x9EC */
SndFader lbl_8042F198;              /* +0xA00 */
u8 lbl_8042F1B0[0xD30 - 0xA18];     /* +0xA18 thread (8-aligned: +0xA14 is padding) */
}
static u8 sStack[0x1000];           /* +0xD30 its stack (fn_8024CF54 addresses it off the pool base) */
#define sFader6E0 lbl_8042EE78
#define sFader6F4 lbl_8042EE8C
#define sFader708 lbl_8042EEA0
#define sFader71C lbl_8042EEB4
#define sFader730 lbl_8042EEC8
#define sFader744 lbl_8042EEDC
#define sChanA lbl_8042EEF0
#define sChanB lbl_8042EF90
#define sChanC lbl_8042F030
#define sChanD lbl_8042F0D0
#define sFader9D8 lbl_8042F170
#define sFader9EC lbl_8042F184
#define sFaderA00 lbl_8042F198
static u8 sCmdQueue[0x20];          /* +0x1D30 OSMessageQueue */
static u8 sCmdMsgs[0x1DB0 - 0x1D50]; /* +0x1D50 its buffer (addressed off the pool base) */
extern "C" {
SndLockRaw lbl_80430548;            /* +0x1DB0 sCmdMutexRaw */
SndCmd lbl_80430568[24];            /* +0x1DD0 sCmds (8-aligned) */
}
#define sCmdMutexRaw lbl_80430548
#define sCmds lbl_80430568
#pragma pop
#define sMutex (*(SndLockable*)&sMutexRaw)
#define sCmdMutex (*(SndCmdLock*)&sCmdMutexRaw)

struct SndCmdGuard {
    void* vt;
    SndCmdLock* m;
    SndCmdGuard(SndCmdLock& x) {
        SND_LOCK_TABLE(this);
        m = &x;
        x.lock();
    }
    ~SndCmdGuard() {
        SND_LOCK_TABLE(this);
        m->unlock();
    }
};

struct SndGuard {
    void* vt;
    SndLockable* m;
    SndGuard(SndLockable& x) {
        SND_LOCK_TABLE(this);
        m = &x;
        x.lock();
    }
    ~SndGuard() {
        SND_LOCK_TABLE(this);
        m->unlock();
    }
};

#endif
