/* Movies, one original file (0x800D0E6C-0x800D2690): plays a THP movie (process "E_THPP", with the THPPlayer sample of
 * the SDK, fn_80236218 .. fn_80237958), draws the pictures with its captions (process "MovieCaption") and, over the
 * movie of a chapter, the chapter's name (process "E_ChapterNamePlay"). The last two are children of the first.
 * All names but those of the processes are guesses. */
#include "game/rK_800CF8BC/types.h"

#pragma use_lmw_stmw on

/* The strings of the functions are one pool in .rodata (lbl_80366474), in the order of their first use; those of the
 * inline functions CapCreate and MovAlloc are not in it. */
#pragma pool_strings on
#pragma readonly_strings on

struct Color {
    u8 r, g, b, a;
};

struct Tex {
    u32 w[8];
};
struct Img {
    Tex t;
    u16 w;
    u16 h;
};

/* A caption; the times are milliseconds, one after the other */
struct Cap {
    int id;      /* 0x00 number of its picture, negative behind the last caption */
    int wait;    /* 0x04 until it appears */
    int fadeIn;  /* 0x08 */
    int show;    /* 0x0C */
    int fadeOut; /* 0x10 */
};

/* The object "CAPTION_DATA" of /Movie/caption_data.bin: how many movies have captions, then a CapName for each */
struct CapMovie {
    const char* dir;  /* 0x00 the file with the pictures is dir, language, file */
    const char* file; /* 0x04 */
    Cap caps[1];      /* 0x08 */
};
struct CapName {
    const char* movie; /* file name, without the directory */
    CapMovie* m;
};

/* E_THPP */
struct MovProc {
    u8 proc[0x30];
    void* buf;     /* 0x30 work memory of the player */
    int w;         /* 0x34 THPVideoInfo */
    int h;         /* 0x38 */
    int type;      /* 0x3C */
    u32 audio[4];  /* 0x40 THPAudioInfo */
    int o50;
    int volume;    /* 0x54 percent */
    u8 loop;       /* 0x58 */
    u8 bars;       /* 0x59 black bars above and below, on a normal screen */
    u8 pad5A[2];
    char* name;    /* 0x5C */
};

/* MovieCaption */
struct CapProc {
    u8 proc[0x30];
    char* path;  /* 0x30 file with the pictures */
    void* data;  /* 0x34 /Movie/caption_data.bin */
    void* tex;   /* 0x38 the pictures, loaded */
    Cap* cap;    /* 0x3C the current caption */
    u32 t;       /* 0x40 frames since it was in this state */
};

/* E_ChapterNamePlay */
struct ChapProc {
    u8 proc[0x30];
    char* id;       /* 0x30 id of the chapter */
    void* tex;      /* 0x34 */
    int t;          /* 0x38 frames */
    u8 pad3C[4];
    s16 x;          /* 0x40 */
    s16 y;          /* 0x42 */
    char path[0x40]; /* 0x44 */
    u8 alpha;       /* 0x84 */
    u8 b85;
};

extern u32 lbl_804CB700;
extern char lbl_804CA0C0[8];       /* "", for no language */
extern const char* lbl_8037AB10[]; /* prefix of the files of each language: "", "E_", "D_" .. */

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80383C70[];
extern u8 lbl_80383CC0[];
extern u8 lbl_80383CF0[];
extern char lbl_803E8E78[];
#else
extern void* lbl_80383C70[20]; /* MovieCaption */
extern void* lbl_80383CC0[11]; /* E_THPP */
extern void* lbl_80383CF0[10]; /* E_ChapterNamePlay */

char lbl_803E8E78[0x100]; /* fn_800D25D4: the path up to the '.' */
#endif

