#ifndef RS_8023FD30_SNDCLASS_H
#define RS_8023FD30_SNDCLASS_H
#include "game/rS_8023FD30/types.h"

/* The class tables (vtables) of the sound manager unit, .data lbl_80391180 .. lbl_80391888, defined once for the
   unit: audio.h and sndmgr.h include this header. The tables of the sounds are typed slot by slot: the virtual
   functions are still fn_ functions, so a table is an initialiser with the real functions. The last two are
   written by the compiler from classes: lbl_80391840 of the archive player (snd_archive_player.h) and lbl_80391888
   of the scoped locks. Names of classes and slots are guesses from what the functions do.

   A class whose virtual functions are all inline has a weak table, and MWCC reaches weak data by name, never
   through the section base. Hence __declspec(weak): with ordinary tables fn_8024D898 and its three siblings
   address the three they use as `...data.0` + offset.

   A playing sound, 0x60 bytes (0xE0 for a 3D sound) from the unit's heap lbl_804CBFDC:
     +0x00 class table                      +0x40 random pitch factor, +0x44 random volume offset
     +0x04 sound archive (sGroups)          +0x48 channel priority (-1: the configuration's)
     +0x08 archive player (sEffect)         +0x49 pause count
     +0x0C configuration entry              +0x50 OSGetTime() at its creation
     +0x10 volume fade (SndFader)           +0x58 milliseconds left before it starts
     +0x24 .. +0x3C mix values of the game  +0x5C nw4r::snd::SoundHandle, +0x60 Sound3DActor (3D only)

   Four kinds: sequence, stream and wave sounds (configuration type 0, 1, 2) and 3D sounds. Each kind has two
   classes: a middle one with everything that works on the handle (the same code four times, probably one
   template), and the final one the manager creates. */

struct SndSound;       /* opaque here: each file looks at the objects through a class of its own */
struct SndPosition;    /* nw4r::math::VEC3 */

typedef void SndFn(SndSound*);
typedef BOOL SndTestFn(SndSound*);
typedef SndSound* SndDtorFn(SndSound*, s32 del);
typedef void SndTimeFn(SndSound*, s32 ms);
typedef void SndFadeFn(SndSound*, f32 volume, f32 ms);
typedef void SndSetFn(SndSound*, f32 value);
typedef f32 SndGetFn(SndSound*);
typedef void SndSetPriorityFn(SndSound*, s8 priority);
typedef s64 SndStartTimeFn(SndSound*);
typedef s32 SndCountFn(SndSound*);
typedef BOOL SndReadVarFn(SndSound*, s32 number, s16* value);
typedef BOOL SndWriteVarFn(SndSound*, s32 number, s16 value);
typedef void SndSetPositionFn(SndSound*, const SndPosition*);
typedef const SndPosition* SndPositionFn(SndSound*);
typedef void* SndParamFn(SndSound*);

