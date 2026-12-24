/* video.cpp: the two steps of every frame of the screen position / width adjust menu: read the pad (fn_8008C300) and draw
 * (fn_8008C594). Names guessed.
 * The bodies are inline methods inside their class: each string literal of an inline method is a writable object of its
 * own, the last one of the method first (step() 0x80381388..0x80381437; draw() 0x80381438..0x803814CF). The short ones
 * of draw(), 0x804CA3D8..0x804CA43F, have a definition below. */
#include "game/rJ_800799AC/pad.h"
#include "game/rJ_800799AC/vi_adjust.h"
#include "game/rJ_800799AC/video.h"

struct C4 { u8 r, g, b, a; };
struct Tex { u8 d[0x20]; };
struct TexWH { Tex tex; u16 w, h; };
struct Opt { u8 pad[0xA]; s8 w; s8 x; s8 y; };

extern "C" {
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(void*, int);
void fn_800800D4(int);
#if TARGET_PC
FE10_PROTO void fn_80080910(ptr32<const void>, ptr32<const void>);
#else
void fn_80080910(void*, void*);
#endif
void fn_80080308(void);
void fn_8007E4E4(f32, f32, f32, f32);
void fn_8007E7DC(int);
void fn_80006A64(void*, Tex*, int);
u16 fn_80305DF8(Tex*);
u16 fn_80305E0C(Tex*);
void fn_80080388(f32, f32, f32, f32);
void fn_8007E720(f32);
const char* fn_800D0864(const char*);
int fn_80290DDC(char*, const char*, ...);
int fn_800CA3DC(f32, const char*, int);
void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
void fn_80080330(f32, f32);
void fn_80080508(C4);
void fn_80080C24(const char*);
void fn_800CB278(int, int, int, const char*, ...);
void fn_801C6D9C(char*, int, int, int);
void fn_80179214(void*);
void fn_8017918C(void*, int, int);
const char* fn_800CF3A4(void);
const char* fn_800CF470(void);
const char* fn_800CF6E0(void);
const char* fn_800CEC24(void);
const char* fn_800CECFC(void);
const char* fn_800CEB4C(void);
void fn_8008CA90(void);
void fn_80253EE4(const char* name, f32 vol);
Opt* fn_80060728(void*); /* the settings in the save data */
void fn_80083B78(void* p);
extern Pad* lbl_804CB5B8;
extern u8 lbl_803CAB38[];
extern const C4 lbl_804CD174;
}

static inline void save(s8 x, s8 y, s8 w) {
    Opt* o = fn_80060728(lbl_803CAB38);
    o->x = x;
    o->y = y;
    o->w = w;
}

/* The short strings of draw(), the last one of the method first. The original has them as literals, like the long ones.
 * Here they have a definition because of the object that stands behind them, lbl_804CA440 (fn_8008CD0C.cpp): the
 * compiler writes the literals of inline methods at the end of the file, after everything that has a definition. */
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_804CA3D8[5], lbl_804CA3E0[5], lbl_804CA3E8[5], lbl_804CA3F0[6];
extern char lbl_804CA3F8[5], lbl_804CA400[5], lbl_804CA408[5], lbl_804CA410[6];
extern char lbl_804CA418[5], lbl_804CA420[5], lbl_804CA428[5], lbl_804CA430[6];
extern char lbl_804CA438[3], lbl_804CA43C[3];
#else
/* sharpness */
char lbl_804CA3D8[] = "+%2d";
char lbl_804CA3E0[] = "-%2d";
char lbl_804CA3E8[] = " %2d";  /* the middle */
char lbl_804CA3F0[] = "%s %s"; /* symbol of the buttons (fn_800CF6E0) and name of the setting */
/* x */
char lbl_804CA3F8[] = "+%2d";
char lbl_804CA400[] = "-%2d";
char lbl_804CA408[] = " %2d";
char lbl_804CA410[] = "%s %s";
/* y */
char lbl_804CA418[] = "+%2d";
char lbl_804CA420[] = "-%2d";
char lbl_804CA428[] = " %2d";
char lbl_804CA430[] = "%s %s";

char lbl_804CA438[] = "%s"; /* title */
char lbl_804CA43C[] = "%s"; /* line above it */
#endif
}

struct AdjMenu : AdjProc {
    void step() {
        u32 press = lbl_804CB5B8->v48();
        u32 rep = lbl_804CB5B8->v3C();
        if (lbl_804CB600 > -20 && (rep & 0x100001)) {
            lbl_804CB600--;
            dirty = 1;
            fn_80253EE4("SFX_SYS_SCREEN_YOKO1", 0.0f);
        } else if (lbl_804CB600 < 20 && (rep & 0x200002)) {
            lbl_804CB600++;
            dirty = 1;
            fn_80253EE4("SFX_SYS_SCREEN_YOKO1", 0.0f);
        }
        if (lbl_804CB601 > -15 && (rep & 0x800008)) {
            lbl_804CB601--;
            dirty = 1;
            fn_80253EE4("SFX_SYS_SCREEN_TATE1", 0.0f);
        } else if (lbl_804CB601 < 15 && (rep & 0x400004)) {
            lbl_804CB601++;
            dirty = 1;
            fn_80253EE4("SFX_SYS_SCREEN_TATE1", 0.0f);
        }
        if (lbl_804CA3D4 > 14 && (rep & 0x4000000)) {
            lbl_804CA3D4--;
            dirty = 1;
            fn_80253EE4("SFX_SYS_SCREEN_BRIGHT1", 0.0f);
        } else if (lbl_804CA3D4 < 0x72 && (rep & 0x8000000)) {
            lbl_804CA3D4++;
            dirty = 1;
            fn_80253EE4("SFX_SYS_SCREEN_BRIGHT1", 0.0f);
        }
        if (press & 0x1000) {
            dirty = 1;
            lbl_804CB600 = 0;
            lbl_804CB601 = 0;
            lbl_804CA3D4 = 0x40;
        }
        if (press & 0x400) {
            save(lbl_804CB600, lbl_804CB601, lbl_804CA3D4);
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            fn_80083B78(this);
        } else if (press & 0x800) {
            Opt* o = fn_80060728(lbl_803CAB38);
            lbl_804CB600 = o->x;
            lbl_804CB601 = o->y;
            lbl_804CA3D4 = o->w;
            dirty = 1;
            fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
            fn_80083B78(this);
        }
    }