extern "C" {
int fn_801D09F0(); /* nonzero: wide screen */
char* strcpy(char*, const char*);
void fn_802910CC(char*, const char*, int);    /* strncpy */
char* fn_80291314(const char*, int);          /* strrchr */
int fn_80291C44(const char*, const char*);    /* stricmp */
int fn_80290D04(char*, int, const char*, ...); /* snprintf */
int fn_80290DDC(char*, const char*, ...);      /* sprintf */

/* processes */
void* fn_80081050(void*, void*);
void fn_80081A90(void*);
void fn_80083B78(void*);
void fn_80083DC4(void*, int);
void* fn_80085708(const char*); /* finds a process by its name */

/* memory and files */
void* fn_80078D9C(int, const char*, int);
void fn_80078E24(void*);
void* fn_800791B0(int);
void fn_80079474(void*);
void* fn_80075FB4(const char*, int);
void fn_800761F0(void*);
void* fn_80076F54(const char*);
void fn_8023F1A0(char*, int);
int fn_8023F9F4(const char*); /* 0x40000 = no such file */
void fn_800068A0(void*, char*);
void fn_800068EC(void*, void*, int);
void fn_80006A2C(void*);
void fn_80006A64(void*, Tex*, int);
#if TARGET_PC
FE10_PROTO struct ItemRec * fn_8010B100(p32arg);
#else
int fn_8010B100(const char*);
#endif
u8* fn_8024BC94();
f32 fn_8017F68C(int, f32, f32, f32, f32);

/* the player */
void* fn_802356AC();
int fn_8024DE78();
void fn_80236218(int);             /* THPPlayerInit */
void fn_80236334();                /* THPPlayerQuit */
int fn_80236384(void*, int, int);  /* THPPlayerOpen */
void fn_8023662C();                /* THPPlayerClose */
int fn_80236680();                 /* THPPlayerCalcNeedMemory */
void fn_80236738(void* buf);       /* THPPlayerSetBuffer */
int fn_80236A5C(int, int, int);    /* THPPlayerPrepare */
void fn_80236CDC();                /* THPPlayerPlay */
void fn_80236D3C();                /* THPPlayerStop */
void fn_8023721C(void*, int, int, int, Color, int, int); /* THPPlayerDrawCurrentFrame */
void fn_8023731C(void*);           /* THPPlayerGetVideoInfo */
void fn_80237364(void*);           /* THPPlayerGetAudioInfo */
int fn_802373AC();                 /* THPPlayerGetState: 3 played, 5 error */
void fn_802373BC();                /* THPPlayerDrawDone */
void fn_80237958(int, int);        /* THPPlayerSetVolume */

/* drawing */
u16 fn_80305DF8(Tex*); /* GXGetTexObjWidth */
u16 fn_80305E0C(Tex*); /* GXGetTexObjHeight */
void fn_8007E154();
void fn_8007E164();
void fn_8007E174(void*, int);
#if TARGET_PC
FE10_PROTO void fn_8007E374(void*, p32arg, int);
#else
void fn_8007E374(void*, int, int);
#endif
void fn_8007E4E4(f32, f32, f32, f32);
void fn_8007E7B4();
void fn_8007E7DC(int);
void fn_8007E7E8(int);
void fn_8007E84C(int);
void fn_800800D4(int);
void fn_80080308();
void fn_80080348(f32, f32, f32, f32);
void fn_80080368(f32, f32, f32, f32);
void fn_80080388(f32, f32, f32, f32);
void fn_800803C8(f32, f32, f32, f32);
void fn_800804D4(int, int, int, int);
void fn_800804F4(u8);
void fn_80080508(Color);
#if TARGET_PC
FE10_PROTO void fn_80080928(ptr32<const void>, ptr32<const void>);
#else
void fn_80080928(void*, void*);
#endif
}

static inline s8 Lang() {
    return fn_8024BC94()[0x1BC8];
}

static inline const char* LangStr() {
    s8 l = Lang();
    return l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0;
}

/* The inline functions with string literals. MWCC keeps the strings of an inline function apart from the string pool,
 * writable, and puts them behind the other data of the file: the function defined last comes first, and in a function
 * the last literal (.data 0x80383D18-0x80383D40, .sdata 0x804CA488-0x804CA498). */

