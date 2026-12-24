/* The game over screen ("E_GameOver", 0x8019FDC0..0x8019FF0C): the script of its process, the functions the script
 * calls and the one that starts it. */
#include "game/rF_8017F400/types.h"

#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036C9C4) */

extern "C" {

extern int fn_801D09F0(void);             /* is the screen wide? */
extern void* fn_800D433C(const char* id); /* read a picture */
#if TARGET_PC
extern FE10_PROTO void fn_800D4188(const char* id, p32arg);
#else
extern void fn_800D4188(const char* id, int x); /* show it */
#endif
extern void fn_800D42A0(const char* id); /* remove it */
extern void fn_802512C4(f32 ms);
extern void fn_80251838(f32 vol, int ch, const char* name); /* play BGM */
extern void fn_8018569C(void);
extern void fn_80192FC8(void);
extern void fn_80083B78(void* proc); /* next command of the script */
extern void fn_80252984(f32 ms);
extern void* fn_80081194(void* script, void* parent);
extern void fn_80068C58(void); /* volume of sound channel 2 down: the map is hidden */

class Pad {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual u32 getTrigger(); /* vtable +0x34 */
    virtual void v38();
    virtual u32 getRepeat();  /* vtable +0x3c */
    virtual void v40();
    virtual void v44();
    virtual u32 getHeld();    /* vtable +0x48 */
};
extern Pad* lbl_804CB5B8;

void fn_8019FDC0(void);
void fn_8019FE04(void);
void fn_8019FE6C(void* p);
void fn_8019FEC0(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80388A10[0x60];
#else
#pragma push
#pragma pool_strings off /* the name is an object of its own (lbl_8036C9B8), in front of the pool */
/* Script of the process: loads the picture while the map fades out, shows it, waits for a button, fades out, removes it.
   Commands: 0x2003 name, 0x200F call, 0x201A call every frame until fn_80083B78, 0x2102 screen fade (upper half 2 in,
   3 out; milliseconds), 0x1104 wait for its end, 0x1110 wait for the file reads, 0 end. */
void* lbl_80388A10[] = {
    (void*)0x2003, (void*)"E_GameOver",
    (void*)0x200F, (void*)fn_8019FDC0,
    (void*)0x32102, (void*)2000,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80068C58,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_8019FE04,
    (void*)0x22102, (void*)2000,
    (void*)0x1104,
    (void*)0x201A, (void*)fn_8019FE6C,
    (void*)0x32102, (void*)2000,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_8019FEC0,
    0,
};
#pragma pop
#endif

/* The picture's resource: RID_, the Japanese words for "game over" and, on a wide screen, "-" and the word for wide */
static inline const char* GameOverRID(void)
{
    return fn_801D09F0() ? "RID_\x83\x51\x81\x5B\x83\x80\x83\x49\x81\x5B\x83\x6F\x81\x5B-\x83\x8F\x83\x43\x83\x68"
                         : "RID_\x83\x51\x81\x5B\x83\x80\x83\x49\x81\x5B\x83\x6F\x81\x5B";
}

void fn_8019FDC0(void)
{
    fn_800D433C(GameOverRID());
    fn_802512C4(2000.0f);
}

void fn_8019FE04(void)
{
    fn_802512C4(0.0f);
    fn_80251838(0.0f, 0, "BGM_GAMEOVER1");
    fn_800D4188(GameOverRID(), 0);
    fn_8018569C();
    fn_80192FC8();
}

void fn_8019FE6C(void* p)
{
    if (lbl_804CB5B8->getHeld() & 0xC00) {
        fn_80083B78(p);
        fn_80252984(2000.0f);
    }
}

void fn_8019FEC0(void)
{
    fn_800D42A0(GameOverRID());
}

void* fn_8019FEFC(void* parent)
{
    return fn_80081194(lbl_80388A10, parent);
}

}
