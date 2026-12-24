/* Layouts, one original file (0x800D2690-0x800D4538): the parts of a layout (layout.h), the process "E_Rect" that shows
 * one, and the processes that change it over time ("E_RectInstFader": the opacity, "E_RectCurve": any of its values). */
#include "game/rK_800CF8BC/types.h"
#include "game/rK_800CF8BC/layout.h"

#pragma use_lmw_stmw on

/* The string of the functions is a pool in .rodata (lbl_803664C4). */
#pragma pool_strings on
#pragma readonly_strings on

/* E_RectInstFader */
struct FadeProc {
    u8 proc[0x30];
    LayProc* win; /* 0x30 */
    int t;        /* 0x34 frames */
    int d;        /* 0x38 */
    int from;     /* 0x3C opacity */
    int to;       /* 0x40 */
};

/* E_RectCurve */
struct TweenProc {
    u8 proc[0x18];
    LayProc* parent; /* 0x18 */
    u8 pad1C[0x14];
    LayProc* win; /* 0x30 */
    u8 k;         /* 0x34 which value (fn_800D3D00) */
    u8 type;      /* 0x35 kind of curve (fn_8017F68C) */
    u8 pad36[2];
    f32 t;        /* 0x38 milliseconds */
    f32 dur;      /* 0x3C */
    f32 from;     /* 0x40 */
    f32 to;       /* 0x44 */
};

/* A place for a talking face, as in rG_800A3D88/face.h */
struct FacePos {
    s16 x, y;
    s16 flags;
};
extern FacePos lbl_803E50F0[];

extern u32 lbl_804CB700;

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80383D68[];
extern u8 lbl_80383DD4[];
extern u8 lbl_80383E1C[];
#define sRectFader lbl_80383D68
#define sRectCurve lbl_80383DD4
#define sRect lbl_80383E1C
extern char* lbl_804CB718;
extern LayProc* lbl_804CB71C;
extern u8 lbl_804CB720;
#else
/* The variables of the file, .sbss 0x804CB718-0x804CB728: what the searches through the layout processes look for and
 * what they have found. */
char* lbl_804CB718;    /* id of a layout (fn_800D41E4) */
LayProc* lbl_804CB71C; /* its process */
u8 lbl_804CB720;       /* one of them has a fence (fn_800D44D4) */
#endif

