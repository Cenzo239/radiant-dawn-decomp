#ifndef RS_8023FD30_AUDIO_H
#define RS_8023FD30_AUDIO_H
#include "game/rS_8023FD30/types.h"
#include "game/rS_8023FD30/sndlit.h"
#include "game/rS_8023FD30/sndclass.h"
#include "game/rS_8023FD30/sndvar.h"

/* Mutex-like object with virtual lock/unlock; the first member of the sound manager. */
class SndMutex {
public:
    virtual void lock();   /* +0x08 */
    virtual void v0C();
    virtual void unlock(); /* +0x10 */
    u8 pad[0x1FF0];
};

extern "C" {
extern SndMutex lbl_8042E798;
extern u8 lbl_8042F1B0[];
}

/* Scoped lock on the stack; SND_LOCK_TABLE (sndclass.h) stores its class table. */
struct SndLock {
    void* vt;
    SndMutex* m;
    SndLock(SndMutex& x) {
        SND_LOCK_TABLE(this);
        m = &x;
        x.lock();
    }
    ~SndLock() {
        SND_LOCK_TABLE(this);
        m->unlock();
    }
};

#endif
