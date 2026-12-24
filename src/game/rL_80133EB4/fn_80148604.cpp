/* Talk window: the process scripts, the texture of the windows and small accessors of the conversation
 * (link unit 80148604-8014CAEC). */
#include "game/rL_80133EB4/u_80148604.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369BBC) */

extern "C" {

extern void fn_800068EC(void* handle, const char* path, int flags);
extern void fn_8023F1A0(const char* path, int);
extern int fn_8023F880(const char* path);

/* the texture: takes it from the file, asks for the file, tests that the file is there */
void fn_80148604(void) { fn_800068EC(&lbl_804CB880, "window/talk.tpl", 0x80); }
void fn_80148618(void) { fn_8023F1A0("window/talk.tpl", 0x80); }
int fn_80148628(void) { return fn_8023F880("window/talk.tpl"); }

#if !TARGET_PC
/* The rest of the pool: messages of std::string functions that nothing here uses. The original file probably had its own
 * copies of these functions and the linker kept those of another file (fn_800250B0). This dead helper makes the strings
 * at their place (force_active off, so it is stripped; declared, so the generator keeps it). */
void fe10_string_pool_80148604(const char** p);
#pragma push
#pragma force_active off
void fe10_string_pool_80148604(const char** p) {
    p[0] = "basic_string: out_of_range";
    p[1] = "basic_string: length_error";
}
#pragma pop
#endif

/* the face of the speaker, 0 = none */
u8* fn_8014A4C8(Talk* t) {
    int i = t->cur200;
    if (i < 0) return 0;
    i = t->x19c[i];
    if (i < 0) return 0;
    return t->actor[i];
}

/* the window of the speaker */
void* fn_8014A578(Talk* t) {
    if (t->x1e8 != 0) return t->x21c[0];
    if (t->x240 == 0) return t->x21c[0];
    return t->x240;
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The constant of fn_8014CAE4, an inline function that the compiler wrote out at the end of the file, comes before the
 * name of E_Talk (.sdata2 0x804CE164). Dead helper as above. */
void fe10_sdata2_order_8014CAE4(void);
#pragma push
#pragma force_active off
void fe10_sdata2_order_8014CAE4(void) { volatile float f; f = 16.666666f; }
#pragma pop

/* The scripts and the virtual table follow the jump tables of fn_80149434 and fn_8014A6CC (.data 0x80386A98). */
#pragma push
#pragma pool_strings off /* the names of the processes are objects of their own */

void fn_80148B90(void);
void fn_80148D44(void);
void fn_8014B45C(void);
void fn_8014B4B4(void);
void fn_8014B544(void);
void fn_8014B558(void);
void fn_8014B5FC(void);
void fn_8014C8AC(PT* p);
void fn_8014C99C(void);

/* The conversation. fn_80083DC4 sends it to a label: 0 the text goes on, 1 a new layout, 2 the end, 3 the text waits */
void* lbl_80386A98[38] = {
    (void*)0x54911001,                 /* label 0x5491 */
    (void*)0x2003, (void*)"E_Talk",
    (void*)0x2004, (void*)fn_80148B90, /* at the end: closes everything */
    (void*)0x200F, (void*)fn_80148618, /* asks for the texture of the windows */
    (void*)0x2015, (void*)fn_80148628, /* until it is there */
    (void*)0x200F, (void*)fn_80148604,
    (void*)0x2005, (void*)fn_8014B45C, /* every frame: draws the windows */
    (void*)0x1001,                     /* label 0 */
    (void*)0x201A, (void*)fn_80148D44, /* every frame: a step of the text */
    (void*)0x200F, (void*)fn_8014B650, /* the rest of the text at once, then how it ends */
    (void*)0x4100C,                    /* goto 4 */
    (void*)0x11001,                    /* label 1 */
    (void*)0x200F, (void*)fn_8014B558, /* the screen fades out */
    (void*)0x1104,                     /* until it has */
    (void*)0x200F, (void*)fn_8014B5FC, /* opens the layout */
    (void*)0x100C,                     /* goto 0 */
    (void*)0x21001,                    /* label 2 */
    (void*)0x200F, (void*)fn_8014B4B4, /* the screen fades out */
    (void*)0x1104,
    (void*)0x200F, (void*)fn_8014B544, /* and comes back */
    (void*)0x4100C,                    /* goto 4 */
    (void*)0x31001,                    /* label 3 */
    (void*)0xFFFF101B,                 /* sleep = -1 */
    (void*)0x100B,                     /* stay */
    (void*)0x41001,                    /* label 4 */
    0,
};

/* The player skips the conversation */
void* lbl_80386B30[8] = {
    (void*)0x2003, (void*)"E_TalkAway",
    (void*)0x201A, (void*)fn_8014C8AC, /* the faces and windows fade out */
    (void*)0x8100A,                    /* 8 frames */
    (void*)0x200F, (void*)fn_8014C99C, /* sets the skip flags */
    0,
};

/* Virtual table of TalkPart. fn_800D43B8 (rK_800CF8BC/fn_800D2690.cpp) stores it; draw and free do nothing. */
void fn_80148998(TalkPart* part, int mode);
void fn_800D4534(TalkPart* part, int alpha);
void fn_800D4530(TalkPart* part);
TalkPartVt lbl_80386B50[1] = {{0, 0, fn_80148998, fn_800D4534, fn_800D4530}};
#pragma pop
#endif

/* takes the window of a face, unless the window belongs to a layout */
void fn_8014ADCC(Talk* t, int i) {
    if (t->x1e8 != 0) return;
    t->x240 = t->x21c[i];
}

/* face id of the speaker */
u8* fn_8014ADEC(Talk* t) { return &t->slots[t->cur200 * 0x18]; }

/* the screen comes back after a fade */
void fn_8014B544(void) { fn_800C835C(lbl_804181AC.x1f2, 0x320); }

void fn_8014C598(void) {}

/* the background */
void* fn_8014C828(void) { return lbl_804181AC.x14; }

void fn_8014C838(void) {}

} /* extern "C" */
