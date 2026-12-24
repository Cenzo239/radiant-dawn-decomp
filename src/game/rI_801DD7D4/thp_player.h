/* The movie player's state: the types and the .bss of THPPlayer.c of the DolphinSDK THPPlayer sample
   (0x80420420..0x804209C0), for the functions that address the whole block through one pooled base
   (fn_80236218, fn_80236A5C) or need the player to be an object of their own file (fn_80236384).
   Defined once, in the original's order and under the lbl_ names the other files use; the names in
   the macros and comments are the sample's. The namespace keeps the types and lbl_80420420 apart
   from fn_thp.h, which declares them its own way at global scope. */
#ifndef RI_801DD7D4_THP_PLAYER_H
#define RI_801DD7D4_THP_PLAYER_H
#include "game/rI_801DD7D4/types.h"

namespace thpplayer {
struct DVDFileInfo { u8 p0[0x3C]; };
struct THPHeader {
    char magic[4];
    u32 version;
    u32 bufSize;
    u32 audioMaxSamples;
    f32 frameRate;
    u32 numFrames;
    u32 firstFrameSize;
    u32 movieDataSize;
    u32 compInfoDataOffsets;
    u32 offsetDataOffsets;
    u32 movieDataOffsets;
    u32 finalFrameDataOffsets;
};
struct THPFrameCompInfo { u32 numComponents; u8 frameComp[16]; };
struct THPVideoInfo { u32 xSize; u32 ySize; u32 videoType; };
struct THPAudioInfo { u32 sndChannels; u32 sndFrequency; u32 sndNumSamples; u32 sndNumTracks; };
struct THPReadBuffer { u8* ptr; s32 frameNumber; BOOL isValid; };
struct THPTextureSet { u8* ytexture; u8* utexture; u8* vtexture; s32 frameNumber; };
struct THPAudioBuffer { s16* buffer; s16* curPtr; u32 validSample; };
struct THPPlayer {
    DVDFileInfo fileInfo;
    THPHeader header;              /* 0x3C */
    THPFrameCompInfo compInfo;     /* 0x6C */
    THPVideoInfo videoInfo;        /* 0x80 */
    THPAudioInfo audioInfo;        /* 0x8C */
    void* thpWork;                 /* 0x9C */
    BOOL open;                     /* 0xA0 */
    u8 state;
    u8 internalState;
    u8 playFlag;
    u8 audioExist;
    s32 dvdError;                  /* 0xA8 */
    s32 videoError;
    BOOL onMemory;                 /* 0xB0 */
    u8* movieData;
    s32 initOffset;                /* 0xB8 */
    s32 initReadSize;
    s32 initReadFrame;             /* 0xC0 */
    s64 retraceCount;              /* 0xC8 */
    s32 prevCount;
    s32 curCount;
    s32 videoDecodeCount;          /* 0xD8 */
    f32 curVolume;
    f32 targetVolume;
    f32 deltaVolume;
    s32 rampCount;                 /* 0xE8 */
    s32 curAudioTrack;
    s32 curVideoNumber;
    s32 curAudioNumber;
    s32 xF8;                       /* 0xF8, from THPPlayerOpen's extra argument */
    THPTextureSet* dispTextureSet;
    THPAudioBuffer* playAudioBuffer;
    THPReadBuffer readBuffer[10];  /* 0x104 */
    THPTextureSet textureSet[3];   /* 0x17C */
    THPAudioBuffer audioBuffer[6]; /* 0x1AC */
};
struct OSMessageQueue { u8 p0[0x20]; };

/* force_active: the block has to stay whole in the object, MWLD would drop the message array from a
   unit that does not use it and move the sound buffers */
#pragma push
#pragma force_active on
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern THPPlayer lbl_80420420;
extern s32 lbl_80420620[16];
extern OSMessageQueue lbl_80420660;
extern OSMessageQueue lbl_80420680;
extern u8 lbl_804206C0[2][0x180];
#else
THPPlayer lbl_80420420;
s32 lbl_80420620[16] __attribute__((aligned(32)));
OSMessageQueue lbl_80420660;
OSMessageQueue lbl_80420680;
#endif
static void* UsedTextureSetMessage[3]; /* lbl_80420680 + 0x20 */
#if !TARGET_PC
u8 lbl_804206C0[2][0x180] __attribute__((aligned(32)));
#endif
}
#pragma pop
}
#define ActivePlayer thpplayer::lbl_80420420
#define WorkBuffer thpplayer::lbl_80420620
#define PrepareReadyQueue thpplayer::lbl_80420660
#define UsedTextureSetQueue thpplayer::lbl_80420680
#define SoundBuffer thpplayer::lbl_804206C0

#endif
