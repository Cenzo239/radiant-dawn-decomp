#ifndef RN_8025EEF0_HOMEMENU_H
#define RN_8025EEF0_HOMEMENU_H
/* The HOME Menu TU (link unit 0x8028A540-0x8028BCD4): the .bss block and the .sdata2 literal pool its
   functions share, each defined once, so that a generated TU that merges the unit's files has one copy
   at the original place (same form as game/rS_8023FD30/sndmgr.h and sndlit.h). Struct and field names
   are those of the SDK (HBMTypes.h, KPAD.h, GXTypes.h) and nw4r (snd_FxReverbHi.h, snd_FxChorus.h). */
#include "game/rN_8025EEF0/types.h"

/* types.h declares the flag word lbl_804CB700 plain in files that define RN_FLAGS_PLAIN and volatile in the
   others. A generated TU reads types.h once, before the code of all its files, but keeps RN_FLAGS_PLAIN
   defined only around the code of the files that define it. So the declaration is chosen here where the word
   is used: HmFlags_ when RN_FLAGS_PLAIN is defined (empty; fn_8028A7C8), HmFlags_RN_FLAGS_PLAIN when it is
   not (fn_8028BBD0, which reads the word twice). A cast is not enough: MWCC keeps the volatile of the
   declaration. */
#if !TARGET_PC
namespace HmFlags_ { extern "C" { extern u32 lbl_804CB700; } }
namespace HmFlags_RN_FLAGS_PLAIN { extern "C" { extern volatile u32 lbl_804CB700; } }
#define HM_FLAGS_CAT(x) HmFlags_##x
#define HM_FLAGS_NS(x) HM_FLAGS_CAT(x)
#define lbl_804CB700 HM_FLAGS_NS(RN_FLAGS_PLAIN)::lbl_804CB700
#endif

struct C4 { u8 r, g, b, a; };             /* GXColor */
struct TexObj { u32 d[8]; };              /* GXTexObj */

/* nw4r::snd::FxReverbHi::ReverbHiParam */
struct ReverbHiParam {
    f32 preDelayTime, fusedTime, coloration, damping, crossTalk, outGain;
    u32 earlyMode;
    f32 preDelayTimeMax;
    u32 fusedMode;
    f32 earlyGain, fusedGain;
};
/* nw4r::snd::FxChorus::ChorusParam */
struct ChorusParam { f32 delayTime, depth, rate, feedback, outGain; };

/* KPADStatus */
struct KPad {
    u8 pad0[0x20];
    f32 x20; f32 x24;                     /* pos */
    u8 pad28[0x5E - 0x28];
    s8 x5E;                               /* dpd_valid_fg */
    u8 pad5F;
    u32 x60;                              /* ex_status.cl.hold */
    u8 pad64[0x6C - 0x64];
    f32 x6C; f32 x70;                     /* ex_status.cl.lstick */
    u8 pad74[0x84 - 0x74];
};

struct HBMKPadData { KPad* kpad; f32 x; f32 y; int use_devtype; };

struct HBMDataInfo {
    void* layoutBuf; void* spkSeBuf; void* msgBuf; void* configBuf; void* mem;
    int sound_callback; int backFlag; u32 region; int cursor; int messageFlag;
    int configBufSize; int memSize;
    f32 frameDelta; f32 adjustX; f32 adjustY;
    int pAllocator;
};

/* The .bss block, 0x80430CE0-0x80432F10, in the original order ("...bss.0" is lbl_80430CE0 in the
   functions that use three or more of its objects). An object at a symbols.txt label carries the label as
   its name: fn_80280A00.cpp and fn_8028BC54.c declare them `extern`.
   force_active: once code references "...bss.0", MWLD keeps every symbol of the section, so the object
   no function of the DOL uses must stay in the object file too. */
#if TARGET_PC /* the port takes the labelled objects from the dtk split */
extern "C" {
extern TexObj lbl_80430CE0;
extern ReverbHiParam lbl_80430D00;
extern ChorusParam lbl_80430D2C;
extern HBMDataInfo lbl_80432E90;
}
static u32 sDevType[4];
static KPad sKpads[4][16];
static HBMKPadData sCon[4];
#else
#pragma push
#pragma force_active on
extern "C" {
TexObj lbl_80430CE0;                      /* +0x0000 the captured frame */
ReverbHiParam lbl_80430D00;               /* +0x0020 the game's reverb settings while the menu is open */
ChorusParam lbl_80430D2C;                 /* +0x004C the game's chorus settings */
}
static u32 sDevType[4];                   /* +0x0060 the device types WPADProbe stores */
static u8 sPad0070[0x10];                 /* +0x0070 (an aligned(32) attribute on sKpads changes fn_8028A88C) */
static KPad sKpads[4][16];                /* +0x0080 KPADRead's buffers */
static u8 sUnused2180[0x30];              /* +0x2180 */
extern "C" {
HBMDataInfo lbl_80432E90;                 /* +0x21B0 */
}
static HBMKPadData sCon[4];               /* +0x21F0 HBMControllerData */
#pragma pop
#endif

/* The head of the .sdata2 pool, lbl_804D0B60-lbl_804D0B8C, in the original order (form:
   game/rS_8023FD30/sndlit.h). MWCC creates a float literal when it compiles the function that uses it (for an
   inline, where it is expanded), and a generated TU reads this header before all the functions. The
   original has the colours and constants of fn_8028A540 first, then kFade and the two constants of
   fn_8028A88C's stick(), and only then fn_8028A7C8's 250.0f. With those made here, the functions make the
   rest of the pool (to lbl_804D0BD8) in the original order themselves. The helpers are referenced by nothing
   and dead-stripped (not in symbols.txt). */
#if TARGET_PC
#define HM_SDATA2
#else
#define HM_SDATA2 __declspec(section ".sdata2")
#endif
/* The capture quad's colours. Not `static const`: MWCC would then read them at the calls instead of
   where fn_8028A540 initialises its locals (as in fn_80289214.cpp and fn_8026D73C.cpp). */
HM_SDATA2 static C4 kWhite = {0xFF, 0xFF, 0xFF, 0xFF};  /* lbl_804D0B60 */
HM_SDATA2 static C4 kBlack = {0, 0, 0, 0xFF};           /* lbl_804D0B60+4 */
#if !TARGET_PC
void homemenu_order1(void) {
    volatile f32 f;
    f = 0.0f;               /* lbl_804D0B68 */
    f = 608.0f;             /* lbl_804D0B6C */
    f = 448.0f;             /* lbl_804D0B70 */
    f = -1.0f;              /* lbl_804D0B74 */
    f = 1.0f;               /* lbl_804D0B78 */
    f = -100.0f;            /* lbl_804D0B7C */
    f = 100.0f;             /* lbl_804D0B80 */
}
#endif
/* fn_8028B2E0's fade colour; the function sets the alpha */
static const C4 kFade = {0xFF, 0xFF, 0xFF, 0};          /* lbl_804D0B84 */
#if !TARGET_PC
void homemenu_order2(void) {
    volatile f32 f;
    f = 0.11111111f;        /* lbl_804D0B88 */
    f = 28.444445f;         /* lbl_804D0B8C */
}
#endif

#endif
