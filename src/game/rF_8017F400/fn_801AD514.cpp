/* The timed texts of the events: the process and the functions that start and end one. fn_801AD7D8.cpp has the scripts
 * and draws the text on a bar. Times are given in milliseconds and kept in frames. */
#include "game/rF_8017F400/u_801AD514.h"

#pragma auto_inline off

extern "C" {

extern u32 lbl_804CB700; /* keys */
extern void* fn_80081050(void* cls, void* parent);
extern void fn_80083B78(void* p); /* ends the current command of the script */
extern void fn_800893E4(void* cls, void* cb, void* arg); /* calls cb for each process of a class */
extern const char* fn_800D0864(const char* id); /* text of a message */
extern int fn_800CA3DC(const char* s, int n, f32 scale); /* its width */
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32 x, f32 y, f32 z, f32 w);
extern void fn_8007E7DC(int a);
extern void fn_80074718(int x, int y, const char* t);
extern f32 fn_8017F68C(int a, f32 x, f32 y, f32 t, f32 d);

/* draws a text without a bar */
void fn_801AD514(TimedText* p) {
    f32 w = fn_800CA3DC(fn_800D0864(p->text), -1, 1.0f);
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 930.0f, 1.0f);
    fn_8007E7DC(p->alpha);
    fn_8007E164();
    fn_80074718(p->x, p->y, p->text);
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
}

/* the first frame */
void fn_801AD5A4(TimedText* p) {
    if (p != NULL) {
        p->state = 0;
        p->time = 0;
        if (p->align == 2) {
            p->x -= fn_800CA3DC(fn_800D0864(p->text), -1, 1.0f);
        }
        fn_80083B78(p);
    }
}

/* every other frame */
void fn_801AD614(TimedText* p) {
    u32 f;
    s16 w = p->wait;
    if (w != -1) {
        f = lbl_804CB700;
        if (*(volatile u32*)&lbl_804CB700 & 0x8001) {
            fn_80083B78(p);
            return;
        }
        if (f & 2) {
            p->state = 10;
            p->time = 0;
            return;
        }
    }
    switch ((s8)p->state) {
    case 0:
        p->time++;
        p->alpha = fn_8017F68C(0, 0.0f, 255.0f, p->time, p->fadeIn);
        if (p->time >= p->fadeIn) {
            p->state = 5;
            p->time = 0;
        }
        break;
    case 5:
        if (w != -1) {
            p->time++;
            if (p->time >= p->wait) {
                p->state = 10;
                p->time = 0;
            }
        }
        break;
    case 10:
        p->time++;
        p->alpha = fn_8017F68C(0, 255.0f, 0.0f, p->time, p->fadeOut);
        if (p->time >= p->fadeOut) {
            fn_80083B78(p);
        }
        break;
    }
}

/* starts a text on a bar */
void fn_801ADA54(s16 x, s16 y, const char* text, int fade, int wait) {
    TimedText* p = (TimedText*)fn_80081050(lbl_80389234, (void*)3);
    p->x = x;
    p->y = y;
    p->text = text;
    p->fadeIn = fade / (1000.0f / 60.0f);
    p->wait = wait / (1000.0f / 60.0f);
    p->fadeOut = fade / (1000.0f / 60.0f);
    p->align = 1;
}

/* starts a text without a bar */
void fn_801ADB38(s16 x, s16 y, u8 align, const char* text, int fade, int wait, int out, void* parent) {
    TimedText* p = (TimedText*)fn_80081050(lbl_80389210, parent);
    p->x = x;
    p->y = y;
    p->text = text;
    p->id = -1;
    p->fadeIn = fade / (1000.0f / 60.0f);
    p->wait = wait / (1000.0f / 60.0f);
    p->fadeOut = out / (1000.0f / 60.0f);
    p->unk48 = 0;
    p->align = align;
}

/* starts one that stays until fn_801ADD1C or fn_801ADD8C */
void fn_801ADC34(s8 id, s16 x, s16 y, const char* text, int fade, void* parent) {
    TimedText* p = (TimedText*)fn_80081050(lbl_80389210, parent);
    p->x = x;
    p->y = y;
    p->text = text;
    p->id = id;
    p->fadeIn = fade / (1000.0f / 60.0f);
    p->wait = -1;
    p->fadeOut = 0;
    p->unk48 = 0;
    p->align = 1;
}

/* Which texts to end: argument of fn_801ADCE4 */
typedef struct TimedTextEnd {
    s8 id;       /* 0x0: -1: all */
    int fadeOut; /* 0x4: frames */
} TimedTextEnd;

int fn_801ADCE4(TimedText* p, TimedTextEnd* a) {
    s8 id = a->id;
    if (p->id == id || id == -1) {
        p->state = 10;
        p->fadeOut = a->fadeOut;
    }
    return 0;
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern TimedTextEnd lbl_804CB9B0;
#else
TimedTextEnd lbl_804CB9B0; /* the argument that the two functions below fill in */
#endif

/* ends the texts of an id */
void fn_801ADD1C(s8 id, int ms) {
    lbl_804CB9B0.id = id;
    lbl_804CB9B0.fadeOut = ms / (1000.0f / 60.0f);
    fn_800893E4(lbl_80389210, (void*)fn_801ADCE4, &lbl_804CB9B0);
}

/* ends them all */
void fn_801ADD8C(int ms) {
    lbl_804CB9B0.id = -1;
    lbl_804CB9B0.fadeOut = ms / (1000.0f / 60.0f);
    fn_800893E4(lbl_80389210, (void*)fn_801ADCE4, &lbl_804CB9B0);
}

}
