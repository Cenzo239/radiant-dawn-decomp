/* Exact: fn_8024CCF8, the sound thread's main loop (fn_8024CF54 starts it). It takes a command
   from the message queue, loads or drops a sound group on the sound heap and marks the command
   done.
   What the registers depend on:
   - sHeap has to be an object of the class itself (SndHeap in sndmgr.h says why).
   - the last locked block is an inline of its own: its lock reference ranks before the loop's
     locals.
   The statics are sndmgr.h's block: ...bss.0 = lbl_8042E798 (fn_8024CCF8.symbols.json).
   The callees are library functions: fn_8031D34C OSReceiveMessage, fn_802FAA84
   DVDGetDriveStatus, fn_802B107C SoundArchivePlayer::LoadGroup (nw4r::snd; sEffect is the
   player), and the ones SndHeap calls. */
#include "game/rS_8023FD30/sndmgr.h"

extern "C" {
int fn_8031D34C(void* queue, void* msg, int flags);
int fn_802FAA84(void);
int fn_802B107C(void* player, u32 group, SndHeap* heap, u32 blockSize);
}

static inline void finish(SndCmd* c, BOOL failed) {
    SndCmdLock& m = sCmdMutex;
    m.lock();
    if (c->cancel && !failed) {
        c->cancel = 0;
        c->busy = 1;
    }
    m.unlock();
}

#pragma use_lmw_stmw on
extern "C" void fn_8024CCF8(void*) {
    while (true) {
        SndCmd* msg;
        fn_8031D34C(sCmdQueue, &msg, 1);
        sCmdMutex.lock();
        SndCmd* c = msg;
        c->cancel = 1;
        sCmdMutex.unlock();
        BOOL failed = FALSE;
        switch ((s8)c->type) {
        case 2:
            c->result = sHeap.GetCurrentLevel();
            while (!fn_802B107C(&sEffect, c->id, &sHeap, c->arg)) {
                if (fn_802FAA84() != -1) {
                    sHeap.LoadState(c->result);
                } else {
                    failed = TRUE;
                    break;
                }
            }
            sHeap.SaveState();
            break;
        case 3:
            c->result = sHeap.GetCurrentLevel();
            sHeap.SaveState();
            break;
        case 4:
            sHeap.LoadState(c->result);
            break;
        case 5:
            sHeap.LoadState(c->result);
            c->result = sHeap.GetCurrentLevel();
            while (!fn_802B107C(&sEffect, c->id, &sHeap, c->arg)) {
                if (fn_802FAA84() != -1) {
                    sHeap.LoadState(c->result);
                } else {
                    failed = TRUE;
                    break;
                }
            }
            sHeap.SaveState();
            break;
        case 6:
            sHeap.LoadState(c->result);
            c->result = sHeap.GetCurrentLevel();
            sHeap.SaveState();
            break;
        }
        finish(c, failed);
    }
}