    void draw() {
        TexWH t;
        char buf[0x80];
        int w;
        int v;
        if (dirty) {
            fn_8007E154();
            fn_8007E174(0, 0x410);
            fn_8007E164();
            fn_800800D4(0xb);
            fn_80080910(fn_8008CA90, 0);
            fn_80080308();
            dirty = 0;
        }
        fn_8007E154();
        fn_8007E4E4(0.0f, 0.0f, 10.0f, 1.0f);
        fn_8007E7DC(0xff);
        fn_8007E164();
        fn_80006A64(img, &t.tex, 0);
        t.w = fn_80305DF8(&t.tex);
        t.h = fn_80305E0C(&t.tex);
        fn_8007E154();
        fn_8007E174(&t.tex, 0x10);
        fn_8007E164();
        fn_800800D4(1);
        fn_80080388(0.0f, 0.0f, t.w, t.h);
        fn_80080308();
        fn_8007E154();
        fn_8007E720(-1.0f);
        fn_8007E164();
        fn_8007E154();
        fn_8007E174(0, 0x13);
        fn_8007E164();
        fn_80290DDC(buf, lbl_804CA43C, fn_800D0864("MCFG_SCRN_EX"));
        w = fn_800CA3DC(0.75f, buf, -1);
        fn_800CB3A8(0.75f, 0.0f, 0x130 - w / 2, 0x44, 1, 0, 0, buf);
        fn_80290DDC(buf, lbl_804CA438, fn_800D0864("MCFG_SCRN_TITLE"));
        fn_800800D4(5);
        w = fn_800CA3DC(1.0f, buf, -1);
        fn_80080330(0x130 - w / 2, 114.0f);
        fn_80080508(lbl_804CD174);
        fn_80080C24(buf);
        fn_80080308();
        fn_80290DDC(buf, lbl_804CA430, fn_800CF3A4(), fn_800D0864("MCFG_SCRN_Y"));
        fn_800CB278(0x6d, 0xa4, 1, buf);
        v = (s8)*(u8*)&lbl_804CB601;
        if (v == 0) {
            fn_80290DDC(buf, lbl_804CA428, v);
        } else if (-v < 0) {
            fn_80290DDC(buf, lbl_804CA420, v);
        } else {
            fn_80290DDC(buf, lbl_804CA418, -v);
        }
        fn_800CB278(0x1c8, 0xa4, 1, buf);
        fn_80290DDC(buf, lbl_804CA410, fn_800CF470(), fn_800D0864("MCFG_SCRN_X"));
        fn_800CB278(0x6d, 0xe4, 1, buf);
        v = (s8)*(u8*)&lbl_804CB600;
        if (v == 0) {
            fn_80290DDC(buf, lbl_804CA408, v);
        } else if (v < 0) {
            fn_80290DDC(buf, lbl_804CA400, -v);
        } else {
            fn_80290DDC(buf, lbl_804CA3F8, v);
        }
        fn_800CB278(0x1c8, 0xe4, 1, buf);
        fn_80290DDC(buf, lbl_804CA3F0, fn_800CF6E0(), fn_800D0864("MCFG_SCRN_BRIGHT"));
        fn_800CB278(0x6d, 0x124, 1, buf);
        v = lbl_804CA3D4 - 0x40;
        if (v == 0) {
            fn_80290DDC(buf, lbl_804CA3E8, v);
        } else if (v < 0) {
            fn_80290DDC(buf, lbl_804CA3E0, -v);
        } else {
            fn_80290DDC(buf, lbl_804CA3D8, v);
        }
        fn_800CB278(0x1c8, 0x124, 1, buf);
        fn_80290DDC(buf, "%s%s %s%s %s%s", fn_800CEB4C(), fn_800D0864("MCFG_SCRN_DECIDE"), fn_800CECFC(),
                    fn_800D0864("MCFG_SCRN_DEFAULT"), fn_800CEC24(), fn_800D0864("MCFG_SCRN_RETURN"));
        fn_801C6D9C(buf, 0xff, 0xff, 0);
        for (int i = 0, y = 0xb1; i < 3; i++, y += 0x40) {
            fn_80179214(arrow[i]);
            fn_8017918C(arrow[i], 0x19a, y);
        }
    }
};

extern "C" void fn_8008C300(AdjProc* p) {
    ((AdjMenu*)p)->step();
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* Colour of the title. It is defined here because it stands behind the 0.0f of fn_8008C300 in .sdata2. */
const C4 lbl_804CD174 = {0xFF, 0xBC, 0x75, 0xFF};
#endif

extern "C" void fn_8008C594(AdjProc* p) {
    ((AdjMenu*)p)->draw();
}
