/* fn_80236218: THPPlayerInit(audioSystem) of the DolphinSDK THPPlayer sample: clears the player, sets
   up the audio DMA callback and starts the silent sound buffers. All the .bss it touches is reached
   through one pooled base (thp_player.h, which also has the sample's names for the variables). */
#include "game/rI_801DD7D4/thp_player.h"
extern "C" {
void* memset(void*, int, u32);
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
void DCFlushRange(void*, u32);
void fn_8031D224(void*, void*, int);     /* OSInitMessageQueue */
int fn_8032D5A8(void);                   /* THPInit */
typedef void (*AIDCallback)(void);
AIDCallback fn_802BCD60(AIDCallback);    /* AIRegisterDMACallback */
void fn_802BCDA4(void*, u32);            /* AIInitDMA */
void fn_802BCE20(void);                  /* AIStartDMA */
void fn_80237428(void);                  /* AudioMixCallback */

int fn_80236218(int audioSystem) {
    int irq;
    memset(&ActivePlayer, 0, sizeof(ActivePlayer));
    fn_8031D224(&UsedTextureSetQueue, thpplayer::UsedTextureSetMessage, 3);
    if (fn_8032D5A8() == 0) return 0;
    irq = OSDisableInterrupts();
    SoundBufferIndex = 0;
    LastAudioBuffer = 0;
    CurAudioBuffer = 0;
    AudioSystem = audioSystem;
    OldAIDMACallback = fn_802BCD60(fn_80237428);
    if (OldAIDMACallback == 0 && AudioSystem != 0) {
        fn_802BCD60(0);
        OSRestoreInterrupts(irq);
        return 0;
    }
    OSRestoreInterrupts(irq);
    if (AudioSystem == 0) {
        memset(SoundBuffer, 0, sizeof(SoundBuffer));
        DCFlushRange(SoundBuffer, sizeof(SoundBuffer));
        fn_802BCDA4(SoundBuffer[SoundBufferIndex], sizeof(SoundBuffer[0]));
        fn_802BCE20();
    }
    Initialized = 1;
    return 1;
}
}
