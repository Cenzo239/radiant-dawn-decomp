/* fn_80236738: THPPlayerSetBuffer of the DolphinSDK THPPlayer sample: hands out the caller's buffer
   to the read buffers (or the in-memory movie), the three Y/U/V texture sets and the audio buffers.
   The audio loop computes the size in place and clears validSample before advancing ptr: a named
   local for the size, or the store after the add, reorders the unrolled stores. */
#include "game/rI_801DD7D4/types.h"
extern "C" {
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
void DCInvalidateRange(void*, u32);
#define OSRoundUp32B(x) (((u32)(x) + 32 - 1) & ~(32 - 1))
extern THPPlayer lbl_80420420;
#define ActivePlayer lbl_80420420

#pragma push
#pragma use_lmw_stmw on
BOOL fn_80236738(u8* buffer) {
    u32 i;
    u8* ptr;
    u32 ysize;
    u32 uvsize;

    if (ActivePlayer.open && ActivePlayer.state == 0) {
        ptr = buffer;

        if (ActivePlayer.onMemory) {
            ActivePlayer.movieData = ptr;
            ptr += ActivePlayer.header.movieDataSize;
        } else {
            for (i = 0; i < 10; i++) {
                ActivePlayer.readBuffer[i].ptr = ptr;
                ptr += OSRoundUp32B(ActivePlayer.header.bufSize);
            }
        }

        ysize = OSRoundUp32B(ActivePlayer.videoInfo.xSize * ActivePlayer.videoInfo.ySize);
        uvsize = OSRoundUp32B(ActivePlayer.videoInfo.xSize * ActivePlayer.videoInfo.ySize / 4);
        for (i = 0; i < 3; i++) {
            ActivePlayer.textureSet[i].ytexture = ptr;
            DCInvalidateRange(ptr, ysize);
            ptr += ysize;
            ActivePlayer.textureSet[i].utexture = ptr;
            DCInvalidateRange(ptr, uvsize);
            ptr += uvsize;
            ActivePlayer.textureSet[i].vtexture = ptr;
            DCInvalidateRange(ptr, uvsize);
            ptr += uvsize;
        }

        if (ActivePlayer.audioExist) {
            for (i = 0; i < 6; i++) {
                ActivePlayer.audioBuffer[i].buffer = (s16*)ptr;
                ActivePlayer.audioBuffer[i].curPtr = (s16*)ptr;
                ActivePlayer.audioBuffer[i].validSample = 0;
                ptr += OSRoundUp32B(ActivePlayer.header.audioMaxSamples * 4);
            }
        }

        ActivePlayer.thpWork = ptr;
        return TRUE;
    }
    return FALSE;
}
#pragma pop
}
