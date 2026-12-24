/* main (800227D4): program entry. The language read sits in an inline (GetLanguage): written in place it
 * adds one interfering temporary, which rotates the four saved registers.
 *
 * The data of the original file (.text 0x80022698-0x800231C0) is defined here, except the heap size
 * lbl_804CCC90 (fn_80023170.cpp). fn_80022700 stands here too: its string is the first one of the pool. */
#include "game/rA_800068A0/types.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80361098) */

extern "C" {
struct C4 { u8 r, g, b, a; };
struct OSThr { u8 x0[0x318]; }; /* OSThread of the SDK */

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern OSThr lbl_803BFBE0;
extern OSThr lbl_803BFEF8;
extern OSThr lbl_803C0210;
extern char lbl_803C7D40[0x40];
extern char lbl_803C7D80[0x20];
extern u8 lbl_803C7DA0[0x1000];
extern u8 lbl_804CB0F0;
extern OSThr* lbl_804CB0F4;
extern u8 lbl_804CB0F8;
extern const char* lbl_80378918[];
#else
/* ---- .bss 0x803BFBE0-0x803C8DA0: the threads that main starts and their stacks ---- */

OSThr lbl_803BFBE0; /* runs fn_800226A8 */
OSThr lbl_803BFEF8; /* runs fn_80022700 */
OSThr lbl_803C0210; /* runs fn_80022CCC */
#endif
static u8 sStack0[0x1800];
static u8 sStack1[0x4000];
static u8 sStack2[0x2000]; /* of the idle function, fn_800227BC */

#if !TARGET_PC
/* Aligned objects: the code does not address them through the base of the others. */
char lbl_803C7D40[0x40] __attribute__((aligned(32))); /* emptied by main; nothing else uses it */
char lbl_803C7D80[0x20] __attribute__((aligned(32))); /* a placeholder name; nothing reads it */
u8 lbl_803C7DA0[0x1000] __attribute__((aligned(32))); /* stack of lbl_803C0210 */

/* ---- .sbss 0x804CB0F0-0x804CB100 ---- */

u8 lbl_804CB0F0;     /* set by fn_80022CCC while the drive has an error: main stops until it is clear */
OSThr* lbl_804CB0F4; /* the thread of main: suspended meanwhile, fn_80022CCC resumes it */
u8 lbl_804CB0F8;     /* set by fn_80022700 when the static sounds are loaded; fn_8002274C waits for it */

/* ---- .data 0x80378918-0x80378934; the jump table of fn_80022CCC follows ---- */

#pragma push
#pragma pool_strings off /* the file names stand before the pool (0x80361008-0x80361098) */
/* Sound data file of each language */
const char* lbl_80378918[7] = {
    "Sound/sound_data.cms", "Sound/sound_data_en.cms", "Sound/sound_data_de.cms", "Sound/sound_data_fr.cms",
    "Sound/sound_data_sp.cms", "Sound/sound_data_it.cms", "Sound/sound_data_en.cms",
};
#pragma pop
#endif

extern volatile u32 lbl_804CB5F4;
extern u32 lbl_804CB700;
extern const u32 lbl_804CCC90;
struct Lang { u8 x0[0x1BC8]; s8 lang; };
class Vm {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual u32 v48();
};
extern OSThr* fn_8031F69C(void);
extern u32 SCCheckStatus(void);
extern void fn_80318A80(void);
extern void fn_8008BDDC(void);
extern void fn_800CDF54(const char*);
extern u8 fn_803257F0(void);
extern void fn_801D09E8(int);
extern void fn_8033161C(int);
extern void fn_80331670(int);
extern void fn_8007A528(void);
extern void fn_8008A120(void);
extern void fn_8031FC48(OSThr*, void*, int, void*, int, int, int);
extern void fn_803202B0(OSThr*);
extern void fn_800226A8(void);
extern void fn_80022CCC(void);
extern void fn_800227BC(void);
extern void fn_8008AEA8(void);
extern void DVDSetAutoFatalMessaging(int);
extern void fn_8001E44C(void);
extern void fn_80011E0C(void);
extern void fn_80076C28(void);
extern void fn_8023F0C8(u32);
extern void fn_8017FCE0(void);
extern void fn_800C9EB8(void);
extern Lang* fn_8024BC94(void);
extern void fn_8024CF4C(const char*);
extern void fn_8028B720(void);
extern void fn_800CDB98(void);
extern char* strcpy(char*, const char*);
extern u32 OSGetTick(void);
extern void fn_80089AA8(u32);
extern void fn_80089EC8(u32);
extern void fn_80246100(void);
extern void fn_80080F18(void);
extern void fn_80089A98(void);
extern void fn_80053DAC(void);
extern void fn_803208BC(void*, int, void*, int);
extern void fn_800C9084(void);
extern void fn_800C9EC0(void);
extern void fn_8007DF58(int);
extern void fn_8007E00C(f32, f32, f32, f32);
extern void fn_801D0868(void);
extern void fn_8024CF54(const char*, const char*);
extern void fn_80257340(const char*, int);
extern void fn_8028B84C(void);
extern void fn_800CDF7C(const char*);
extern void fn_800CDF44(void);
extern void fn_8007F7E0(void);
extern void fn_80320548(OSThr*);
extern Vm* fn_8028BACC(void);
extern void fn_8028BBD0(int, int);
extern void fn_80011B58(int);
extern void fn_80083B58(int);
extern void fn_8023550C(void);
extern void fn_8002230C(void);
extern C4 fn_8002177C(void);
extern void fn_80304C74(C4, u32);
extern void fn_80021FE8(int);
extern void fn_8001084C(int);
extern void fn_8000FF74(int);
extern void fn_8007F874(void);
extern void fn_8001093C(int);
extern void fn_800100C8(int);
extern void fn_8007B2F4(void);
extern void fn_802355D4(void);
extern void fn_80011D50(void);
extern void fn_8017FA40(void);
extern void fn_8008A15C(void);
extern int fn_80257628(const char*);
extern void fn_80257CC8(void);
extern void fn_80330018(void);
static inline int GetLanguage(void) { return fn_8024BC94()->lang; }

/* Sound thread: waits until the static sounds are loaded, then updates the sound system every frame while bit
 * 0x100000 of lbl_804CB700 is clear. */
void fn_80022700(void) {
    while (fn_80257628("SND_GROUP_STATIC") == 0) {
        fn_80330018();
    }
    lbl_804CB0F8 = 1;
    while (1) {
        if (!(lbl_804CB700 & 0x100000)) {
            fn_80257CC8();
        }
        fn_80330018();
    }
}

int main(void) {
    lbl_804CB0F4 = fn_8031F69C();
    while (SCCheckStatus() == 1) {
    }
    fn_80318A80();
    fn_8008BDDC();
    fn_800CDF54("\x83\x56\x83\x58\x83\x65\x83\x80\x8B\x4E\x93\xAE\x8A\x4A\x8E\x6E"); /* "system start: begin" */
    fn_801D09E8(fn_803257F0() == 1);
    fn_8033161C(1);
    fn_80331670(2);
    fn_8007A528();
    fn_8008A120();
    fn_8031FC48(&lbl_803BFBE0, (void*)fn_800226A8, 0, sStack0 + sizeof(sStack0), 0x1800, 3, 1);
    fn_803202B0(&lbl_803BFBE0);
    fn_8008AEA8();
    DVDSetAutoFatalMessaging(0);
    fn_8031FC48(&lbl_803C0210, (void*)fn_80022CCC, 0, lbl_803C7DA0 + 0x1000, 0x1000, 0x10, 1);
    fn_803202B0(&lbl_803C0210);
    fn_8001E44C();
    fn_80011E0C();
    fn_80076C28();
    fn_8023F0C8(lbl_804CCC90);
    fn_8017FCE0();
    fn_800C9EB8();
    fn_8024CF4C(lbl_80378918[GetLanguage()]);
    fn_8028B720();
    fn_800CDB98();
    lbl_803C7D40[0] = 0;
    strcpy(lbl_803C7D80, "\x96\xBC\x96\xB3\x82\xB5"); /* "nameless" */
    fn_80089AA8(OSGetTick());
    fn_80089EC8(OSGetTick());
    fn_80246100();
    fn_80080F18();
    fn_80089A98();
    fn_80053DAC();
    fn_803208BC((void*)fn_800227BC, 0, sStack2 + sizeof(sStack2), 0x2000);
    fn_800C9084();
    fn_800C9EC0();
    fn_8007DF58(0);
    fn_8007E00C(1.0f, 0.99f, 0.01f, 0.0f);
    fn_801D0868();
    lbl_804CB0F8 = 0;
    fn_8024CF54(lbl_80378918[GetLanguage()], "Sound/sound_us.brsar");
    fn_80257340("SND_GROUP_STATIC", 0x10000);
    fn_8031FC48(&lbl_803BFEF8, (void*)fn_80022700, 0, sStack1 + sizeof(sStack1), 0x4000, 0x10, 1);
    fn_803202B0(&lbl_803BFEF8);
    fn_8028B84C();
    fn_800CDF7C("\x83\x56\x83\x58\x83\x65\x83\x80\x8B\x4E\x93\xAE\x8A\xAE\x97\xB9"); /* "system start: done" */
    fn_800CDF44();
    fn_8007F7E0();
    while (1) {
        while (lbl_804CB0F0 != 0) {
            fn_80320548(fn_8031F69C());
        }
        {
            Vm* v = fn_8028BACC();
            if (v != 0) {
                fn_8028BBD0((v->v48() >> 17) & 1, 1);
            }
        }
        if (lbl_804CB5F4 & 2) {
            lbl_804CB5F4 &= ~2;
            fn_80011B58(0);
        } else {
            fn_80083B58(1);
            fn_8023550C();
            fn_80083B58(5);
            fn_8002230C();
            fn_80304C74(fn_8002177C(), 0xFFFFFF);
            fn_80021FE8(0);
            fn_8001084C(0);
            fn_8000FF74(0);
            fn_8007F874();
            fn_8001093C(0);
            fn_800100C8(0);
            fn_80083B58(6);
            fn_80083B58(8);
            fn_80083B58(7);
            if (lbl_804CB5F4 & 4) {
                lbl_804CB5F4 &= ~4;
                lbl_804CB5F4 |= 2;
            }
        }
        fn_8007B2F4();
        fn_8007F7E0();
        fn_80083B58(2);
        fn_80083B58(3);
        fn_80083B58(4);
        fn_80021FE8(1);
        if (!(lbl_804CB5F4 & 2)) {
            fn_802355D4();
            fn_80011D50();
        }
        fn_8017FA40();
        fn_8008A15C();
    }
}
}
