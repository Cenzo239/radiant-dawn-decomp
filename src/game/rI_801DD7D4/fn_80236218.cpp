/* fn_80236218: THPPlayerInit(audioSystem) of the DolphinSDK THPPlayer sample: clears the player, sets
   up the audio DMA callback and starts the silent sound buffers. All the .bss it touches is reached
   through one pooled base (thp_player.h). */
#include "game/rI_801DD7D4/thp_player.h"
extern "C" {
void* memset(void*, int, u32);
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
void DCFlushRange(void*, u32);
void fn_8031D224(void*, void*, int);     /* OSInitMessageQueue */
int fn_8032D5A8(void);                   /* THPInit */
void* fn_802BCD60(void*);                /* AIRegisterDMACallback */
void fn_802BCDA4(void*, u32);            /* AIInitDMA */
void fn_802BCE20(void);                  /* AIStartDMA */
void fn_80237428(void);                  /* AudioMixCallback */
extern int lbl_804CBF50;                 /* Initialized */
extern int lbl_804CBF5C;                 /* SoundBufferIndex */
extern void* lbl_804CBF60;               /* OldAIDMACallback */
extern int lbl_804CBF64;                 /* LastAudioBuffer */
extern int lbl_804CBF68;                 /* CurAudioBuffer */
extern int lbl_804CBF6C;                 /* AudioSystem */

int fn_80236218(int audioSystem) {
    int irq;
    memset(&ActivePlayer, 0, sizeof(ActivePlayer));
    fn_8031D224(&UsedTextureSetQueue, thpplayer::UsedTextureSetMessage, 3);
    if (fn_8032D5A8() == 0) return 0;
    irq = OSDisableInterrupts();
    lbl_804CBF5C = 0;
    lbl_804CBF64 = 0;
    lbl_804CBF68 = 0;
    lbl_804CBF6C = audioSystem;
    lbl_804CBF60 = fn_802BCD60(fn_80237428);
    if (lbl_804CBF60 == 0 && lbl_804CBF6C != 0) {
        fn_802BCD60(0);
        OSRestoreInterrupts(irq);
        return 0;
    }
    OSRestoreInterrupts(irq);
    if (lbl_804CBF6C == 0) {
        memset(SoundBuffer, 0, sizeof(SoundBuffer));
        DCFlushRange(SoundBuffer, sizeof(SoundBuffer));
        fn_802BCDA4(SoundBuffer[lbl_804CBF5C], sizeof(SoundBuffer[0]));
        fn_802BCE20();
    }
    lbl_804CBF50 = 1;
    return 1;
}
}
