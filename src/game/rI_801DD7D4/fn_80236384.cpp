/* fn_80236384: THPPlayerOpen of the DolphinSDK THPPlayer sample, with one extra flag argument:
   opens the movie, reads and checks the header and reads the component infos.
   The player and the work buffer have to be defined objects (thp_player.h), as in the original
   file: with `extern` ones the compiler shares their addresses differently and strength-reduces the
   component loop.
   The flag at the end is a switch because `extra ? 0 : 1` and if/else compile to cntlzw/srwi,
   while the original branches; the original spelling is unknown. */
#include "game/rI_801DD7D4/thp_player.h"
extern "C" {
void* memcpy(void*, const void*, u32);
void* memset(void*, int, u32);
int fn_802F6718(const char*, void*);                 /* DVDOpen */
int fn_802F6C90(void*, void*, int, int, int);        /* DVDReadPrio */
int fn_802F69C4(void*);                              /* DVDClose */
int fn_80291188(const char*, const char*);           /* strcmp */
extern int lbl_804CBF50;                             /* Initialized */
extern const char lbl_80372750[];                    /* "THP" */
#define DVDRead(file, addr, size, offset) fn_802F6C90((file), (addr), (size), (offset), 2)

BOOL fn_80236384(const char* fileName, BOOL onMemory, int extra) {
    u32 offset;
    u32 i;
    s32 flag;

    if (!lbl_804CBF50) {
        return FALSE;
    }
    if (ActivePlayer.open) {
        return FALSE;
    }

    memset(&ActivePlayer.videoInfo, 0, sizeof(ActivePlayer.videoInfo));
    memset(&ActivePlayer.audioInfo, 0, sizeof(ActivePlayer.audioInfo));

    if (fn_802F6718(fileName, &ActivePlayer.fileInfo) == FALSE) {
        return FALSE;
    }
    if (DVDRead(&ActivePlayer.fileInfo, WorkBuffer, 64, 0) < 0) {
        fn_802F69C4(&ActivePlayer.fileInfo);
        return FALSE;
    }
    memcpy(&ActivePlayer.header, WorkBuffer, sizeof(ActivePlayer.header));

    if (fn_80291188(ActivePlayer.header.magic, lbl_80372750) != 0) {
        fn_802F69C4(&ActivePlayer.fileInfo);
        return FALSE;
    }
    if (ActivePlayer.header.version != 0x11000) {
        fn_802F69C4(&ActivePlayer.fileInfo);
        return FALSE;
    }

    offset = ActivePlayer.header.compInfoDataOffsets;
    if (DVDRead(&ActivePlayer.fileInfo, WorkBuffer, 32, (s32)offset) < 0) {
        fn_802F69C4(&ActivePlayer.fileInfo);
        return FALSE;
    }
    memcpy(&ActivePlayer.compInfo, WorkBuffer, sizeof(ActivePlayer.compInfo));
    offset += sizeof(ActivePlayer.compInfo);
    ActivePlayer.audioExist = 0;

    for (i = 0; i < ActivePlayer.compInfo.numComponents; i++) {
        switch (ActivePlayer.compInfo.frameComp[i]) {
        case 0: /* video */
            if (DVDRead(&ActivePlayer.fileInfo, WorkBuffer, 32, (s32)offset) < 0) {
                fn_802F69C4(&ActivePlayer.fileInfo);
                return FALSE;
            }
            memcpy(&ActivePlayer.videoInfo, WorkBuffer, sizeof(ActivePlayer.videoInfo));
            offset += sizeof(ActivePlayer.videoInfo);
            break;
        case 1: /* audio */
            if (DVDRead(&ActivePlayer.fileInfo, WorkBuffer, 32, (s32)offset) < 0) {
                fn_802F69C4(&ActivePlayer.fileInfo);
                return FALSE;
            }
            memcpy(&ActivePlayer.audioInfo, WorkBuffer, sizeof(ActivePlayer.audioInfo));
            ActivePlayer.audioExist = 1;
            offset += sizeof(ActivePlayer.audioInfo);
            break;
        default:
            return FALSE;
        }
    }

    ActivePlayer.state = ActivePlayer.internalState = 0;
    ActivePlayer.playFlag = 0;
    ActivePlayer.onMemory = onMemory;
    ActivePlayer.open = TRUE;
    ActivePlayer.curVolume = 127.0f;
    ActivePlayer.targetVolume = ActivePlayer.curVolume;
    ActivePlayer.rampCount = 0;

    switch (extra) {
    default:
        flag = 0;
        break;
    case 0:
        flag = 1;
        break;
    }
    ActivePlayer.xF8 = flag;
    return TRUE;
}
}