/* Starts the captions of a movie, if it has any: the file with the pictures is asked for here. */
inline void CapCreate(MovProc* p) {
    const char* s = p->name;
    u32 cnt;
    CapName* n;
    u32 i;
    CapProc* c;
    c = (CapProc*)fn_80081050(lbl_80383C70, p);
    c->path = 0;
    c->data = fn_80075FB4("/Movie/caption_data.bin", 0x80);
    c->tex = 0;
    c->cap = 0;
    c->t = 0;
    {
        u32* t = (u32*)fn_80076F54("CAPTION_DATA");
        cnt = t[0];
        n = (CapName*)(t + 1);
    }
    for (i = 0; i < cnt; i++, n++) {
        if (fn_80291C44(n->movie, fn_80291314(s, '/') + 1) == 0) {
            c->path = (char*)fn_800791B0(0x100);
            {
                const char* l = LangStr();
                fn_80290D04(c->path, 0xFF, "%s%s%s", n->m->dir, l, n->m->file);
            }
            c->path[0xFF] = 0;
            if (fn_8023F9F4(c->path) != 0x40000) {
                fn_8023F1A0(c->path, 0x2080);
                c->cap = n->m->caps;
                break;
            }
        }
    }
    if (c->cap == 0) {
        fn_80083DC4(c, 2);
    }
}

/* A block from the top of the current heap (that is what a negative size means), without a name. */
inline void* MovAlloc(int size) {
    return fn_80078D9C(-size, "", 0);
}

extern "C" {

/* ---- the captions */

void fn_800D0E6C() {}

void fn_800D0E70(CapProc* p) {
    if (p->path) {
        fn_80079474(p->path);
        p->path = 0;
    }
    if (p->data) {
        fn_800761F0(p->data);
        p->data = 0;
    }
    if (p->tex) {
        fn_80006A2C(&p->tex);
    }
}

static inline void ImgDraw(Img* i, u8 a) {
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 9.0f, 1.0f);
    fn_8007E7DC(0xFF);
    fn_8007E7E8(0x80);
    fn_8007E84C(1);
    fn_8007E164();
    fn_8007E154();
    fn_8007E174(&i->t, 0x10);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080388((0x260 - i->w) >> 1, 0x1B0 - i->h, i->w, i->h);
    fn_800803C8(0.0f, 0.0f, 1.0f, 1.0f);
    fn_800804F4(a);
    fn_80080308();
}

/* The caption fades out, then the next one or the end. */
void fn_800D0EE0(CapProc* p) {
    Cap* c = p->cap;
    f32 d = c->fadeOut / 16.666666f;
    if (d <= (f32)(p->t = p->t + 1)) {
        p->t = 0;
        p->cap++;
        if (p->cap->id >= 0) {
            fn_80083DC4(p, 1);
        } else {
            fn_80083DC4(p, 2);
        }
    } else {
        f32 v = fn_8017F68C(0, 1.0f, 0.0f, p->t, p->cap->fadeOut / 16.666666f);
        Tex t;
        fn_80006A64(p->tex, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 255.9f * v);
    }
}

void fn_800D1124(CapProc* p) {
    Cap* c = p->cap;
    f32 d = c->show / 16.666666f;
    if (d <= (f32)(p->t = p->t + 1)) {
        p->t = 0;
        Tex t;
        fn_80006A64(p->tex, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 0xFF);
        fn_80083B78(p);
    } else {
        Tex t;
        fn_80006A64(p->tex, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 0xFF);
    }
}