struct SndSoundVt {
    void* rtti;                         /* none */
    s32 offset;
    SndDtorFn* destroy;                 /* +0x08 del > 0: frees the memory too */
    SndFn* detach;                      /* +0x0C empties the handle */
    SndTestFn* isActive;                /* +0x10 the handle has a sound */
    SndFn* forget;                      /* +0x14 clears the configuration entry */
    SndTestFn* isReady;                 /* +0x18 has a configuration entry */
    SndTestFn* is3D;                    /* +0x1C */
    SndTimeFn* start;                   /* +0x20 fade in */
    SndTimeFn* stop;                    /* +0x24 fade out */
    SndTimeFn* pause;                   /* +0x28 counted */
    SndTimeFn* resume;                  /* +0x2C the last one resumes the sound */
    SndTimeFn* resumeNow;               /* +0x30 whatever the count is */
    SndTestFn* isPaused;                /* +0x34 */
    SndFadeFn* fadeTo;                  /* +0x38 */
    SndSetFn* setPitch;                 /* +0x3C stores +0x24 */
    SndSetFn* setPan;                   /* +0x40 */
    SndSetFn* setSurroundPan;           /* +0x44 */
    SndSetFn* setLpfFreq;               /* +0x48 */
    SndSetFn* set34;                    /* +0x4C the update functions do not read this one */
    SndSetFn* setMainSend;              /* +0x50 */
    SndSetFn* setFxSend;                /* +0x54 */
    SndSetFn* setRandomPitch;           /* +0x58 */
    SndSetFn* setRandomVolume;          /* +0x5C */
    SndSetPriorityFn* setPriority;      /* +0x60 */
    SndGetFn* stepFade;                 /* +0x64 one frame of the volume fade */
    SndGetFn* volume;                   /* +0x68 */
    SndGetFn* pitch;                    /* +0x6C */
    SndGetFn* pan;                      /* +0x70 */
    SndGetFn* surroundPan;              /* +0x74 */
    SndGetFn* lpfFreq;                  /* +0x78 */
    SndGetFn* get34;                    /* +0x7C */
    SndGetFn* mainSend;                 /* +0x80 */
    SndGetFn* fxSend;                   /* +0x84 */
    SndGetFn* randomPitch;              /* +0x88 */
    SndGetFn* randomVolume;             /* +0x8C */
    SndGetFn* priority;                 /* +0x90 */
    SndStartTimeFn* startTime;          /* +0x94 */
    SndCountFn* delay;                  /* +0x98 */
    SndCountFn* pauseCount;             /* +0x9C */
    SndReadVarFn* readVariable;         /* +0xA0 sequence variables; the other kinds return 0 */
    SndReadVarFn* readGlobalVariable;   /* +0xA4 */
    SndWriteVarFn* writeVariable;       /* +0xA8 */
    SndWriteVarFn* writeGlobalVariable; /* +0xAC */
    SndSetPositionFn* setPosition;      /* +0xB0 the other kinds have none */
    SndPositionFn* position;            /* +0xB4 */
    SndParamFn* ambientParam;           /* +0xB8 nw4r's ambient parameters of the sound, or 0 */
    SndFn* update;                      /* +0xBC one frame: delay, then every mix value to the handle */
};