extern "C" {
int fn_801D09F0(); /* nonzero: wide screen */
int fn_80291188(const char*, const char*); /* strcmp */
f32 fn_8017F68C(int, f32, f32, f32, f32);

/* processes */
void* fn_80081050(void*, void*);
void fn_80081A90(void*);
void fn_80083B78(void*);
void fn_80083E90(void*, void*); /* calls a function for each process of a script */
void fn_800846BC(void*);        /* ends the processes of a script */
#if TARGET_PC
FE10_PROTO ptr32<LayProc> fn_8014C828(void);
#else
LayProc* fn_8014C828(); /* the background of the conversation */
#endif

/* files, messages */
void fn_800068EC(void*, const char*, int);
void fn_80006A2C(void*);
int fn_80006CC8(void*, int); /* the picture has a palette */
void* fn_80077064(const char*);
void* fn_80079958(int, int);
void fn_80079978(void*);
void fn_8023F1A0(char*, int);
const char* fn_800D0864(const char*);
int fn_800CA3DC(const char*, int, f32); /* width of a text */
LayColor* fn_800CD204(int);

/* the movie player */
void* fn_802356AC();
int fn_8024DE78();
int fn_80236384(char*, int, int); /* THPPlayerOpen */
void fn_8023662C();               /* THPPlayerClose */
int fn_80236680();                /* THPPlayerCalcNeedMemory */
void fn_80236738(void* buf);      /* THPPlayerSetBuffer */
int fn_80236A5C(int, int, int);   /* THPPlayerPrepare */
void fn_80236CDC();               /* THPPlayerPlay */
void fn_80236D3C();               /* THPPlayerStop */
void fn_8023721C(void*, int, int, int, LayColor, int, int); /* THPPlayerDrawCurrentFrame */
void fn_8023731C(void*);          /* THPPlayerGetVideoInfo */
int fn_802373AC();                /* THPPlayerGetState: 1 prepared, 5 error */
void fn_802373BC();               /* THPPlayerDrawDone */

/* the backgrounds */
void fn_8014D9FC(LayProc*, u8*);
void fn_8014E314(LayProc*);
void fn_8014ECD4(LayProc*, f32);
void fn_8014ED80(LayProc*, f32);

/* drawing */
void fn_8007E154();
void fn_8007E164();
void fn_8007E174(void*, int);
#if TARGET_PC
FE10_PROTO void fn_8007E374(void*, p32arg, int);
FE10_PROTO void fn_8007E41C(void*, p32arg, int, int);
#else
void fn_8007E374(void*, int, int);
void fn_8007E41C(void*, int, int, int);
#endif
void fn_8007E4E4(f32, f32, f32, f32);
void fn_8007E5C0(f32, f32, f32, f32, f32, f32, f32, f32);
void fn_8007E7DC(int);
void fn_8007E7E8(int);
void fn_8007E84C(int);
void fn_800800D4(int);
void fn_80080308();
void fn_8008031C(f32);
void fn_80080330(f32, f32);
void fn_80080388(f32, f32, f32, f32);
void fn_800803C8(f32, f32, f32, f32);
void fn_800803F0(f32, f32, f32, f32);
void fn_80080410(f32, f32, f32, f32);
void fn_80080494();
void fn_800804F4(u8);
void fn_80080508(LayColor);
void fn_80080578(int);
#if TARGET_PC
FE10_PROTO void fn_80080928(ptr32<const void>, ptr32<const void>);
#else
void fn_80080928(void*, void*);
#endif
void fn_80080940(LayColor, LayColor, LayColor, LayColor);
void fn_80080ABC(int, f32);
void fn_80080B70(int, f32);
void fn_80080C24(const char*);

void fn_800D43B8(LayRecord* p, int t);

/* ---- type 7: a movie */

void fn_800D2690(LayMovie* p, LayColor c, int a, int b, f32 f) {
    void* v = fn_802356AC();
    c.r = (c.r * b) >> 7;
    c.g = (c.g * b) >> 7;
    c.b = (c.b * b) >> 7;
    c.a = (c.a * (a + 1)) >> 8;
    fn_8023721C(v, p->x, p->y, f, c, p->w, p->h);
    fn_802373BC();
}

void fn_800D2768(LayMovie* p) {
    fn_80236384(p->path, p->flags & 1, fn_8024DE78() == 3);
    fn_8023731C(&p->w);
    p->buf = fn_80079958(fn_80236680(), 0x40);
    fn_80236738(p->buf);
    fn_80236A5C(0, (p->flags >> 1) & 1, 0);
}

void fn_800D27E0(LayMovie* p, int a) {
    switch (fn_802373AC()) {
    case 1:
        fn_80236CDC();
        break;
    case 5:
        break;
    }
    fn_8007E154();
    fn_8007E174(0, 0x410);
    fn_8007E164();
    fn_800800D4(0xC);
    fn_8008031C(p->z);
    fn_800804F4(a);
    fn_80080928(fn_800D2690, p);
    fn_80080308();
}

void fn_800D2890(LayMovie* p) {
    fn_80236D3C();
    fn_8023662C();
    if (p->buf) {
        fn_80079978(p->buf);
        p->buf = 0;
    }
}

/* ---- types 1 and 6: a picture */

void fn_800D28D8(LayPic* p) {
    if (!(p->flags & 0x80)) {
        int f = 0;
        if (p->flags & 1) {
            f |= 0x20;
        }
        if (p->flags & 4) {
            f |= 0x80;
        }
        if (p->flags & 8) {
            f |= 0x1000;
        }
        if (p->flags & 0x10) {
            f |= 0x2000;
        }
        fn_800068EC(&p->tex, p->path, f);
        if (fn_80006CC8(p->tex, p->image)) {
            p->flags |= 2;
            p->tlut = 0;
        }
        p->flags |= 0x80;
    }
}

void fn_800D2980(LayPic* p) {
    if (p->flags & 0x80) {
        fn_80006A2C(&p->tex);
        p->flags &= 0x7F;
    }
}

/* a: the opacity; 0x100 more: the picture is laid over another one (layouts of mode 2) */
void fn_800D29C8(LayPic* p, int a) {
    int f;
    if (!(p->flags & 0x80)) {
        p->load(0);
    }
    f = 0x10;
    if (a >= 0x100) {
        f = 0x20;
        a -= 0x100;
    }
    if (a != 0) {
        s16 dx, dy;
        fn_8007E154();
        if (p->flags & 2) {
            fn_8007E41C(p->tex, p->image, p->tlut, f | 1);
        } else {
            fn_8007E374(p->tex, p->image, f | 1);
        }
        fn_8007E164();
        dx = p->u1 - p->u0;
        if (dx < 0) {
            dx = -dx;
        }
        dy = p->v1 - p->v0;
        if (dy < 0) {
            dy = -dy;
        }
        if (p->x1 == p->x0) {
            p->x1 = p->x0 + dx;
        }
        if (p->y1 == p->y0) {
            p->y1 = p->y0 + dy;
        }
        {
            u8 al = a;
            if (al == 0xFF) {
                al = p->alpha;
            }
            fn_800800D4(1);
            fn_8008031C(p->z);
            fn_800803F0(p->x0, p->y0, p->x1, p->y1);
            fn_80080410(p->u0, p->v0, p->u1, p->v1);
            fn_800804F4(al);
            fn_80080308();
        }
    }
}

#pragma use_lmw_stmw off
void fn_800D2BD0(LayPicGrad* p, int a) {
    fn_8007E154();
    if (p->flags & 2) {
        fn_8007E41C(p->tex, p->image, p->tlut, 0x11);
    } else {
        fn_8007E374(p->tex, p->image, 0x11);
    }
    fn_8007E164();
    if (p->x1 == p->x0) {
        p->x1 = p->x0 + p->u1 - p->u0;
    }
    if (p->y1 == p->y0) {
        p->y1 = p->y0 + p->v1 - p->v0;
    }
    {
        u8 al = a;
        LayColor c0, c1, c2, c3;
        if (al == 0xFF) {
            al = p->alpha;
        }
        c0.r = p->c[0].r;
        c0.g = p->c[0].g;
        c0.b = p->c[0].b;
        c0.a = (al * p->c[0].a) >> 8;
        c1.r = p->c[1].r;
        c1.g = p->c[1].g;
        c1.b = p->c[1].b;
        c1.a = (al * p->c[1].a) >> 8;
        c2.r = p->c[2].r;
        c2.g = p->c[2].g;
        c2.b = p->c[2].b;
        c2.a = (al * p->c[2].a) >> 8;
        c3.r = p->c[3].r;
        c3.g = p->c[3].g;
        c3.b = p->c[3].b;
        c3.a = (al * p->c[3].a) >> 8;
        fn_800800D4(3);
        fn_8008031C(p->z);
        fn_800803F0(p->x0, p->y0, p->x1, p->y1);
        fn_80080410(p->u0, p->v0, p->u1, p->v1);
        fn_80080578(0);
        fn_80080940(c0, c1, c2, c3);
        fn_80080308();
    }
}
#pragma use_lmw_stmw on

/* ---- type 3: a line of text */

void fn_800D2E48(LayText* p, int a) {
    f32 x = 0.0f;
    const char* s = fn_800D0864(p->msg);
    switch (p->align) {
    case -1:
        x = p->x;
        break;
    case 0:
        x = p->x - fn_800CA3DC(s, -1, 1.0f) / 2;
        break;
    case 1:
        x = p->x - fn_800CA3DC(s, -1, 1.0f);
        break;
    }
    fn_8007E154();
    fn_8007E174(0, 0x13);
    fn_8007E164();
    fn_800800D4(5);
    fn_80080330(x, p->y);
    fn_8008031C(p->z);
    fn_80080508(*fn_800CD204(p->color));
    fn_800804F4(a);
    fn_80080ABC(p->b10, 2.0f);
    fn_80080B70(p->b11, 1.0f);
    fn_80080C24(s);
    fn_80080308();
}

/* ---- type 4: the places of the faces */

static inline void PlaceSet(FacePos* o, s16 x, s16 y, u8 flags) {
    o->x = x;
    o->y = y;
    o->flags = flags;
}

void fn_800D3008(LayPlaces* p) {
    int n = 0;
    int i;
    for (i = 0; i < p->n; i++) {
        switch (p->e[i].kind) {
        case 0:
            PlaceSet(&lbl_803E50F0[(s8)n++], p->e[i].x, p->e[i].y, p->e[i].flags);
            break;
        }
    }
}

/* ---- type 5: a rectangle */

/* The packed colours are a local LayColor[4] (kept in memory) passed by value to this inline, whose copies of its
 * parameters are what fn_80080940 gets the addresses of. */
typedef void (*GradFn)(LayColor*, LayColor*, LayColor*, LayColor*);
static inline void grad(LayColor a, LayColor b, LayColor c, LayColor d) { ((GradFn)fn_80080940)(&a, &b, &c, &d); }

#pragma use_lmw_stmw off
void fn_800D306C(LayRect* p) {
    fn_8007E154();
    fn_8007E174(0, 0x10);
    fn_8007E164();
    fn_800800D4(3);
    fn_8008031C(p->z);
    fn_800803F0(p->x0, p->y0, p->x1, p->y1);
    fn_80080578(0);
    {
        LayColor c[4];
        *(u32*)&c[0] = p->c[0].a + (p->c[0].b << 8) + ((p->c[0].r << 24) + (p->c[0].g << 16));
        *(u32*)&c[1] = p->c[1].a + (p->c[1].b << 8) + ((p->c[1].r << 24) + (p->c[1].g << 16));
        *(u32*)&c[2] = p->c[2].a + (p->c[2].b << 8) + ((p->c[2].r << 24) + (p->c[2].g << 16));
        *(u32*)&c[3] = p->c[3].a + (p->c[3].b << 8) + ((p->c[3].r << 24) + (p->c[3].g << 16));
        grad(c[0], c[1], c[2], c[3]);
    }
    fn_80080308();
}
#pragma use_lmw_stmw on

/* ---- the layout */

/* Draws the parts, of an animation those at step f. The bare float condition `if (a)` compares a with 0.0f in that order
 * (fcmpu a,0); `a != 0.0f` puts the literal first. */
void fn_800D3218(Layout* l, f32 f) {
    u8 m = l->mode;
    if (m == 0) {
        int i;
        for (i = l->n - 1; i >= 0; i--) {
            l->parts[i]->draw(0xFF);
        }
    } else if (m == 2) {
        int i = f;
        int next = (i + 1) % l->n;
        f32 a = 255.99f * (f - (f32)(int)f);
        if (a) {
            l->parts[next]->draw(256.0f + a);
        }
        l->parts[i]->draw(0x1FF - (int)a);
    } else if (m == 1) {
        l->parts[(int)f]->draw(0xFF);
    }
}

/* The point about which the layout is scaled and turned: the middle of its first picture. The compiler inlines it into
 * fn_800D339C by itself, and the link drops the function (so it must not be force_active); but its 0.5f stands in front
 * of the numbers of fn_800D339C. */
#pragma push
#pragma force_active off
static void SetCenter(LayProc* p) {
    LayPic* pic;
    p->h = 0.0f;
    p->w = 0.0f;
    pic = (LayPic*)p->l->parts[0];
    switch (pic->type) {
    case 1:
        p->w = pic->u1 - pic->u0;
        p->h = pic->v1 - pic->v0;
        break;
    }
    p->w *= 0.5f;
    p->h *= 0.5f;
}
#pragma pop

void fn_800D339C(LayProc* p, const char* name) {
    Layout* l;
    int i;
    Layout* q;
    p->z = 0.0f;
    p->y = 0.0f;
    p->x = 0.0f;
    p->h = 0.0f;
    p->w = 0.0f;
    p->sy = 1.0f;
    p->sx = 1.0f;
    p->rot = 0.0f;
    p->alpha = 0xFF;
    p->bright = 0x80;
    p->fence = 0;
    l = (Layout*)fn_80077064(name);
    p->l = l;
    q = l;
    for (i = 0; i < l->n; i++) {
        fn_800D43B8(q->parts[0], q->parts[0]->type);
        if (q->parts[0]->type == 2) {
            ((LayTalk*)q->parts[0])->z = l->z;
        }
        q->parts[0]->load(l->wide);
        q = (Layout*)((u8*)q + 4);
    }
    switch (p->l->effect) {
    case 1:
        fn_8014D9FC(p, &p->alpha);
        break;
    case 2:
        fn_8014E314(p);
        break;
    case 3:
        fn_8014ECD4(p, -1.0f);
        break;
    case 4:
        fn_8014ED80(p, -1.0f);
        break;
    }
    SetCenter(p);
    if (p->l->bright != 0 && p->l->bright != 0xFF) {
        p->bright = (p->l->bright >> 1) + 1;
    }
    p->cur = 0.0f;
    if (p->l->n == 1 || p->l->time == 0.0f) {
        p->frames = 1.0f;
        p->rate = 0.0f;
    } else {
        p->frames = p->l->n;
        p->rate = p->frames / (60.0f * p->l->time);
    }
    if (fn_801D09F0() && (p->l->wide & 0x80)) {
        fn_800068EC(&p->fence, "/window/fence.tpl", 0x80);
    }
}

static inline LayColor White() {
    LayColor c = {0xFF, 0xFF, 0xFF, 0xFF};
    return c;
}

static inline LayColor ClearWhite() {
    LayColor c = {0xFF, 0xFF, 0xFF, 0x00};
    return c;
}

/* Draws the layout and, on wide screens, the two fences. The two fence colours come from inlines returning by value: so
 * the colour objects sit one inline down, below the by-value colour arguments of the two fn_80080940 calls. */
#pragma use_lmw_stmw off
void fn_800D363C(LayProc* p) {
    f32 z = p->z + p->l->z;
    fn_8007E154();
    fn_8007E5C0(p->x, p->y, z, p->w, p->h, p->sx, p->sy, p->rot);
    switch (p->l->wide & 7) {
    case 1:
        fn_8007E84C(1);
        break;
    case 2:
        fn_8007E84C(2);
        break;
    case 4:
        fn_8007E84C(3);
        break;
    case 3:
        break;
    }
    fn_8007E7DC(p->alpha);
    fn_8007E7E8(p->bright);
    fn_8007E164();
    fn_800D3218(p->l, p->cur);
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E7E8(0x80);
    fn_8007E164();
    if (p->fence) {
        fn_8007E154();
        fn_8007E4E4(0.0f, 0.0f, 20.0f, 1.0f);
        fn_8007E7DC(p->alpha);
        fn_8007E374(p->fence, 0, 0x11);
        fn_8007E164();

        LayColor c0 = White();
        LayColor c1 = ClearWhite();
        fn_800800D4(1);
        fn_80080388(0.0f, 0.0f, 72.0f, 448.0f);
        fn_800803C8(0.0f, 0.0f, 72.0f, 448.0f);
        fn_80080308();
        fn_800800D4(3);
        fn_80080388(72.0f, 0.0f, 20.0f, 448.0f);
        fn_800803C8(72.0f, 0.0f, 20.0f, 448.0f);
        fn_80080578(0);
        fn_80080940(c0, c1, c0, c1);
        fn_80080308();
        fn_800800D4(3);
        fn_80080388(516.0f, 0.0f, 20.0f, 448.0f);
        fn_800803C8(72.0f, 0.0f, 20.0f, 448.0f);
        fn_80080494();
        fn_80080578(0);
        fn_80080940(c1, c0, c1, c0);
        fn_80080308();
        fn_800800D4(1);
        fn_80080388(536.0f, 0.0f, 72.0f, 448.0f);
        fn_800803C8(0.0f, 0.0f, 72.0f, 448.0f);
        fn_80080494();
        fn_80080308();

        fn_8007E154();
        fn_8007E7DC(0xFF);
        fn_8007E7E8(0x80);
        fn_8007E164();
    }
}
#pragma use_lmw_stmw on

void fn_800D3928(LayProc* p, f32 f) { p->z = f - (f32)p->l->z; }
f32 fn_800D395C(LayProc* p) { return p->z + (f32)p->l->z; }

void fn_800D3990(LayProc* p) {
    if (p->fence) {
        fn_80006A2C(&p->fence);
        p->fence = 0;
    }
}

/* Puts the layout into a corner, to an edge or into the middle of the screen: a is the key of a number pad. */
void fn_800D39D4(LayProc* p, int a) {
    f32 h = 0.0f;
    f32 w = h;
    LayPic* pic = (LayPic*)p->l->parts[0];
    switch (pic->type) {
    case 1:
        w = pic->u1 - pic->u0;
        h = pic->v1 - pic->v0;
        break;
    }
    w = 608.0f - w;
    h = 448.0f - h;
    {
        f32 cx = w / 2.0f;
        f32 cy = h / 2.0f;
        switch (a) {
        case 1:
            p->y = h;
            p->x = 0.0f;
            break;
        case 2:
            p->x = cx;
            p->y = h;
            break;
        case 3:
            p->x = w;
            p->y = h;
            break;
        case 4:
            p->y = cy;
            p->x = 0.0f;
            break;
        case 5:
            p->x = cx;
            p->y = cy;
            break;
        case 6:
            p->x = w;
            p->y = cy;
            break;
        case 7:
            p->x = 0.0f;
            p->y = 0.0f;
            break;
        case 8:
            p->x = cx;
            p->y = 0.0f;
            break;
        case 9:
            p->x = w;
            p->y = 0.0f;
            break;
        }
    }
}

/* ---- fades */

void fn_800D3B00(FadeProc* p) {
    LayProc* w = p->win;
    p->t++;
    w->alpha = fn_8017F68C(0, p->from, p->to, p->t, p->d);
    if (p->t >= p->d) {
        fn_80083B78(p);
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off /* the names of the processes are objects of their own */
static void* sRectFader[5] = { /* 0x80383D68 */
    (void*)0x2003, (void*)"E_RectInstFader",
    (void*)0x201A, (void*)fn_800D3B00, /* every frame, until it is done */
    0,
};
#pragma pop
#endif

/* The layout appears in d frames. */
void fn_800D3BCC(LayProc* w, int d) {
    FadeProc* p = (FadeProc*)fn_80081050(sRectFader, w);
    p->win = w;
    p->t = 0;
    p->d = d;
    p->from = 0;
    p->to = 0xFF;
    w->alpha = 0;
}

/* It fades out. */
void fn_800D3C30(LayProc* w, int d) {
    FadeProc* p = (FadeProc*)fn_80081050(sRectFader, w);
    p->win = w;
    p->t = 0;
    p->d = d;
    p->from = w->alpha;
    p->to = 0;
}

/* It fades out and ends. */
void fn_800D3C90(LayProc* w, int d) {
    FadeProc* p = (FadeProc*)fn_80081050(sRectFader, w);
    p->win = w;
    p->t = 0;
    p->d = d;
    p->from = w->alpha;
    p->to = 0;
    w->sleep = d;
}

u8 fn_800D3CF4(LayProc* p) { return p->l->bD; }

/* ---- the values of a layout by number; 123456792.0f stands for the present one */

void fn_800D3D00(LayProc* p, u8 k, f32 f) {
    if (123456792.0f != f) {
        switch (k) {
        case 0: p->x = f; break;
        case 1: p->y = f; break;
        case 2: p->z = f; break;
        case 3: p->w = f; break;
        case 4: p->h = f; break;
        case 5: p->sx = f; break;
        case 6: p->sy = f; break;
        case 7: p->sx = f; p->sy = f; break;
        case 8: p->rot = f; break;
        case 9: p->alpha = (int)f; break;
        case 10: p->bright = (int)f; break;
        }
    }
}

f32 fn_800D3DA8(LayProc* p, u8 k) {
    switch (k) {
    case 0: return p->x;
    case 1: return p->y;
    case 2: return p->z;
    case 3: return p->w;
    case 4: return p->h;
    case 5: case 7: return p->sx;
    case 6: return p->sy;
    case 8: return p->rot;
    case 9: return p->alpha;
    case 10: return p->bright;
    }
    return 0.0f;
}

void fn_800D3E58(TweenProc* p) {
    p->t += 16.666666f;
    if (p->t >= p->dur) {
        p->t = p->dur;
        fn_80083B78(p);
    }
    fn_800D3D00(p->win, p->k, fn_8017F68C(p->type, p->from, p->to, p->t, p->dur));
}

void fn_800D3ECC(TweenProc* p) { fn_800D3D00(p->win, p->k, p->to); }

#if !TARGET_PC
#pragma push
#pragma pool_strings off
static void* sRectCurve[7] = { /* 0x80383DD4 */
    (void*)0x2003, (void*)"E_RectCurve",
    (void*)0x2004, (void*)fn_800D3ECC, /* at the end: the value is exactly the last one */
    (void*)0x201A, (void*)fn_800D3E58, /* every frame, until it is done */
    0,
};
#pragma pop
#endif

/* Lets value k go from one number to another in dur milliseconds. */
void fn_800D3EE0(LayProc* w, int k, int type, f32 from, f32 to, f32 dur) {
    if ((lbl_804CB700 & 3) != 0 || dur == 0.0f) {
        fn_800D3D00(w, k, to);
    } else if (from == to) {
        fn_800D3D00(w, k, from);
    } else {
        TweenProc* q = (TweenProc*)fn_80081050(sRectCurve, w);
        q->win = q->parent;
        q->k = k;
        q->type = type;
        if (123456792.0f == from) {
            q->from = fn_800D3DA8(q->win, k);
        } else {
            q->from = from;
        }
        q->to = to;
        q->dur = (int)dur;
        q->t = 0.0f;
        fn_800D3D00(w, k, from);
    }
}

/* ---- the process of a layout */

void fn_800D40C8(LayProc* p) {
    p->cur += p->rate;
    if (p->cur >= p->frames) {
        p->cur -= p->frames;
    }
    fn_800D363C(p);
}

void fn_800D40F4(LayProc* p) {
    int i;
    Layout* q;
    Layout* l = p->l;
    if (l) {
        q = l;
        i = 0;
        for (; i < l->n; i++) {
            q->parts[0]->free();
            q = (Layout*)((u8*)q + 4);
        }
        if (p->fence) {
            fn_80006A2C(&p->fence);
        }
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
static void* sRect[7] = { /* 0x80383E1C */
    (void*)0x2003, (void*)"E_Rect",
    (void*)0x2004, (void*)fn_800D40F4, /* at the end: frees the parts */
    (void*)0x201A, (void*)fn_800D40C8, /* every frame: the next step, draws */
    0,
};
#pragma pop
#endif

LayProc* fn_800D4188(const char* name, void* parent) {
    LayProc* p = (LayProc*)fn_80081050(sRect, parent ? parent : (void*)3);
    fn_800D339C(p, name);
    return p;
}

void fn_800D41E4(LayProc* p) {
    if (fn_80291188(p->l->name, lbl_804CB718) == 0) {
        lbl_804CB71C = p;
    }
}

/* The process that shows a layout; "TBG" is the background of the conversation. */
static inline LayProc* WinFind(char* s) {
    if (s[0] == 'T' && s[1] == 'B' && s[2] == 'G' && s[3] == 0) {
        return fn_8014C828();
    }
    lbl_804CB71C = 0;
    lbl_804CB718 = s;
    fn_80083E90(sRect, fn_800D41E4);
    return lbl_804CB71C;
}

LayProc* fn_800D4228(char* s) { return WinFind(s); }

/* Takes a layout away, or all of them (0). */
void fn_800D42A0(char* s) {
    if (s == 0) {
        fn_800846BC(sRect);
    } else {
        LayProc* p = WinFind(s);
        if (p) {
            fn_80081A90(p);
        }
    }
}

/* Asks for the picture files of a layout ahead of time. */
void fn_800D433C(const char* name) {
    int i;
    Layout* q;
    Layout* l = (Layout*)fn_80077064(name);
    i = 0;
    q = l;
    for (; i < l->n; i++) {
        LayPic* p = (LayPic*)q->parts[0];
        switch (p->type) {
        case 1:
            fn_8023F1A0(p->path, 0);
            break;
        }
        q = (Layout*)((u8*)q + 4);
    }
}
}

#if TARGET_PC /* the port takes the class tables from the dtk split and stores them by hand */
extern u8 lbl_80383E58[], lbl_80383E6C[], lbl_80383E80[], lbl_80383E94[], lbl_80383EA8[], lbl_80383EBC[];
#define LAY_MAKE(cls, table) if (p) { ((LayTalk*)p)->vt = table; }
#else
inline void* operator new(unsigned long, void* p) { return p; }
#define LAY_MAKE(cls, table) new (p) cls /* tests the address, stores the table */
#endif
extern u8 lbl_80386B50[]; /* class table of TalkPart, a TalkPartVt (rL_80133EB4/u_80148604.h) */

extern "C" {
/* Makes an object of a record. */
void fn_800D43B8(LayRecord* p, int t) {
    switch (t) {
    case 1:
        LAY_MAKE(LayPic, lbl_80383EBC);
        p->type = t;
        p->size = 0x24;
        return;
    case 2:
        if (p) {
            ((LayTalk*)p)->vt = lbl_80386B50;
        }
        p->type = t;
        p->size = 0x30;
        return;
    case 3:
        LAY_MAKE(LayText, lbl_80383E94);
        p->type = t;
        p->size = 0x18;
        return;
    case 4:
        LAY_MAKE(LayPlaces, lbl_80383E80);
        p->type = t;
        p->size = 0x14;
        return;
    case 5:
        LAY_MAKE(LayRect, lbl_80383E6C);
        p->type = t;
        p->size = 0x20;
        return;
    case 6:
        LAY_MAKE(LayPicGrad, lbl_80383EA8);
        p->type = t;
        p->size = 0x34;
        return;
    case 7:
        LAY_MAKE(LayMovie, lbl_80383E58);
        p->type = t;
        p->size = 0x24;
        return;
    }
}

void fn_800D44D4(LayProc* p) {
    if (p->fence) {
        lbl_804CB720 = 1;
    }
}

/* Is there a fence on the screen? */
u8 fn_800D44EC() {
    lbl_804CB720 = 0;
    fn_80083E90(sRect, fn_800D44D4);
    return lbl_804CB720;
}

/* Methods that do nothing: inline in the classes of the original, so their code stands behind the rest of the file. */
void fn_800D4528(LayRect*, int) {}
void fn_800D452C(LayText*, int) {}
void fn_800D4530(LayPart*) {}
void fn_800D4534(LayPart*, int) {}
}
