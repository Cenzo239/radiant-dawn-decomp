/* fn_80236A5C: THPPlayerPrepare(frameNum, playFlag, audioTrack) of the DolphinSDK THPPlayer sample:
   picks the start frame, creates and starts the decode/read threads, waits for the first frame and
   installs the post-retrace callback.
   The player, the work buffer and the queue share one pooled base, so they have to be defined
   objects (thp_player.h); the buffer's 32-byte alignment (as in the SDK) also decides the register
   choice.
   Needs --symbol-map fn_80236A5C.symbols.json for the pooled base.
   WaitUntilPrepare() returns through a switch because an if/else or ?: on the message is folded
   into the caller's test, while the original keeps the 0/1 result and tests it again; the original
   spelling is unknown. */
#include "game/rI_801DD7D4/thp_player.h"
extern "C" {
int fn_802F6C90(void*, void*, int, int, int);        /* DVDReadPrio */
int fn_8031D34C(void*, void*, int);                  /* OSReceiveMessage */
int fn_80237CF8(int, void*);                         /* CreateVideoDecodeThread */
int fn_802356BC(int, void*);                         /* CreateAudioDecodeThread */
int fn_80237A80(int);                                /* CreateReadThread */
void fn_80236978(void);                              /* InitAllMessageQueue */
void fn_80237DCC(void);                              /* VideoDecodeThreadStart */
void fn_8023578C(void);                              /* AudioDecodeThreadStart */
void fn_80237B20(void);                              /* ReadThreadStart */
void fn_80236E18(void);                              /* PlayControl */
typedef void (*VIRetraceCallback)(void);
VIRetraceCallback fn_8032F774(VIRetraceCallback);    /* VISetPostRetraceCallback */
extern VIRetraceCallback lbl_804CBF58;               /* OldVIPostCallback */
#define DVDRead(file, addr, size, offset) fn_802F6C90((file), (addr), (size), (offset), 2)

static inline BOOL WaitUntilPrepare(void) {
    void* msg;

    fn_8031D34C(&PrepareReadyQueue, &msg, 1);
    switch ((BOOL)msg) {
    default:
        return TRUE;
    case FALSE:
        return FALSE;
    }
}

#pragma push
#pragma use_lmw_stmw on
BOOL fn_80236A5C(s32 frameNum, s32 playFlag, s32 audioTrack) {
    s32 offset;
    u8* threadData;

    if (ActivePlayer.open && ActivePlayer.state == 0) {
        if (frameNum > 0) {
            if (!ActivePlayer.header.offsetDataOffsets) {
                return FALSE;
            }
            if (ActivePlayer.header.numFrames > frameNum) {
                offset = (s32)(ActivePlayer.header.offsetDataOffsets + (frameNum - 1) * 4);
                if (DVDRead(&ActivePlayer.fileInfo, WorkBuffer, 32, offset) < 0) {
                    return FALSE;
                }
                ActivePlayer.initOffset = (s32)(ActivePlayer.header.movieDataOffsets + WorkBuffer[0]);
                ActivePlayer.initReadFrame = frameNum;
                ActivePlayer.initReadSize = WorkBuffer[1] - WorkBuffer[0];
            } else {
                return FALSE;
            }
        } else {
            ActivePlayer.initOffset = (s32)ActivePlayer.header.movieDataOffsets;
            ActivePlayer.initReadSize = (s32)ActivePlayer.header.firstFrameSize;
            ActivePlayer.initReadFrame = frameNum;
        }

        if (ActivePlayer.audioExist) {
            if (audioTrack < 0 || audioTrack >= ActivePlayer.audioInfo.sndNumTracks) {
                return FALSE;
            }
            ActivePlayer.curAudioTrack = audioTrack;
        }

        playFlag &= 1;
        ActivePlayer.playFlag = playFlag;
        ActivePlayer.videoDecodeCount = 0;

        if (ActivePlayer.onMemory) {
            if (DVDRead(&ActivePlayer.fileInfo, ActivePlayer.movieData,
                        (s32)ActivePlayer.header.movieDataSize,
                        (s32)ActivePlayer.header.movieDataOffsets) < 0) {
                return FALSE;
            }
            threadData = ActivePlayer.movieData + ActivePlayer.initOffset
                         - ActivePlayer.header.movieDataOffsets;
            fn_80237CF8(20, threadData);
            if (ActivePlayer.audioExist) {
                fn_802356BC(12, threadData);
            }
        } else {
            fn_80237CF8(20, NULL);
            if (ActivePlayer.audioExist) {
                fn_802356BC(12, NULL);
            }
            fn_80237A80(8);
        }

        ActivePlayer.curVideoNumber = -1;
        ActivePlayer.curAudioNumber = 0;
        fn_80236978();
        fn_80237DCC();
        if (ActivePlayer.audioExist) {
            fn_8023578C();
        }
        if (!ActivePlayer.onMemory) {
            fn_80237B20();
        }
        if (WaitUntilPrepare() == FALSE) {
            return FALSE;
        }

        ActivePlayer.state = 1;
        ActivePlayer.internalState = 0;
        ActivePlayer.dispTextureSet = NULL;
        ActivePlayer.playAudioBuffer = NULL;
        lbl_804CBF58 = fn_8032F774(fn_80236E18);
        return TRUE;
    }
    return FALSE;
}
#pragma pop
}