/* The scoped locks on the stack (SndLock, SndGuard, SndCmdGuard, RawGuard). In the original they are one class with an
   inline virtual destructor that unlocks, fn_8025EF90. Here they are structs, because the files see the mutexes
   through classes of their own; SND_LOCK_TABLE stores the class table (lbl_80391888) the way a constructor does (__ct is
   the compiler's own name of one), so the compiler writes the table. The destructor has no body here: its code is
   fn_8025EF90 in fn_8025EEF0.cpp. This class has to stay in front of SndArchivePlayer: the compiler writes the
   tables of such classes behind all other data, the last class first. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" u8 lbl_80391888[];
#define SND_LOCK_TABLE(lock) (lock)->vt = lbl_80391888
#else
class SndScopedLock {
public:
    virtual inline ~SndScopedLock();
};
#define SND_LOCK_TABLE(lock) ((SndScopedLock*)(lock))->__ct()
#endif

/* In a namespace, because the files that define the functions declare them with types of their own. */
namespace snd_class {
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern SndSoundVt lbl_80391180, lbl_80391240, lbl_80391300, lbl_803913C0, lbl_80391480, lbl_80391540, lbl_80391600,
    lbl_803916C0, lbl_80391780;
#else
/* base class; fn_800CE004, fn_80044B28, fn_800BEEEC and fn_80105154 lie in other files (the original link probably
   merged equal code) */
SndFn fn_8025F000;
SndTestFn fn_800CE004;
SndFadeFn fn_80044B28;
SndSetFn fn_8025F1A4, fn_8025F19C, fn_8025F194, fn_8025F18C, fn_8025F184, fn_8025F17C, fn_8025F174, fn_8025F16C, fn_8025F164;
SndSetPriorityFn fn_800BEEEC;
SndGetFn fn_8025F0E8, fn_8025F0E0, fn_8025F0D8, fn_8025F0D0, fn_8025F0C8, fn_8025F0C0, fn_8025F0B8, fn_8025F0B0, fn_8025F0A8,
    fn_8025F0A0, fn_8025F098, fn_8025F068;
SndStartTimeFn fn_8025F00C;
SndCountFn fn_8025F060, fn_8025F054;
SndReadVarFn fn_8025F04C, fn_8025F044;
SndWriteVarFn fn_8025F03C, fn_8025F034;
SndSetPositionFn fn_80105154;
SndPositionFn fn_8025F1C4;
/* 3D sounds */
SndDtorFn fn_8025EAF8, fn_8024DCA0;
SndFn fn_8024DD7C, fn_80258C70, fn_80259718;
SndTestFn fn_80258A6C, fn_80259EB4, fn_8025D518, fn_80258BD8;
SndTimeFn fn_8025D520, fn_8025D6DC, fn_80258ADC, fn_8025D79C, fn_8025D8A0;
SndSetPositionFn fn_80259E28;
SndPositionFn fn_80259E20;
SndParamFn fn_8025D96C;
/* wave sounds */
SndDtorFn fn_8025EA18, fn_8024DB48;
SndFn fn_8024DC24, fn_8025A0C0, fn_8025A90C;
SndTestFn fn_80259EBC, fn_8025D9E8, fn_8025A028;
SndTimeFn fn_8025D9F0, fn_8025DBAC, fn_80259F2C, fn_8025DC6C, fn_8025DD70;
SndParamFn fn_8025DE3C;
/* streams */
SndDtorFn fn_8025E938, fn_8024D9F0;
SndFn fn_8024DACC, fn_8025B218, fn_8025B9B8;
SndTestFn fn_8025B014, fn_8025DEB8, fn_8025B180;
SndTimeFn fn_8025DEC0, fn_8025E07C, fn_8025B084, fn_8025E13C, fn_8025E240;
SndParamFn fn_8025E30C;
/* sequences */
SndDtorFn fn_8025E858, fn_8024D898;
SndFn fn_8024D974, fn_8025C2C4, fn_8025CB10;
SndTestFn fn_8025C0C0, fn_8025E388, fn_8025C22C;
SndTimeFn fn_8025E390, fn_8025E54C, fn_8025C130, fn_8025E60C, fn_8025E710;
SndReadVarFn fn_8025D44C, fn_8025D398;
SndWriteVarFn fn_8025D2CC, fn_8025D218;
SndParamFn fn_8025E7DC;

/* What the classes take over from the base class: fadeTo to pauseCount, no variables, no position */
#define SND_BASE_MIX \
    fn_80044B28, fn_8025F1A4, fn_8025F19C, fn_8025F194, fn_8025F18C, fn_8025F184, fn_8025F17C, fn_8025F174, fn_8025F16C, \
    fn_8025F164, fn_800BEEEC, fn_8025F0E8, fn_8025F0E0, fn_8025F0D8, fn_8025F0D0, fn_8025F0C8, fn_8025F0C0, fn_8025F0B8, \
    fn_8025F0B0, fn_8025F0A8, fn_8025F0A0, fn_8025F098, fn_8025F068, fn_8025F00C, fn_8025F060, fn_8025F054
#define SND_BASE_VARIABLES fn_8025F04C, fn_8025F044, fn_8025F03C, fn_8025F034
#define SND_BASE_POSITION fn_80105154, fn_8025F1C4

/* 3D sound: the class the manager creates, its middle class */
__declspec(weak) SndSoundVt lbl_80391180 = {
    0, 0,
    fn_8025EAF8, fn_8024DD7C, fn_80258A6C, fn_8025F000, fn_800CE004, fn_80259EB4,
    fn_8025D520, fn_8025D6DC, fn_80258ADC, fn_8025D79C, fn_8025D8A0, fn_80258BD8,
    SND_BASE_MIX, SND_BASE_VARIABLES, fn_80259E28, fn_80259E20, fn_8025D96C, fn_80258C70,
};
__declspec(weak) SndSoundVt lbl_80391240 = {
    0, 0,
    fn_8024DCA0, fn_8024DD7C, fn_80258A6C, fn_8025F000, fn_800CE004, fn_8025D518,
    fn_8025D520, fn_8025D6DC, fn_80258ADC, fn_8025D79C, fn_8025D8A0, fn_80258BD8,
    SND_BASE_MIX, SND_BASE_VARIABLES, SND_BASE_POSITION, fn_8025D96C, fn_80259718,
};
/* wave sound */
__declspec(weak) SndSoundVt lbl_80391300 = {
    0, 0,
    fn_8025EA18, fn_8024DC24, fn_80259EBC, fn_8025F000, fn_800CE004, fn_8025D9E8,
    fn_8025D9F0, fn_8025DBAC, fn_80259F2C, fn_8025DC6C, fn_8025DD70, fn_8025A028,
    SND_BASE_MIX, SND_BASE_VARIABLES, SND_BASE_POSITION, fn_8025DE3C, fn_8025A0C0,
};
__declspec(weak) SndSoundVt lbl_803913C0 = {
    0, 0,
    fn_8024DB48, fn_8024DC24, fn_80259EBC, fn_8025F000, fn_800CE004, fn_8025D9E8,
    fn_8025D9F0, fn_8025DBAC, fn_80259F2C, fn_8025DC6C, fn_8025DD70, fn_8025A028,
    SND_BASE_MIX, SND_BASE_VARIABLES, SND_BASE_POSITION, fn_8025DE3C, fn_8025A90C,
};
/* stream */
__declspec(weak) SndSoundVt lbl_80391480 = {
    0, 0,
    fn_8025E938, fn_8024DACC, fn_8025B014, fn_8025F000, fn_800CE004, fn_8025DEB8,
    fn_8025DEC0, fn_8025E07C, fn_8025B084, fn_8025E13C, fn_8025E240, fn_8025B180,
    SND_BASE_MIX, SND_BASE_VARIABLES, SND_BASE_POSITION, fn_8025E30C, fn_8025B218,
};
__declspec(weak) SndSoundVt lbl_80391540 = {
    0, 0,
    fn_8024D9F0, fn_8024DACC, fn_8025B014, fn_8025F000, fn_800CE004, fn_8025DEB8,
    fn_8025DEC0, fn_8025E07C, fn_8025B084, fn_8025E13C, fn_8025E240, fn_8025B180,
    SND_BASE_MIX, SND_BASE_VARIABLES, SND_BASE_POSITION, fn_8025E30C, fn_8025B9B8,
};
/* sequence: the only one with variables, and only in the final class */
__declspec(weak) SndSoundVt lbl_80391600 = {
    0, 0,
    fn_8025E858, fn_8024D974, fn_8025C0C0, fn_8025F000, fn_800CE004, fn_8025E388,
    fn_8025E390, fn_8025E54C, fn_8025C130, fn_8025E60C, fn_8025E710, fn_8025C22C,
    SND_BASE_MIX, fn_8025D44C, fn_8025D398, fn_8025D2CC, fn_8025D218, SND_BASE_POSITION, fn_8025E7DC, fn_8025C2C4,
};
__declspec(weak) SndSoundVt lbl_803916C0 = {
    0, 0,
    fn_8024D898, fn_8024D974, fn_8025C0C0, fn_8025F000, fn_800CE004, fn_8025E388,
    fn_8025E390, fn_8025E54C, fn_8025C130, fn_8025E60C, fn_8025E710, fn_8025C22C,
    SND_BASE_MIX, SND_BASE_VARIABLES, SND_BASE_POSITION, fn_8025E7DC, fn_8025CB10,
};
/* base class: 0 is a pure virtual function */
__declspec(weak) SndSoundVt lbl_80391780 = {
    0, 0,
    0, 0, 0, fn_8025F000, fn_800CE004, 0,
    0, 0, 0, 0, 0, 0,
    SND_BASE_MIX, SND_BASE_VARIABLES, SND_BASE_POSITION, 0, 0,
};
#undef SND_BASE_MIX
#undef SND_BASE_VARIABLES
#undef SND_BASE_POSITION

#endif
}
}

using snd_class::lbl_80391180;
using snd_class::lbl_80391240;
using snd_class::lbl_80391300;
using snd_class::lbl_803913C0;
using snd_class::lbl_80391480;
using snd_class::lbl_80391540;
using snd_class::lbl_80391600;
using snd_class::lbl_803916C0;
using snd_class::lbl_80391780;

#endif
