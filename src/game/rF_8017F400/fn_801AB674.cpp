/* The report window ("E_Report", 0x801AB674..0x801ABC34): a message of one or two lines that shows for two seconds, with
 * a sound (an item found or broken, a support level). Names are guesses. */
#include "game/rF_8017F400/types.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D55C) */

extern "C" {

class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual u32 rep();  /* +0x3C */
    virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};

class Snd {
public:
    virtual void v08();
    virtual void kill(); /* +0x0C */
    virtual int isOk(); /* +0x10 */
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void stop(int ms); /* +0x24 */
};

/* the rectangle that fn_801AB674 gives to GXSetScissor */
struct ClipRect {
    s16 x, y, w, h;
    ClipRect() {}
};

/* The window's data, 0x19C bytes: made by fn_801ABBA8, which keeps it at +0x30 of the process */
typedef struct Report {
    u32 unk0;         /* 0x000 */
    int timer;        /* 0x004: frames since it opened */
    int width;        /* 0x008: of the longer line */
    char text[0x80];  /* 0x00C */
    u32 snd;          /* 0x08C: name of the sound (a const char*), or 0 */
    char line1[0x80]; /* 0x090: the text up to its line break */
    char line2[0x80]; /* 0x110: and what follows */
    int lines;        /* 0x190 */
    u8 mode;          /* 0x194: 0 and 1 a band across the screen, 2 a window in the middle */
    u8 pad195[3];
    f32 vol;          /* 0x198: volume of the music before, halved while the sound plays */
} Report;

typedef struct ReportProc {
    u8 proc[0x30];
    Report* d; /* 0x30 */
} ReportProc;

extern Pad* lbl_804CB5B8;
extern u32 lbl_804CB700;
extern void fn_803080DC(int x, int y, int w, int h); /* GXSetScissor */
extern void fn_80253EE4(const char* s, f32 v);
extern f32 fn_802510B4(int a);
extern void fn_80250D64(int a, f32 x, f32 y);
extern char* strcpy(char* d, const char* s);
extern void* memcpy(void* d, const void* s, u32 n);
extern int fn_800CA3DC(const char* s, int n, f32 scale);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32 x, f32 y, f32 z, f32 w);
extern void fn_8007E7DC(int a);
extern f32 fn_8017F68C(int a, f32 x, f32 y, f32 t, f32 d);
#if TARGET_PC
extern FE10_PROTO void fn_8007E74C(ptr32<const void>, ptr32<const void>);
#else
extern void fn_8007E74C(void* cb, void* r);
#endif
extern void fn_80074A64(int a, int b, int c, int d);
extern void fn_801BCA5C(f32 v);
extern void fn_800CB3A8(f32 a, f32 b, int x, int y, int c, int d, int e, const char* fmt, ...);
extern void fn_8007E7B4(void);
#if TARGET_PC
extern FE10_PROTO Snd* fn_8024F704(p32arg);
#else
extern Snd* fn_8024F704(u32 id);
#endif
extern void fn_80083B78(void* p);
extern void fn_80078E24(void* p);
extern void* fn_80078CCC(u32 size, const char* tag, int arg);
extern void* fn_80081194(void* script, void* parent);

/* draw callback: clips what follows to a rectangle */
void fn_801AB674(void* unused, s16* r) {
    fn_803080DC(r[0], r[1], r[2], r[3]);
}

void fn_801AB68C(ReportProc* p) {
    if (p != NULL) {
        Report* d = p->d;
        d->unk0 = 0;
        d->timer = 0;
        if (d->snd != 0) {
            fn_80253EE4((const char*)d->snd, 0.0f);
            d->vol = fn_802510B4(0);
            fn_80250D64(0, 0.5f * d->vol, 0.0f);
        }
        d->lines = 1;
        strcpy(d->line1, d->text);
        {
            char* q = d->text;
            int i = 0;
            for (; *q != 0; q++, i++) {
                if (*q == '\n') {
                    memcpy(d->line1, d->text, i);
                    d->line1[i] = 0;
                    strcpy(d->line2, q + 1);
                    d->lines = 2;
                }
            }
        }
        {
            int w1 = fn_800CA3DC(d->line1, -1, 1.0f);
            int w2;
            if (d->lines == 2) {
                w2 = fn_800CA3DC(d->line2, -1, 1.0f);
            } else {
                w2 = 0;
            }
            if (w1 > w2) {
                d->width = w1;
            } else {
                d->width = w2;
            }
        }
    }
}

