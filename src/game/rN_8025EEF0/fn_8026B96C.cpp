/* The title screen: the press-start screen (process "TitleProc") and the opening movie (process "TitleMovieProc").
 *
 * Each string of the two processes is a separate writable object, last string first and repeats kept
 * (0x803920B8..0x803922E8, behind the scripts). That is what the compiler makes of string literals in inline functions
 * that are not static, so the code of the callbacks is in-class members here; the order of the members decides the
 * order of the strings. In the original the scripts probably named the members themselves.
 *
 * fn_800CD4A4 sets the scene that follows, a label of the "GameController" script lbl_803832E0: 4 opening movie,
 * 5 title screen, 7 file menu, 0x30 character intros; fn_800CD4DC returns it. */
#include "game/rN_8025EEF0/types.h"
#include "game/rN_8025EEF0/calls.h"

#pragma readonly_strings on /* the strings outside inline functions are in .rodata */

struct EffectWork { u8 pad0[8]; s16 m8; u8 padA[6]; u8 m10; u8 pad11[7]; u32 m18; }; /* 0x08 layer, 0x10 alpha, 0x18 flags */
struct Effect { u8 pad[0x30]; EffectWork* m30; }; /* an effect process ("EID_*") */
struct TexInfo { u8 obj[0x20]; u16 w; u16 h; };

extern "C" {

void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(void* a, int b);
void fn_8007E4E4(f32 x, f32 y, f32 z, f32 s);
void fn_800800D4(int t);
void fn_80080388(f32 x, f32 y, f32 w, f32 h);
void fn_80080308(void);
void fn_80006A64(void* a, void* b, int c);
u16 fn_80305DF8(void* t);
u16 fn_80305E0C(void* t);
int fn_8007A85C(int a);
void fn_80253EE4(const char* s, f32 v);
void fn_80252418(const char* s, f32 v);
void fn_80250D64(int a, f32 b, f32 c);
void fn_80251838(int a, const char* b, f32 c);
s8 fn_8024F7EC(const char* s);
void fn_800C835C(int a, int b);
int fn_800CD4DC(void);
void fn_800068A0(void* a, const char* b);
void fn_800E24F8(const char* s);                 /* load an effect */
int fn_800E272C(const char* s);                  /* effect loaded? */
Effect* fn_800E3810(const char* a, void* b);     /* start an effect */
Effect* fn_800E3C04(const char* a, void* b);
void fn_800E48AC(Effect* a, f32 x, f32 y, f32 z);
int fn_802457BC(u8* s);                          /* number of clear records */
int fn_80089ED0(void);
void* fn_800D4188(const char* s, void* p);
void fn_800D1D14(const char* s, int a, int b);   /* start a movie */
int fn_800D2150(void);                           /* movie running? */
void fn_800D20A4(void* p);
void fn_800D20B0(void* p);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_80391FA0[7][2];
extern u8 lbl_80391FD8[];
extern u8 lbl_80392068[];
extern u8 lbl_804CAB08;
#else
/* The title logo per language (save data +0x1BC8): normal, widescreen */
// Original address: 0x80391FA0.
const char* lbl_80391FA0[7][2] = {
    {"window/title.tpl", "window/title.tpl"},
    {"window/title_en.tpl", "window/title_en_w.tpl"},
    {"window/title_de.tpl", "window/title_de_w.tpl"},
    {"window/title_fr.tpl", "window/title_fr_w.tpl"},
    {"window/title_es.tpl", "window/title_es_w.tpl"},
    {"window/title_it.tpl", "window/title_it_w.tpl"},
    {"window/title_en.tpl", "window/title_en_w.tpl"},
};
/* Cleared when the title screen ends; no code reads it. */
// Original address: 0x804CAB08.
u8 lbl_804CAB08 = 1;
#endif

}

class TitleProc {
public:
    u8 pad0[0x28];
    s16 m28;        /* the process's sleep counter: frames until the character intros */
    u8 pad2A[6];
    Effect* m30;    /* "EID_TITLE1".."EID_TITLE3" */
    Effect* m34;
    Effect* m38;
    Effect* m3C[4]; /* "press start", one per controller type */
    void* m4C;      /* the title logo */
    int m50;        /* frame counter */
    u8 m54;         /* start was pressed: "press start" blinks */
    u8 m55;         /* the start sound was played */

    void Load() {
        fn_800E24F8("EID_TITLE1");
        fn_800E24F8("EID_TITLE2");
        fn_800E24F8("EID_TITLE3");
        fn_800E24F8("EID_PRESS_REMOCON1");
        fn_800E24F8("EID_PRESS_REMOCON2");
        fn_800E24F8("EID_PRESS_CLACON");
        fn_800E24F8("EID_PRESS_GC");
        s8 lang = fn_8024BC94()[0x1BC8];
        fn_8023F1A0(lbl_80391FA0[lang][fn_801D09F0()], 0);
        fn_8023F1A0("window/filemenu/filemenu.cms", 0x2080);
    }