void fn_800D1418(CapProc* p) {
    Cap* c = p->cap;
    f32 d = c->fadeIn / 16.666666f;
    if (d <= (f32)(p->t = p->t + 1)) {
        p->t = 0;
        Tex t;
        fn_80006A64(p->tex, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 0xFF);
        fn_80083B78(p);
    } else {
        f32 v = fn_8017F68C(0, 0.0f, 1.0f, p->t, p->cap->fadeIn / 16.666666f);
        Tex t;
        fn_80006A64(p->tex, &t, p->cap->id);
        Img i;
        i.t = t;
        i.w = fn_80305DF8(&i.t);
        i.h = fn_80305E0C(&i.t);
        ImgDraw(&i, 255.9f * v);
    }
}

void fn_800D176C(CapProc* p) {
    Cap* c = p->cap;
    if (c->wait / 16.666666f <= (f32)(p->t = p->t + 1)) {
        if (p->tex == 0) {
            fn_800068EC(&p->tex, p->path, 0x2080);
        }
        p->t = 0;
        fn_80083B78(p);
    }
}

/* ---- the movie */

void fn_800D1818(MovProc* p) {
    lbl_804CB700 |= 0x200000;
    fn_802356AC();
    fn_80236218(1);
    if (fn_80236384(p->name, 0, fn_8024DE78() == 3) == 0) {
        fn_80083DC4(p, 0x63);
        return;
    }
    fn_8023731C(&p->w);
    fn_80237364(p->audio);
    p->buf = MovAlloc(fn_80236680());
    if (p->buf == 0) {
        fn_80083DC4(p, 0x63);
        return;
    }
    fn_80236738(p->buf);
    p->o50 = 0;
    if (fn_80236A5C(0, p->loop != 0, 0) == 0) {
        fn_80083DC4(p, 0x63);
        return;
    }
    fn_80237958(1.27f * p->volume, 0);
    fn_80236CDC();
}

static inline BOOL IsEnd(MovProc* p) {
    BOOL r = 0;
    if (p->loop == 0) {
        r = fn_802373AC() == 3;
    }
    return r;
}

static const Color k1 = {0, 0, 0, 0xFF};
static const Color k2 = {0, 0, 0, 0xFF};

static inline void BarTop() {
    fn_800800D4(1);
    {
        int h = 0x34;
        fn_80080388(0.0f, 0.0f, 608.0f, h);
    }
    fn_80080508(k1);
    fn_80080308();
}

static inline void BarBottom() {
    fn_800800D4(1);
    {
        int y = 0x18C;
        fn_80080388(0.0f, y, 608.0f, 448.0f);
    }
    fn_80080508(k2);
    fn_80080308();
}

/* BarTopW is a wrapper that only sets the stack slot order of the two bar colours. */
static inline void BarTopW() { BarTop(); }
static inline void Bars() {
    BarTopW();
    BarBottom();
}

void fn_800D1B4C(MovProc* p, Color c, int a, int b, f32 f);

void fn_800D194C(MovProc* p) {
    fn_8007E154();
    fn_8007E4E4((0x260 - p->w) / 2, (0x1C0 - p->h) / 2, 10.0f, 1.0f);
    fn_8007E7DC(0xFF);
    fn_8007E7E8(0x80);
    fn_8007E174(0, 0x12);
    fn_8007E164();
    if (fn_801D09F0() == 0 && p->bars) {
        Bars();
    }
    fn_8007E154();
    fn_8007E174(0, 0x410);
    fn_8007E164();
    fn_800800D4(0xC);
    fn_80080928(fn_800D1B4C, p);
    fn_80080308();
    fn_8007E154();
    fn_8007E7B4();
    fn_8007E164();
    if (IsEnd(p)) {
        fn_80083B78(p);
    }
    if (fn_802373AC() == 5) {
        fn_80083B78(p);
    }
}

void fn_800D1B4C(MovProc* p, Color c, int a, int b, f32 f) {
    void* v = fn_802356AC();
    c.r = (c.r * b) >> 7;
    c.g = (c.g * b) >> 7;
    c.b = (c.b * b) >> 7;
    c.a = (c.a * (a + 1)) >> 8;
    if (fn_801D09F0() == 0 && p->bars) {
        fn_8023721C(v, 0, 0x34, f, c, p->w, p->h - 0x68);
    } else {
        fn_8023721C(v, 0, 0, f, c, p->w, p->h);
    }
    fn_802373BC();
}

