/* Exact: fn_80258C70, the update method of the 3D sound player class (vtable lbl_80391180, slot
   +0xBC): the base class's update (fn_80259718, inlined here) and then low-pass, main send and
   effect send again with a distance term.
   The registers come from writing it as the classes the original seems to have had, with no named
   float locals for the mix values:
   - every config value goes through a small getter of the config struct (`cfg->getPan() + pan()`),
     and each handle call takes the whole expression;
   - the two pow calls sit in a one-line float wrapper (`semitoneRatio`), so each branch rounds;
   - the distance terms are inlines that return the product, which also keeps the multiply out of
     an fmadds; the distance rate itself is computed in the function, not in an inline.
   The same `update` with lbl_804CAAC4 as the minimum gives fn_8025B218 exactly.
   ...bss.0 = lbl_8042E798 (fn_80258C70.symbols.json).
   The callees are library functions: fn_80295AA4 pow, fn_80312DB4 PSMTXMultVec, fn_80313508
   PSVECMag, and nw4r::snd::detail::BasicSound's fn_802A1E30 StartPrepared, fn_802A2F5C SetVolume,
   fn_802A3000 SetPitch, fn_802A3008 SetPan, fn_802A3010 SetSurroundPan, fn_802A3018 SetLpfFreq,
   fn_802A3020 SetMainSend, fn_802A305C SetFxSend. */
#include "game/rS_8023FD30/sndmgr.h"

struct Vec3 {
    f32 x, y, z;
};

extern "C" {
double fn_80295AA4(double base, double exponent);
void fn_80312DB4(void* mtx, const Vec3* src, Vec3* dst);
f32 fn_80313508(const Vec3* v);
void fn_802A1E30(void* sound);
void fn_802A2F5C(void* sound, f32 volume, int frames);
void fn_802A3000(void* sound, f32 pitch);
void fn_802A3008(void* sound, f32 pan);
void fn_802A3010(void* sound, f32 pan);
void fn_802A3018(void* sound, f32 freq);
void fn_802A3020(void* sound, f32 send);
void fn_802A305C(void* sound, f32 send, int bus);
}

/* 2^e, rounded to float. */
static inline f32 semitoneRatio(f32 e) { return fn_80295AA4(2.0, e); }

/* A sound's configuration entry (fn_80076F54). */
struct SndCfg {
    const char* name;
    u8 pad04[4];
    u8 type;               /* +0x08 */
    u8 volume;             /* +0x09 */
    s16 bend;              /* +0x0A */
    s8 semitones;          /* +0x0C */
    s8 pan;                /* +0x0D */
    s8 surroundPan;        /* +0x0E */
    s8 lpf;                /* +0x0F */
    u8 pad10;
    s8 mainSend;           /* +0x11 */
    s8 fxSend;             /* +0x12 */
    s8 v13;
    u8 noSend;             /* +0x14 */
    u8 pad15[0x1E - 0x15];
    s8 lpfRate;            /* +0x1E the four rates are per unit of distance */
    u8 pad1F;
    s8 mainSendRate;       /* +0x20 */
    s8 fxSendRate;         /* +0x21 */

    f32 getVolume() const { return volume / 127.0f; }
    f32 getPitch() const {
        f32 st = semitones / 12.0f;
        if (bend >= 0) {
            return semitoneRatio(st * (bend / 8191.0f));
        }
        return semitoneRatio(st * (bend / 8192.0f));
    }
    f32 getPan() const { return 2.0f * (pan / 127.0f) - 1.0f; }
    f32 getSurroundPan() const {
        return 2.0f * (surroundPan >= 0 ? surroundPan / 127.0f : surroundPan / 128.0f);
    }
    f32 getLpf() const { return -(lpf / 127.0f); }
    f32 getMainSend() const { return (mainSend - 0x7F) / 127.0f; }
    f32 getFxSend() const { return fxSend / 127.0f; }

    f32 getLpfAt(f32 dist) const { return dist * -(lpfRate / 127.0f); }
    f32 getMainSendAt(f32 dist) const { return dist * (mainSendRate / 127.0f); }
    f32 getFxSendAt(f32 dist) const { return dist * (fxSendRate / 127.0f); }
};

/* The effect object at lbl_8042E798 + 0x294: volume and send faders. */
class SndMix {
public:
    u8 pad[8];
    virtual void u08();
    virtual void u0C();
    virtual void u10();
    virtual void u14();
    virtual void u18();
    virtual void u1C();
    virtual void u20();
    virtual void u24();
    virtual void u28();
    virtual void u2C();
    virtual void u30();
    virtual void u34();
    virtual void u38();
    virtual f32 volume();      /* +0x3C */
    virtual f32 mainSend();    /* +0x40 */
    virtual f32 fxSend();      /* +0x44 */
};

/* nw4r::snd::SoundHandle */
struct SoundHandle {
    void* sound;

    void StartPrepared() { if (sound) fn_802A1E30(sound); }
    void SetVolume(f32 v, int frames) { if (sound) fn_802A2F5C(sound, v, frames); }
    void SetPitch(f32 v) { if (sound) fn_802A3000(sound, v); }
    void SetPan(f32 v) { if (sound) fn_802A3008(sound, v); }
    void SetSurroundPan(f32 v) { if (sound) fn_802A3010(sound, v); }
    void SetLpfFreq(f32 v) { if (sound) fn_802A3018(sound, v); }
    void SetMainSend(f32 v) { if (sound) fn_802A3020(sound, v); }
    void SetFxSend(int bus, f32 v) { if (sound) fn_802A305C(sound, v, bus); }
};