    void WaitLoad() {
        if (fn_800E272C("EID_TITLE1") == 0) return;
        if (fn_800E272C("EID_TITLE2") == 0) return;
        if (fn_800E272C("EID_TITLE3") == 0) return;
        if (fn_800E272C("EID_PRESS_REMOCON1") == 0) return;
        if (fn_800E272C("EID_PRESS_REMOCON2") == 0) return;
        if (fn_800E272C("EID_PRESS_CLACON") == 0) return;
        if (fn_800E272C("EID_PRESS_GC") == 0) return;
        s8 lang = fn_8024BC94()[0x1BC8];
        if (fn_8023F880(lbl_80391FA0[lang][fn_801D09F0()]) == 0) return;
        if (fn_8023F880("window/filemenu/filemenu.cms") == 0) return;
        fn_80083B78(this);
    }

    void StartBackground() {
        /* "RID_<title background>"; with a clear record, number "2" half of the time; "-<wide>" for widescreen */
        const char* s;
        if (fn_802457BC(fn_8024BC94()) >= 1) {
            if (fn_80089ED0() & 1) {
                s = fn_801D09F0() != 0 ? "RID_\x83\x5e\x83\x43\x83\x67\x83\x8b\x94\x77\x8c\x69-\x83\x8f\x83\x43\x83\x68"
                                       : "RID_\x83\x5e\x83\x43\x83\x67\x83\x8b\x94\x77\x8c\x69";
            } else {
                s = fn_801D09F0() != 0 ? "RID_\x83\x5e\x83\x43\x83\x67\x83\x8b\x94\x77\x8c\x69\x82\x51-\x83\x8f\x83\x43\x83\x68"
                                       : "RID_\x83\x5e\x83\x43\x83\x67\x83\x8b\x94\x77\x8c\x69\x82\x51";
            }
        } else {
            s = fn_801D09F0() != 0 ? "RID_\x83\x5e\x83\x43\x83\x67\x83\x8b\x94\x77\x8c\x69-\x83\x8f\x83\x43\x83\x68"
                                   : "RID_\x83\x5e\x83\x43\x83\x67\x83\x8b\x94\x77\x8c\x69";
        }
        fn_800D4188(s, this);
        if (fn_8024F7EC("BGM_TITLE1") < 0) {
            fn_80251838(3, "BGM_TITLE1", 0.0f);
        }
    }

    void StartEffects() {
        m30 = fn_800E3810("EID_TITLE1", this);
        m30->m30->m8 = 0x64;
        m30->m30->m18 |= 4;
        m30->m30->m18 &= ~0x8000;
        m34 = fn_800E3810("EID_TITLE2", this);
        m34->m30->m8 = 0x63;
        m34->m30->m18 |= 4;
        m34->m30->m18 &= ~0x8000;
        m38 = fn_800E3810("EID_TITLE3", this);
        m38->m30->m8 = 0x5A;
        m38->m30->m18 &= ~0x8000;
    }

    void Draw() {
        TexInfo t;
        m50++;
        fn_8007E154();
        fn_8007E4E4(0.0f, 0.0f, 200.0f, 1.0f);
        fn_8007E164();
        fn_80006A64(m4C, t.obj, 0);
        t.w = fn_80305DF8(t.obj);
        t.h = fn_80305E0C(t.obj);
        fn_8007E154();
        fn_8007E174(t.obj, 0x10);
        fn_8007E164();
        fn_800800D4(1);
        fn_80080388(152.0f, 394.0f, t.w, t.h);
        fn_80080308();
        if ((s8)m54 != 0 && (m50 & 4)) {
            return;
        }
        m3C[0]->m30->m10 = 0;
        m3C[1]->m30->m10 = 0;
        m3C[2]->m30->m10 = 0;
        m3C[3]->m30->m10 = 0;
        switch (lbl_804CB5B8->v18()) {
        case 0:
        case 1:
            if (fn_8007A85C(1) != 0) {
                m3C[1]->m30->m10 = 0xFF;
            } else {
                m3C[0]->m30->m10 = 0xFF;
            }
            break;
        case 3:
            m3C[3]->m30->m10 = 0xFF;
            break;
        case 2:
        case 4:
        case 5:
            m3C[2]->m30->m10 = 0xFF;
            break;
        }
        if (m55 == 0 && (lbl_804CB5B8->v48() & 0x4400)) {
            if (lbl_804CB5B8->v34() != lbl_804CB5B8->v20()) {
                fn_80253EE4("SFX_SYS_GAME_START1", 0.0f);
                fn_80250D64(6, 0.5f, 500.0f);
                m55 = 1;
                if (m28 <= 0) {
                    fn_800C835C(0, 0);
                }
                fn_800CD4A4(7);
                m54 = 1;
                fn_80083DC4(this, 0);
            }
        }
    }

    void Loop() {}

    /* Fades the music out unless the file menu or the character intros follow; frees the logo. */
    void End() {
        switch (fn_800CD4DC()) {
        case 7:
        case 0x30:
            break;
        default:
            fn_80252418("BGM_TITLE1", 250.0f);
            fn_80250D64(6, 1.0f, 250.0f);
            break;
        }
        if (m4C != 0) {
            fn_80006A2C(&m4C);
        }
        lbl_804CAB08 = 0;
    }
};

