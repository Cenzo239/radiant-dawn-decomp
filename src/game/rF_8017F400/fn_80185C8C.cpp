/* Class change: the music of the scene, and the files that nothing uses any more. */
#include "game/rF_8017F400/u_80185C8C.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036BCAC) */

extern "C" {

extern void fn_80251838(f32 vol, int ch, const char* name); /* play BGM */
extern void fn_8023FC00(void);

/* sound-channel object (C++ class, vtable at +0) */
class SoundChan {
public:
    virtual void v08();
    virtual void v0C();
    virtual BOOL isPlaying();        /* vtable +0x10 */
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void fadeOut(int ms);    /* vtable +0x24 */
};
extern SoundChan* fn_8024F3FC(int ch);

void fn_80185C8C(void)
{
    fn_80251838(0.0f, 3, "BGM_EVT_CLASS_CHANGE1");
}

/* fade out BGM channel 3 over 1s */
void fn_80185CA0(void)
{
    SoundChan* c = fn_8024F3FC(3);
    if (c != NULL && c->isPlaying()) {
        c->fadeOut(1000);
    }
}

void fn_80185D08(void)
{
    fn_8023FC00();
}

}