class SndPlayer3D;
typedef void (*SndCallback)(SndPlayer3D*);
struct FlagSet {
    u32 pad;
    u32 w[1];
};
extern "C" {
extern SndCallback lbl_804CBFF4;
extern f32 lbl_804CAACC;
extern FlagSet lbl_804CBFE8;
}

static inline u32 testFlag(SndLockable& m, u32 n) {
    m.lock();
    const u32* p = lbl_804CBFE8.w;
    while (n >= 32) {
        p++;
        n -= 32;
    }
    u32 r = (*p & (1 << n)) != 0;
    m.unlock();
    return r;
}

static inline SndCallback getCallback(SndLockable& m) {
    m.lock();
    SndCallback cb = lbl_804CBFF4;
    m.unlock();
    return cb;
}

static inline f32 getFader(SndFader& f) {
    sMutex.lock();
    f32 v = f.cur;
    sMutex.unlock();
    return v;
}

/* nw4r::snd::Sound3DListener, its matrix first */
static inline u8* getListener() {
    sMutex.lock();
    u8* p = sPad098;
    sMutex.unlock();
    return p;
}

static inline const f32& Max(const f32& a, const f32& b) { return a < b ? b : a; }

class SndPlayer3D {
public:
    virtual void destroy(int);
    virtual void v0C();
    virtual int isActive();    /* +0x10 */
    virtual void v14();
    virtual int isReady();     /* +0x18 */
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void setA(s32);    /* +0x28 */
    virtual void v2C();
    virtual void v30();
    virtual int canSetB();     /* +0x34 */
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual f32 fade();        /* +0x64 */
    virtual void v68();
    virtual f32 pitch();       /* +0x6C */
    virtual f32 pan();         /* +0x70 */
    virtual f32 surroundPan(); /* +0x74 */
    virtual f32 lpf();         /* +0x78 */
    virtual void v7C();
    virtual f32 mainSend();    /* +0x80 */
    virtual f32 fxSend();      /* +0x84 */
    virtual f32 randomPitch(); /* +0x88 */
    virtual f32 randomVolume(); /* +0x8C */
    virtual f32 v90();
    virtual void v94();
    virtual int remaining();   /* +0x98 */
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual const Vec3& position(); /* +0xB4 */

    void* groups;
    SndMix* mix;
    SndCfg* cfg;
    u8 pad10[0x48];
    s32 delay;                 /* +0x58 */
    SoundHandle handle;        /* +0x5C */

    void update();
};

/* The base class's update: fn_80259718. */
inline void SndPlayer3D::update() {
    SndGuard g(sMutex);
    if (!isReady() || !isActive()) {
        return;
    }
    if (!canSetB()) {
        if (testFlag(sMutex, 0) || testFlag(sMutex, 2)) {
            setA(0);
        }
    }
    if (remaining() > 0) {
        delay = delay - 16.666666f;
        if (delay <= 0) {
            {
                SndGuard g2(sMutex);
                if (getCallback(sMutex)) {
                    getCallback(sMutex)(this);
                }
            }
            handle.StartPrepared();
        }
    }
    handle.SetVolume(Max(lbl_804CAACC, fade() + randomVolume()) * (mix->volume() * cfg->getVolume()), 0);
    handle.SetPitch(randomPitch() * (cfg->getPitch() * pitch()));
    handle.SetPan(cfg->getPan() + pan());
    handle.SetSurroundPan(cfg->getSurroundPan() + surroundPan());
    handle.SetLpfFreq(cfg->getLpf() + lpf());
    if (cfg->noSend != 1) {
        handle.SetMainSend(mainSend() + (mix->mainSend() + cfg->getMainSend()));
        handle.SetFxSend(0, fxSend() + (mix->fxSend() + cfg->getFxSend()));
        handle.SetFxSend(1, fxSend() + (mix->fxSend() + cfg->getFxSend()));
    } else {
        handle.SetMainSend(0.0f);
        handle.SetFxSend(0, 0.0f);
        handle.SetFxSend(1, 0.0f);
    }
}

extern "C" void fn_80258C70(SndPlayer3D* p) {
    SndGuard g(sMutex);
    if (!p->isReady() || !p->isActive()) {
        return;
    }
    p->update();

    /* Distance past the listener's full-volume radius, in units of its unit distance. */
    u8* listener = getListener();
    Vec3 pos;
    fn_80312DB4(listener, &p->position(), &pos);
    f32 d = fn_80313508(&pos);
    f32 dist = d - getFader(sFader9EC);
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    dist /= getFader(sFaderA00);

    p->handle.SetLpfFreq(p->lpf() + (p->cfg->getLpf() + p->cfg->getLpfAt(dist)));
    if (p->cfg->noSend != 1) {
        p->handle.SetMainSend(p->mainSend() + (p->cfg->getMainSendAt(dist) + (p->mix->mainSend() + p->cfg->getMainSend())));
        p->handle.SetFxSend(0, p->fxSend() + (p->cfg->getFxSendAt(dist) + (p->mix->fxSend() + p->cfg->getFxSend())));
        p->handle.SetFxSend(1, p->fxSend() + (p->cfg->getFxSendAt(dist) + (p->mix->fxSend() + p->cfg->getFxSend())));
    }
}