class TitleMovieProc {
public:
    void Start() {
        if (*(u32*)(fn_8024BC94() + 0x20) & 0x20) {
            fn_800D1D14("movie/gop.thp", 0, 1);
        } else {
            fn_800D1D14("movie/gop_no_g.thp", 0, 1);
        }
        fn_800CD4A4(5);
    }

    void Loop() {
        if (lbl_804CB5B8->v48() & 0x4400) {
            fn_80083B78(this);
        } else if (fn_800D2150() == 0) {
            fn_80083DC4(this, 0);
        }
    }

    void End() {}
};

extern "C" {

void fn_8026B968(TitleProc* p) { p->Loop(); }
void fn_8026B96C(TitleProc* p) { p->Draw(); }
void fn_8026BBE8(TitleProc* p) {
    int i;
    int layer;
    Effect* u;
    s8 lang = fn_8024BC94()[0x1BC8];
    fn_800068A0(&p->m4C, lbl_80391FA0[lang][fn_801D09F0()]);
    p->m50 = 0;
    p->m54 = 0;
    p->m55 = 0;
    p->StartEffects();
    const char* names[4] = {"EID_PRESS_REMOCON1", "EID_PRESS_REMOCON2", "EID_PRESS_CLACON", "EID_PRESS_GC"};
    layer = 200;
    for (i = 0; i < 4; i++) {
        u = fn_800E3C04(names[i], p);
        p->m3C[i] = u;
        fn_800E48AC(u, 304.0f, 367.0f, 0.0f);
        u->m30->m8 = layer;
        u->m30->m10 = 0;
        u->m30->m18 |= 4;
        u->m30->m18 &= ~0x8000;
    }
    p->StartBackground();
    p->m28 = 0x438;
    fn_800CD4A4(0x30);
}
void fn_8026BE70(TitleProc* p) { p->WaitLoad(); }
void fn_8026BF7C(TitleProc* p) { p->Load(); }
void fn_8026C034(TitleProc* p) { p->End(); }

#if !TARGET_PC
/* Class of the title process. Commands: the opcode in the low 12 bits (0x003 name, 0x004 end function, 0x005 idle
   function, 0x00A yield, 0x00C go to label, 0x00F call, 0x01A loop function, 0x028 sleep in ms, 0x001 label; 0x102 fade
   and 0x104 wait for it), the length in words in bits 12-15, the argument in the high half. */
// Original address: 0x80391FD8.
void* lbl_80391FD8[35] = {
    (void*)0x2003, (void*)"TitleProc", (void*)0x100A,
    (void*)0x2004, (void*)fn_8026C034, (void*)0x200F, (void*)fn_8026BF7C, (void*)0x201A, (void*)fn_8026BE70,
    (void*)0x22102, (void*)0x12C, (void*)0x1104,
    (void*)0x200F, (void*)fn_8026BBE8, (void*)0x2005, (void*)fn_8026B96C, (void*)0x201A, (void*)fn_8026B968,
    (void*)0x2100C,
    /* label 2: nobody pressed start in time; the character intros follow */
    (void*)0x21001, (void*)0x32102, (void*)0x7D0, (void*)0x1104, (void*)0x3100C,
    /* label 0: start was pressed; the file menu follows */
    (void*)0x1001, (void*)0x1F41028,
    (void*)0x11001, (void*)0x32102, (void*)0x12C, (void*)0x1104, (void*)0x3100C,
    /* label 3: the end */
    (void*)0x31001, (void*)0x2005, 0,
    0,
};
#endif

void fn_8026C0B0(TitleMovieProc* p) { p->Loop(); }
void fn_8026C118(TitleMovieProc* p) { p->Start(); }
void fn_8026C178(TitleMovieProc* p) { p->End(); }

#if !TARGET_PC
/* Class of the opening movie process. */
// Original address: 0x80392068.
void* lbl_80392068[20] = {
    (void*)0x2003, (void*)"TitleMovieProc", (void*)0x2004, (void*)fn_8026C178, (void*)0x100A,
    (void*)0x2102, 0, (void*)0x200F, (void*)fn_8026C118, (void*)0x201A, (void*)fn_8026C0B0,
    /* a button was pressed: fade out and stop the movie; at label 0 it ended by itself */
    (void*)0x200F, (void*)fn_800D20A4, (void*)0x32102, (void*)0xC8, (void*)0x1104, (void*)0x200F, (void*)fn_800D20B0,
    (void*)0x1001,
    0,
};
#endif

void fn_8026C17C(void* parent) {
    TitleProc* p = (TitleProc*)fn_80081194(lbl_80391FD8, parent);
    p->m4C = 0;
    p->m50 = 0;
    p->m54 = 0;
}

void* fn_8026C1B8(void* parent) { return fn_80081194(lbl_80392068, parent); }

}
