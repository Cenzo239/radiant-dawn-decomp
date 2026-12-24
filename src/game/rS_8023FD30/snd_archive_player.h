#ifndef RS_8023FD30_SND_ARCHIVE_PLAYER_H
#define RS_8023FD30_SND_ARCHIVE_PLAYER_H
#include "game/rS_8023FD30/types.h"

/* The player of the sound archive: sEffect in sndmgr.h, 0xEC bytes at lbl_8042E798 + 0x294. It is the game's own
   class, derived from nw4r::snd::SoundArchivePlayer, with three values for all sounds behind it. Its class table is
   lbl_80391840, one table for both bases of the library's class (the second part starts at +0x14).

   The original file includes nw4r's snd_SoundArchivePlayer.h. The game's sources do not see the library's headers,
   so this one repeats what the class table and the names of the functions depend on: the bases, the virtual
   functions in their order with their types, and the size of the library's class.

   `inline` without a body marks a virtual function whose code the original has in the game's file. Those of the
   object's own table are in fn_8025EEF0.cpp under their symbols.txt names, at the places where the compiler put
   them; with a body in the class it would write them a second time, behind everything else. The table comes with
   the constructor call in fn_8025EBF0.cpp, whose symbol map ties the names together, and with it three thunks
   (fn_8025F3B8, fn_8025F3C0, fn_8025F3C8), the last functions of the original file: they subtract the offset of the
   second base from `this`. The library's own table of SoundArchivePlayer uses the first two. The names of the
   game's class and of its functions are guesses. */

namespace nw4r {
namespace db {
void Panic(const char* pFile, int line, const char* pMessage, ...);            /* fn_8029C20C */
}

namespace snd {

class SoundHandle;

/* The archive itself, sGroups in sndmgr.h */
class SoundArchive {
public:
    unsigned long ConvertLabelStringToSoundId(const char* pLabel) const;       /* fn_802AD3B0 */
};

namespace detail {
/* Told when sound data goes away; the node of the manager's list comes first. */
class DisposeCallback {
public:
    void* mNext;
    void* mPrev;
    virtual inline ~DisposeCallback();                                         /* vptr at +0x08 */
    virtual void InvalidateData(const void* pStart, const void* pEnd) = 0;
    virtual void InvalidateWaveData(const void* pStart, const void* pEnd) = 0;
};
}

class SoundStartable {
public:
    enum StartResult { START_SUCCESS };                                        /* and the errors, not used here */
    struct StartInfo;
    virtual inline ~SoundStartable();
    virtual StartResult detail_SetupSound(SoundHandle* pHandle, unsigned long id, bool hold, const StartInfo* pStartInfo) = 0;
    virtual unsigned long detail_ConvertLabelStringToSoundId(const char* pLabel) = 0;
};

class SoundArchivePlayer : public detail::DisposeCallback, public SoundStartable {   /* second vptr at +0x0C */
public:
    SoundArchivePlayer();                                                      /* fn_802AEFEC */
    virtual ~SoundArchivePlayer();                                             /* fn_802AF300 */
    virtual void InvalidateData(const void* pStart, const void* pEnd);         /* fn_802B11E4 */
    virtual void InvalidateWaveData(const void* pStart, const void* pEnd);     /* fn_802B1238 */
    virtual inline unsigned long detail_ConvertLabelStringToSoundId(const char* pLabel);   /* fn_8025F238 */
    virtual StartResult detail_SetupSound(SoundHandle* pHandle, unsigned long id, bool hold, const StartInfo* pStartInfo);   /* fn_802B00B0 */

    /* The body of detail_ConvertLabelStringToSoundId, for fn_8025F238. An inline function, because MWCC keeps the
       strings of one apart and puts them at the end of the file's .data: see snd_nw4r.h. */
    unsigned long ConvertLabel(const char* pLabel) {
        if (mSoundArchive == 0) {
            db::Panic("SoundArchivePlayer.h", 0xB4, "NW4R:Pointer must not be NULL (mSoundArchive)");
        }
        return mSoundArchive->ConvertLabelStringToSoundId(pLabel);
    }

private:
    const SoundArchive* mSoundArchive;                                         /* +0x10 */
    u8 mRest[0xE0 - 0x14];
};

}
}

class SndArchivePlayer : public nw4r::snd::SoundArchivePlayer {
public:
    SndArchivePlayer() : mVolume(1.0f), mMainSend(0.0f), mFxSend(0.0f) {}
    virtual inline ~SndArchivePlayer();                                        /* fn_8025F1D4 */
    virtual inline void SetVolume(f32 volume);                                 /* fn_8025F01C */
    virtual inline void SetMainSend(f32 send);                                 /* fn_8025F024 */
    virtual inline void SetFxSend(f32 send);                                   /* fn_8025F02C */
    virtual inline f32 GetVolume();                                            /* fn_8025F1AC */
    virtual inline f32 GetMainSend();                                          /* fn_8025F1B4 */
    virtual inline f32 GetFxSend();                                            /* fn_8025F1BC */

    f32 mVolume;                                                               /* +0xE0 */
    f32 mMainSend;                                                             /* +0xE4 */
    f32 mFxSend;                                                               /* +0xE8 */
};

#endif
