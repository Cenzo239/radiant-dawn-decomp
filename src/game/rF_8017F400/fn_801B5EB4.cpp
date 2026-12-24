/* fn_801B5EB4: draw a text line with a scissor mode (0 none, 1..3 the fn_801B5E3C family) and a palette colour.
 * It is the first function of the unit list's original file (0x801B5EB4-0x801BC88C), so that file's first data is here. */
#include "game/rF_8017F400/types.h"
extern "C" {
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int);
#else
extern void fn_8007E174(int, int);
#endif
extern void fn_8007E7DC(int);
extern void fn_8007E7B4(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E74C(ptr32<const void>, ptr32<const void>);
#else
extern void fn_8007E74C(void*, void*);
#endif
extern void fn_800800D4(int);
extern void fn_80080330(f32, f32);
extern u8* fn_800CD204(int);
extern void fn_80080508(GXColor);
extern void fn_80080B00(int, GXColor, f32);
extern void fn_80080C24(const char*);
extern void fn_80080308(void);
extern void fn_801B5E3C(void);
extern void fn_801B5E50(void);
extern void fn_801B5E64(void);
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern GXColor lbl_804CF2C0;
#else
#pragma push
#pragma readonly_strings on /* the suffixes are .sdata2 (0x804CF2A8..), the names of the scripts .rodata (0x8036DE70..) */

/* Suffix of the list's texture file (window/butai%s.cms) by language number (fn_80244D88, always 1 in this version):
 * Japanese, English, German, French, Spanish, Italian, and Dutch, which takes the English file. */
const char* lbl_80389528[8] = { "", "_E", "_D", "_F", "_S", "_I", "_E", 0 };

/* Scripts of the unit list's processes, which fn_801BA1B8..fn_801BA584 in fn_801B603C.cpp make (format:
 * rJ_800799AC/NOTES.md). The lower half of a command word is the opcode, the upper half an argument:
 *   0x2003 name of the process          0x2004 callback at its end
 *   0x200F call                         0x2014 wait while the call returns nonzero
 *   0x201A call every frame, until fn_80083B78 stops it or fn_80083DC4 jumps to a label
 *   0x1001 label                        0x100C goto
 *   0x2010 goto if the call returns nonzero
 *   0x100A wait one frame, or for the child process
 *   0x2102 screen fade: argument 2 in, 3 out, 7 from the last picture to the new one; its time in milliseconds
 *   0x1104 wait for the end of the fade
 *   0      end */
extern void fn_801BA0D8(void*); /* opens the unit window for the unit at the cursor */
extern int fn_801C6E78(void);   /* is that window open? */
extern void fn_801BA158(void*); /* moves the cursor to the unit it showed last, draws the list again */
/* the unit window, opened from the list */
void* lbl_80389548[10] = {
    (void*)0x2003, (void*)"E_UnitListXinfo",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801BA0D8,
    (void*)0x2014, (void*)fn_801C6E78,
    (void*)0x200F, (void*)fn_801BA158,
    0,
};

extern BOOL fn_800C7FA0(void);  /* is the screen faded out? */
extern void fn_801B7808(void*); /* asks for the list's texture file */
extern BOOL fn_801B7874(void*); /* is it still being read? */
extern void fn_80068C58(void);  /* volume of sound channel 2 down: the map is hidden */
extern void fn_80068C08(void);  /* and up again */
extern void fn_801930DC(void);  /* hides the key help */
extern void fn_80185C7C(void*); /* menu background */
extern void fn_801B9CEC(void*); /* frees the list */
extern void fn_801B78F0(void*); /* builds it */
extern void fn_801B8DB4(void*); /* label 1: keys on the units */
extern void fn_801B8B84(void*); /* label 2: scrolls up one row */
extern void fn_801B8B1C(void*); /* label 3: scrolls down one row */
extern void fn_801B8BEC(void*); /* label 4: slides to the page before */
extern void fn_801B8CD0(void*); /* label 5: slides to the next page */
extern void fn_801B9384(void*); /* label 6: goes to the column headings, */
extern void fn_801B9454(void*); /*          keys on them, */
extern void fn_801B9C20(void*); /*          goes back to the units */
extern void fn_801BA1B8(void*); /* label 7: makes E_UnitListXinfo */
extern void fn_801BA420(void*); /* label 8: answer to the question of fn_801B8DB4; label 0 closes the list */
/* the list over the map (fn_801BA1C8), and the one that sets the battle animations of the units (fn_801BA354) */
void* lbl_80389570[63] = {
    (void*)0x2003, (void*)"E_UnitList",
    (void*)0x100A,
    (void*)0x92010, (void*)fn_800C7FA0,
    (void*)0x32102, (void*)200,
    (void*)0x91001,
    (void*)0x200F, (void*)fn_801B7808,
    (void*)0x2014, (void*)fn_801B7874,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80068C58,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x2004, (void*)fn_801B9CEC,
    (void*)0x200F, (void*)fn_801B78F0,
    (void*)0x22102, (void*)200,
    (void*)0x1104,
    (void*)0x11001,
    (void*)0x201A, (void*)fn_801B8DB4,
    (void*)0x31001,
    (void*)0x201A, (void*)fn_801B8B1C,
    (void*)0x1100C,
    (void*)0x21001,
    (void*)0x201A, (void*)fn_801B8B84,
    (void*)0x1100C,
    (void*)0x41001,
    (void*)0x201A, (void*)fn_801B8BEC,
    (void*)0x51001,
    (void*)0x201A, (void*)fn_801B8CD0,
    (void*)0x61001,
    (void*)0x200F, (void*)fn_801B9384,
    (void*)0x201A, (void*)fn_801B9454,
    (void*)0x200F, (void*)fn_801B9C20,
    (void*)0x1100C,
    (void*)0x71001,
    (void*)0x200F, (void*)fn_801BA1B8,
    (void*)0x100A,
    (void*)0x1100C,
    (void*)0x1001,
    (void*)0x32102, (void*)200,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80068C08,
    (void*)0x22102, (void*)200,
    0,
};
/* the list on the menu background, after the caller has faded the screen out (fn_801BA39C, fn_801BA3D8) */
void* lbl_8038966C[59] = {
    (void*)0x2003, (void*)"E_UnitListWithoutFade",
    (void*)0x200F, (void*)fn_801B7808,
    (void*)0x2014, (void*)fn_801B7874,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80068C58,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x2004, (void*)fn_801B9CEC,
    (void*)0x200F, (void*)fn_801B78F0,
    (void*)0x200F, (void*)fn_80185C7C,
    (void*)0x22102, (void*)50,
    (void*)0x1104,
    (void*)0x11001,
    (void*)0x201A, (void*)fn_801B8DB4,
    (void*)0x31001,
    (void*)0x201A, (void*)fn_801B8B1C,
    (void*)0x1100C,
    (void*)0x21001,
    (void*)0x201A, (void*)fn_801B8B84,
    (void*)0x1100C,
    (void*)0x41001,
    (void*)0x201A, (void*)fn_801B8BEC,
    (void*)0x1100C,
    (void*)0x51001,
    (void*)0x201A, (void*)fn_801B8CD0,
    (void*)0x1100C,
    (void*)0x61001,
    (void*)0x200F, (void*)fn_801B9384,
    (void*)0x201A, (void*)fn_801B9454,
    (void*)0x200F, (void*)fn_801B9C20,
    (void*)0x1100C,
    (void*)0x71001,
    (void*)0x200F, (void*)fn_801BA1B8,
    (void*)0x100A,
    (void*)0x1100C,
    (void*)0x1001,
    (void*)0x32102, (void*)50,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80068C08,
    0,
};
/* the list where the units for a battle are chosen (fn_801BA544, fn_801BA584) */
void* lbl_80389758[60] = {
    (void*)0x2003, (void*)"E_SallyList",
    (void*)0x200F, (void*)fn_801B7808,
    (void*)0x2014, (void*)fn_801B7874,
    (void*)0x72102, (void*)200,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80068C58,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x2004, (void*)fn_801B9CEC,
    (void*)0x200F, (void*)fn_801B78F0,
    (void*)0x11001,
    (void*)0x201A, (void*)fn_801B8DB4,
    (void*)0x31001,
    (void*)0x201A, (void*)fn_801B8B1C,
    (void*)0x1100C,
    (void*)0x21001,
    (void*)0x201A, (void*)fn_801B8B84,
    (void*)0x1100C,
    (void*)0x41001,
    (void*)0x201A, (void*)fn_801B8BEC,
    (void*)0x1100C,
    (void*)0x51001,
    (void*)0x201A, (void*)fn_801B8CD0,
    (void*)0x1100C,
    (void*)0x61001,
    (void*)0x200F, (void*)fn_801B9384,
    (void*)0x201A, (void*)fn_801B9454,
    (void*)0x200F, (void*)fn_801B9C20,
    (void*)0x1100C,
    (void*)0x71001,
    (void*)0x200F, (void*)fn_801BA1B8,
    (void*)0x100A,
    (void*)0x1100C,
    (void*)0x81001,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801BA420,
    (void*)0x1100C,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_80068C08,
    (void*)0x72102, (void*)200,
    0,
};
#pragma pop
extern const GXColor lbl_804CF2C0;
const GXColor lbl_804CF2C0 = { 0, 0, 0, 0xFF }; /* opaque black; in .sdata2 right before this function's 300.0f */
#endif
static inline void SetCol(u8* p) { fn_80080508(*(GXColor*)p); }
void fn_801B5EB4(int mode, int col, const char* s, f32 x, f32 y) {
    if (s == 0) return;
    fn_8007E154();
    fn_8007E4E4(x, y, 300.0f, 1.0f);
    fn_8007E174(0, 0x13);
    fn_8007E7DC(0xFF);
    switch (mode) {
    case 1: fn_8007E74C((void*)fn_801B5E50, 0); break;
    case 2: fn_8007E74C((void*)fn_801B5E3C, 0); break;
    case 3: fn_8007E74C((void*)fn_801B5E64, 0); break;
    case 0: fn_8007E7B4(); break;
    }
    fn_8007E164();
    fn_800800D4(5);
    fn_80080330(0.0f, 0.0f);
    SetCol(fn_800CD204((u8)col));
    fn_80080B00(1, lbl_804CF2C0, 1.0f);
    fn_80080C24(s);
    fn_80080308();
}
}
