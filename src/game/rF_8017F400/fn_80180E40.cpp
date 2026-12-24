/* The process that owns the event arrows and what the script commands (fn_80180FC4.cpp) use of it: the end of the
 * original file 0x8017FDC8..0x80180FC4. */
#include "game/rF_8017F400/types.h"

extern "C" {

typedef struct TrackOwner {
    u8 pad[0x30];
    Track* tracks; /* 0x30, new Track[8] */
} TrackOwner;

extern void fn_80180CBC(TrackOwner* o);
extern void fn_80180D0C(TrackOwner* o);
extern void fn_80180D24(TrackOwner* o);
extern void* fn_80083B84(void* cls);          /* find process instance by class */
#if TARGET_PC
extern FE10_PROTO void* fn_80081050(void* cls, p32arg); /* create process instance */
#else
extern void* fn_80081050(void* cls, int arg); /* create process instance */
#endif
extern void fn_800846BC(void* cls);

extern void* lbl_80387CD0[9]; /* process class descriptor for TrackOwner */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off /* the name is an object of its own, in front of the pool of the functions */
#pragma readonly_strings on
/* script of the process: it lives until fn_80180FB8 ends it */
void* lbl_80387CD0[] = {
    (void*)0x2003, (void*)"E_EventArrowManager", /* name */
    (void*)0x200F, (void*)fn_80180CBC,           /* call: make the tracks */
    (void*)0x2004, (void*)fn_80180D0C,           /* call when the process ends: delete them */
    (void*)0x201A, (void*)fn_80180D24,           /* call every frame: update and draw them */
    0,
};
#pragma pop
#endif

static inline TrackOwner* GetTrackOwner(void)
{
    TrackOwner* o = (TrackOwner*)fn_80083B84(lbl_80387CD0);
    if (o == NULL) {
        o = (TrackOwner*)fn_80081050(lbl_80387CD0, 3);
    }
    return o;
}

Track* fn_80180E40(int idx)
{
    return &GetTrackOwner()->tracks[idx];
}

static inline BOOL Track_IsDone(Track* t)
{
    return t->unk10 >= t->unk18;
}

static inline BOOL AllTracksDone(TrackOwner* o)
{
    for (int i = 0; i < 8; i++) {
        Track* t = &o->tracks[i];
        if (!Track_IsDone(t)) {
            return FALSE;
        }
    }
    return TRUE;
}

/* any track still running? */
BOOL fn_80180E9C(void)
{
    TrackOwner* o = (TrackOwner*)fn_80083B84(lbl_80387CD0);
    if (o == NULL) {
        return FALSE;
    }
    if (AllTracksDone(o)) {
        return FALSE;
    }
    return TRUE;
}

void fn_80180FB8(void)
{
    fn_800846BC(lbl_80387CD0);
}

}