void fn_800D1CA4(MovProc* p) {
    lbl_804CB700 &= ~0x200000;
    fn_80236D3C();
    fn_8023662C();
    fn_80236334();
    if (p->name) {
        fn_80079474(p->name);
        p->name = 0;
    }
    if (p->buf) {
        fn_80078E24(p->buf);
        p->buf = 0;
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off /* the names of the processes are objects of their own */
/* The captions. fn_800D0EE0 goes to label 1 for the next one and to label 2 behind the last, CapCreate to label 2 if
 * there is none. */
void* lbl_80383C70[20] = {
    (void*)0x2003, (void*)"MovieCaption",
    (void*)0x2004, (void*)fn_800D0E70, /* at the end: frees everything */
    (void*)0x2100A,                    /* 2 frames */
    (void*)0x1001,                     /* label 0 */
    (void*)0x200F, (void*)fn_800D0E6C, /* does nothing */
    (void*)0x11001,                    /* label 1 */
    (void*)0x201A, (void*)fn_800D176C, /* waits for its time */
    (void*)0x201A, (void*)fn_800D1418, /* fades in */
    (void*)0x201A, (void*)fn_800D1124, /* stays */
    (void*)0x201A, (void*)fn_800D0EE0, /* fades out */
    (void*)0x54911001,                 /* label 0x5491 */
    (void*)0x21001,                    /* label 2 */
    0,
};

/* The movie. fn_800D1818 goes to label 0x63 if it cannot play it, fn_800D20B0 to end it. */
void* lbl_80383CC0[11] = {
    (void*)0x2003, (void*)"E_THPP",
    (void*)0x2100A,                    /* 2 frames */
    (void*)0x2004, (void*)fn_800D1CA4, /* at the end: closes the player */
    (void*)0x200F, (void*)fn_800D1818, /* opens the file and starts */
    (void*)0x201A, (void*)fn_800D194C, /* every frame: draws, until the last picture */
    (void*)0x631001,                   /* label 0x63 */
    0,
};
#pragma pop
#endif

/* The volume is 100 percent here and an argument in fn_800D1EDC. CapCreate reads the name from p itself; its locals are
 * in the order cnt, n, i, c. */
void fn_800D1D14(const char* name, u8 loop, u8 bars) {
    MovProc* p;
    if (fn_8023F9F4(name) == 0x40000) {
        name = "Movie/dummy";
    }
    p = (MovProc*)fn_80081050(lbl_80383CC0, (void*)3);
    p->name = (char*)fn_800791B0(0x100);
    fn_802910CC(p->name, name, 0xFE);
    p->name[0xFF] = 0;
    CapCreate(p);
    p->volume = 100;
    p->loop = loop;
    p->bars = bars;
    p->buf = 0;
}

void fn_800D1EDC(const char* name, int volume, u8 loop, u8 bars) {
    MovProc* p;
    if (fn_8023F9F4(name) == 0x40000) {
        name = "Movie/dummy";
    }
    p = (MovProc*)fn_80081050(lbl_80383CC0, (void*)3);
    p->name = (char*)fn_800791B0(0x100);
    fn_802910CC(p->name, name, 0xFE);
    p->name[0xFF] = 0;
    CapCreate(p);
    p->volume = volume;
    p->loop = loop;
    p->bars = bars;
    p->buf = 0;
}

/* The sound of the movie fades out in 100 ms. */
void fn_800D20A4() { fn_80237958(0, 100); }

/* Ends the movie. */
void fn_800D20B0() {
    void* p = fn_80085708("E_THPP");
    if (p) {
        fn_80083DC4(p, 0x63);
    }
}

/* The movie is still running. */
int fn_800D20EC() {
    MovProc* p = (MovProc*)fn_80085708("E_THPP");
    if (p == 0) {
        return 0;
    }
    return !IsEnd(p);
}

int fn_800D2150() { return fn_80085708("E_THPP") != 0; }

#if !TARGET_PC
/* The pool has an empty string here that no function of the DOL uses: one that the link dropped must have made it. This
 * dead helper (force_active off, dead-stripped; declared, so the TU generator keeps it) makes it at its place. */
void fe10_pool_order_800D2188(const char** s);
#pragma push
#pragma force_active off
void fe10_pool_order_800D2188(const char** s) { s[0] = ""; }
#pragma pop
#endif

/* ---- the name of the chapter */

void fn_800D2188(ChapProc* p) {
    p->t = 0;
    p->tex = 0;
    if (fn_8010B100(p->id) == 0) {
        fn_80081A90(p);
        return;
    }
    if (fn_801D09F0() == 0) {
        fn_80290D04(p->path, 0x3F, "window/title/%sch%s.cms", LangStr(), p->id + 1);
    } else {
        fn_80290D04(p->path, 0x3F, "window/title/%sch%s.cms", LangStr(), p->id + 1);
    }
    p->path[0x3F] = 0;
    fn_800068A0(&p->tex, p->path);
}

void fn_800D2294(ChapProc* p) {
    p->t++;
    p->x = 0x40;
    if (p->t < 120.00001f) {
        p->alpha = 0;
    }
    if (p->t >= 120.00001f && p->t <= 210.00002f) {
        p->b85 = 8;
        p->y = fn_8017F68C(4, 156.0f, 116.0f, p->t - 120.00001f, 90.0f);
        p->alpha = fn_8017F68C(0, 0.0f, 255.0f, p->t - 120.00001f, 90.0f);
    }
    if (p->t >= 360.0f && p->t <= 480.00003f) {
        p->alpha = fn_8017F68C(0, 255.0f, 0.0f, p->t - 360.0f, 120.00001f);
    }
    if (p->t > 480.00003f) {
        fn_80083B78(p);
    }
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 0.0f, 1.0f);
    fn_8007E7DC(0xFF);
    fn_8007E374(p->tex, 0, 0x11);
    fn_8007E84C(1);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080348(p->x, p->y, 0.0f, 0.0f);
    {
        int w = 0x1E0;
        int h = 0xA0;
        fn_80080368(p->x + 0x1E0, p->y + 0xA0, w, h);
    }
    fn_800804D4(0xFF, 0xFF, 0xFF, p->alpha);
    fn_80080308();
}

void fn_800D2560(ChapProc* p) {
    if (p->tex) {
        fn_80006A2C(&p->tex);
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_80383CF0[10] = {
    (void*)0x2003, (void*)"E_ChapterNamePlay",
    (void*)0x2100A,                    /* 2 frames */
    (void*)0x2004, (void*)fn_800D2560, /* at the end: frees the picture */
    (void*)0x200F, (void*)fn_800D2188, /* loads it */
    (void*)0x201A, (void*)fn_800D2294, /* every frame, for 8 seconds: fades in, stays, fades out */
    0,
};
#pragma pop
#endif

/* Shows the name of a chapter over the running movie. */
void fn_800D2578(char* id) {
    void* p = fn_80085708("E_THPP");
    if (p) {
        ChapProc* q = (ChapProc*)fn_80081050(lbl_80383CF0, p);
        q->id = id;
        q->tex = 0;
    }
}

/* The name of the movie file for the screen: "x.thp" is "x_n.thp" on a normal one. */
char* fn_800D25D4(char* out, const char* in) {
    if (fn_801D09F0() == 0) {
        char* d;
        strcpy(lbl_803E8E78, in);
        d = fn_80291314(lbl_803E8E78, '.');
        if (d == 0) {
            strcpy(out, in);
        } else {
            *d = 0;
            fn_80290DDC(out, "%s_n.%s", lbl_803E8E78, d + 1);
        }
    } else {
        strcpy(out, in);
    }
    return out;
}
}