void fn_801AB7C4(Report* d) {
    u16 tw;
    int x;
    int w;
    static ClipRect clip; /* lbl_804CB9A8; its guard, lbl_804CB9A0, is what the empty constructor leaves */
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 8.0f, 1.0f);
    fn_8007E7DC(0xFF);
    fn_8007E164();
    if (d->timer <= 12) {
        w = fn_8017F68C(0, 0.0f, 608.0f, d->timer, 12.0f);
        x = (0x260 - w) / 2;
    } else {
        w = 0x260;
        x = 0;
    }
    tw = fn_800CA3DC(d->line1, -1, 1.0f);
    switch ((s8)d->mode) {
    case 0:
        clip.x = x;
        clip.y = 0xC0;
        clip.w = w;
        clip.h = 0x32;
        fn_8007E154();
        fn_8007E74C((void*)fn_801AB674, &clip);
        fn_8007E164();
        fn_80074A64(0, 0xC0, 0xFF, 0);
        fn_801BCA5C(-1.0f);
        fn_800CB3A8(1.0f, 0.0f, (s16)(0x130 - ((u32)tw >> 1)), 0xCC, 1, 0, 0, d->line1);
        fn_801BCA5C(1.0f);
        fn_8007E154();
        fn_8007E7B4();
        fn_8007E164();
        break;
    case 1:
        clip.x = x;
        clip.y = 0xC0;
        clip.w = w;
        clip.h = 0x32;
        fn_8007E154();
        fn_8007E74C((void*)fn_801AB674, &clip);
        fn_8007E164();
        fn_80074A64(0, 0xC0, 0xFF, 1);
        fn_801BCA5C(-1.0f);
        fn_800CB3A8(1.0f, 0.0f, (s16)(0x130 - ((u32)tw >> 1)), 0xCC, 1, 0, 0, d->line1);
        fn_801BCA5C(1.0f);
        fn_8007E154();
        fn_8007E7B4();
        fn_8007E164();
        break;
    case 2:
        fn_80074A64(0xA0, 0xBE, 0xFF, 2);
        fn_801BCA5C(-1.0f);
        fn_800CB3A8(1.0f, 0.0f, (s16)(0x130 - ((u32)tw >> 1)), 0xD8, 2, 0, 0, d->line1);
        fn_801BCA5C(1.0f);
        break;
    }
}

void fn_801ABA64(ReportProc* p) {
    Report* d = p->d;
    u32 held = lbl_804CB5B8->held();
    d->timer++;
    if (d->timer >= 120 || (d->timer >= 60 && ((held & 0x400) || (held & 0x800) || (lbl_804CB700 & 1)))) {
        if (d->snd != 0) {
            Snd* s = fn_8024F704(d->snd);
            if (s != NULL && s->isOk() != 0) {
                s->stop(500);
                s->kill();
            }
        }
        fn_80083B78(p);
    }
    fn_801AB7C4(d);
}

void fn_801ABB5C(ReportProc* p) {
    Report* d = p->d;
    if (d->snd != 0) {
        fn_80250D64(0, d->vol, 0.0f);
    }
    fn_80078E24(d);
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80389158[];
#else
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own, in front of the pool */

/* The process (format: rJ_800799AC/NOTES.md): 0x2003 name, 0x100A wait one frame, 0x2004 call when the process ends,
 * 0x200F call, 0x201A call every frame until fn_80083B78, 0 end */
void* lbl_80389158[] = {
    (void*)0x2003, (void*)"E_Report",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_801ABB5C, /* gives the music its volume back, frees the data */
    (void*)0x200F, (void*)fn_801AB68C, /* plays the sound, splits the text into lines */
    (void*)0x201A, (void*)fn_801ABA64, /* the window, until its time is up or a key is pressed */
    0,
};
#pragma pop
#endif

void fn_801ABBA8(const char* text, u32 snd, void* parent, u8 mode) {
    ReportProc* p = (ReportProc*)fn_80081194(lbl_80389158, parent);
    Report* d;
    p->d = (Report*)fn_80078CCC(0x19C, "", 0);
    d = p->d;
    strcpy(d->text, text);
    d->snd = snd;
    d->mode = mode;
}

}
