/* The event process, its scripts and the first event triggers: 0x8009DF90..0x8009F630. */
#include "game/rD_8008E3B4/types.h"
#include "game/rD_8008E3B4/u_8009DF28.h"

extern "C" {

typedef struct FlagTable {
    u8 pad0[0x11];
    u8 b11;             /* 0x11 */
    s16 s12;            /* 0x12 */
    u8 pad14[0x144 - 0x14];
    char* names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;

extern FlagTable lbl_803CAB38;
u32 fn_80076D18(const char* s);        /* string hash */
int fn_80291188(const char* a, const char* b); /* strcmp */

extern u32 lbl_804CB700;
extern u8* lbl_804CB810;
extern u8 lbl_80379FA8[];  /* script of E_BMapMain */
extern u8 lbl_80379F58[];  /* script of E_BMapBGMCtrl */
extern u8 lbl_8037DB60[];  /* script of E_BMapPlph */
extern u8 lbl_803C8DA0[];
extern u8 lbl_803C8E80[];
extern u8 lbl_803CA870[];
extern u8 lbl_803E5040[];  /* VM of the events */
extern u8 lbl_803E5088[];  /* VM while the event is suspended */
extern u8 lbl_803EC898[];

void fn_80256A78(f32 v);
void* fn_80083B84(void* cls);
void fn_800846BC(void* cls);
void fn_800C900C(int a, int b);
void fn_80250E38(int k, f32 a, f32 b);
void fn_80250F0C(int k, f32 a, f32 b);
void fn_80250FE0(int k, f32 a, f32 b);
void fn_80250D64(int k, f32 a, f32 b);
u8* fn_80251174(int k);
u8* fn_8025121C(int k);
void* fn_80081050(void* cls, void* parent);
void* fn_80085708(const char* name);
void fn_80084F0C(const char* name);
void fn_800C3568(void* ctx);
void fn_8012FCB0(void);
void fn_8012FCC0(void);
void fn_800450A4(void* p);
void fn_800A248C(void);
void* fn_800A2918(void);
void fn_80083DC4(void* p, int k);
u8* fn_800C3558(void);
#if TARGET_PC
FE10_PROTO void * fn_800C357C(void);
#else
int fn_800C357C(void);
#endif
u8* fn_800C3BC8(void* p);
void* fn_80081194(void* cls, void* parent);
void fn_801D0D58(void* ctx, void* p);
void fn_801D0E18(void* ctx);
void fn_80081A90(void* p);
void fn_80083B78(void* p);
char* fn_8009D948(void* p, int ofs);
int fn_8009EB54(u8* p);
void* fn_8010B1D8(void* x);
void* fn_8002C590(void* x);
void fn_8013F204(void);
void fn_801856F4(void);
void fn_8010E41C(u8* mask, int k);
void fn_80114D00(void* map);
void fn_8010E7F4(void* p, int k);
void fn_8008D75C(void);
int fn_8009394C(void);
u8* fn_80060728(void* p);
char* fn_80118DE8(void* pid);
void* fn_8011906C(void* pid);
void* fn_80076F54(void* p);
int fn_80290D04(char* buf, int n, const char* fmt, ...);
void fn_8014BED4(void* ctx, void* p);

typedef int (*EvCond)(u8*);
typedef struct EvProc {
    u8 pad0[0x30];
    u8* cur;     /* 0x30 */
    int kind;    /* 0x34 */
    EvCond cond; /* 0x38 */
} EvProc;

static inline int flagFind(FlagTable* t, const char* const& name)
{
    u32 h = fn_80076D18(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline BOOL flagSlotUsed(FlagTable* t, int i)
{
    return i >= 0 && i < 0x80 && t->names[i] != NULL;
}

static inline void flagClearBit(FlagTable* t, int i)
{
    if (i >= 0 && i < 0x80) {
        t->bits[i >> 3] &= ~(1 << (i & 7));
    }
}

static inline void flagRegist(char* name)
{
    int i;
    if (flagFind(&lbl_803CAB38, name) < 0) {
        for (i = 0; i < 0x80; i++) {
            if (!flagSlotUsed(&lbl_803CAB38, i)) {
                lbl_803CAB38.names[i] = name;
                lbl_803CAB38.hashes[i] = fn_80076D18(name);
                flagClearBit(&lbl_803CAB38, i);
                break;
            }
        }
    }
}

static inline BOOL flagTestBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return 0;
    }
    return (t->bits[i >> 3] & (1 << (i & 7))) != 0;
}

static inline BOOL flagGetBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return 0;
    }
    return flagTestBit(t, i);
}

static inline BOOL flagGet(FlagTable* t, const char* name)
{
    if (name[0] == 0) {
        return 0;
    }
    return flagGetBit(t, flagFind(t, name));
}

static inline void flagSetBit3(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    t->bits[i >> 3] |= (1 << (i & 7));
}

static inline void flagSetBit2(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagSetBit3(t, i);
}

static inline void flagSetBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagSetBit2(t, i);
}

static inline void flagClrBit3(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    t->bits[i >> 3] &= ~(1 << (i & 7));
}

static inline void flagClrBit2(FlagTable* t, int i)
{
    if (i < 0) {
        return;
    }
    flagClrBit3(t, i);
}

static inline void flagClrBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagClrBit2(t, i);
}

static inline int flagFindV(FlagTable* t, const char* name)
{
    u32 h = fn_80076D18(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline int flagFindR(FlagTable*& q, const char* name, u32& h)
{
    int k;
    h = fn_80076D18(name);
    q = &lbl_803CAB38;
    for (k = 0; k < 0x80; k++, q = (FlagTable*)((u32*)q + 1)) {
        if (h == q->hashes[0] && fn_80291188(q->names[0], name) == 0) {
            return k;
        }
    }
    return -1;
}

struct RunBits { u32 pad : 29; u32 b4 : 1; u32 b2 : 1; u32 b1 : 1; };

#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_8009DF28(void);
void fn_8009DF90(void);
void fn_8009E2C8(int proc);
void fn_8009E328(int proc);
void fn_8009E36C(void);
void fn_8009E3D4(void);
void fn_8009E8CC(s8* proc);
void fn_8009E900(EvProc* e);
void fn_80280EA4(void);

/* The scripts of the three processes. Bits 0-15 of a word are the command, bits 16-31 its argument n (the commands are
 * in the tables lbl_80380FB0, rJ_800799AC/fn_80081050.cpp, and lbl_80381058). Commands used here:
 *   0x2003 name of the process                0x1001 label n
 *   0x2004 called when the process ends       0x100A wait for the next frame
 *   0x2005 called every frame                 0x1108 wait until no fade runs (fn_800C9020)
 *   0x1007 end if the process exists already  0x200F call
 *                                             0x201A loop: call every frame until fn_80083B78 */
#pragma pool_strings off /* the names are objects of their own, in front of the pool of the functions */
/* E_EventCancelFadeOut: the player skips the event. Child of E_Event, which waits for it. */
void* lbl_80381B58[10] = {
    (void*)0x2003, (void*)"E_EventCancelFadeOut",
    (void*)0x1007,
    (void*)0x200F, (void*)fn_8009DF28, /* fade out the picture and the sound */
    (void*)0x1108,
    (void*)0x200F, (void*)fn_8009DF90, /* set the flag gf_canceled: from here on the script skips its commands */
    (void*)0x100A,
    0,
};
#pragma pool_strings on
#endif

void fn_8009DF90(void)
{
    flagSetBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, "gf_canceled"));
    lbl_804CB700 |= 1;
    fn_80256A78(0.0f);
}

static inline BOOL flagGet2(FlagTable* t, const char* const& name)
{
    if (name[0] == 0) {
        return 0;
    }
    return flagGetBit(t, flagFind(t, name));
}

int fn_8009E080(void)
{
    /*P*/
    FlagTable* q;
    u32 h;
    const char* name;
    int i;
/*E*/
    if ((lbl_804CB700 & 1) == 0) {
        if (!flagGet2(&lbl_803CAB38, "gf_canceled")) {
            if (fn_80083B84(lbl_80381B58) == NULL) {
                return 0;
            }
        }
    }
    fn_800846BC(lbl_80381B58);
    name = "gf_canceled";
    i = flagFindR(q, name, h);
    flagClrBit(&lbl_803CAB38, i);
    lbl_804CB700 &= ~1;
    fn_800C900C(0, 0);
    fn_80250E38(1, 1.0f, 266.0f);
    fn_80250F0C(1, 1.0f, 266.0f);
    fn_80250FE0(1, 1.0f, 266.0f);
    return 1;
}

#if !TARGET_PC
#pragma pool_strings off
/* E_Event: runs the script function of one event entry on the VM of the events. fn_8009E554 and fn_8009E900 start it. */
void* lbl_80381B80[21] = {
    (void*)0x2003, (void*)"E_Event",
    (void*)0x54911001,                 /* a label no goto uses */
    (void*)0x2005, (void*)fn_8009E2C8, /* START skips the event */
    (void*)0x200F, (void*)fn_8012FCB0, /* count up lbl_804CB818 (map camera), */
    (void*)0x2004, (void*)fn_8012FCC0, /* and down again when the event ends */
    (void*)0x200F, (void*)fn_80280EA4,
    (void*)0x100A,
    (void*)0x1001,                     /* 0: ResumeEvent (fn_8009E7CC) starts the process here */
    (void*)0x201A, (void*)fn_8009E328, /* the script function, until it is over */
    (void*)0x200F, (void*)fn_8009E36C, /* fade in again, if the event was skipped */
    (void*)0x1108,
    (void*)0x200F, (void*)fn_8009E3D4, /* clear gf_canceled, the volumes back */
    0,
};
#pragma pool_strings on
#endif

static inline void eventStop(void)
{
    int* p = (int*)fn_800C3558();
    u8 v = 0;
    p[8] = v;
    lbl_803C8DA0[0xa1] = v;
}

void fn_8009E3D4(void)
{
    flagClrBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, "gf_canceled"));
    lbl_804CB700 &= ~1;
    fn_800C900C(0, 0);
    fn_80250E38(1, 1.0f, 266.0f);
    fn_80250F0C(1, 1.0f, 266.0f);
    fn_80250FE0(1, 1.0f, 266.0f);
    if (1.0f != *(f32*)(fn_80251174(6) + 0x10)) {
        fn_80250D64(6, 1.0f, 266.0f);
    }
    if (1.0f != *(f32*)(fn_8025121C(6) + 0x10)) {
        fn_80250E38(6, 1.0f, 266.0f);
    }
    eventStop();
}

static inline void clrRun1(void)
{
    lbl_804CB700 &= ~1;
}

#pragma push
#pragma use_lmw_stmw on
void fn_8009E554(void* a, void* parent)
{
    /*P*/
    const char* name;
    FlagTable* q;
    void* x;
    void* p;
    u32 h;
    int i;
/*E*/
    x = fn_80076F54(a);
    if (x != NULL) {
        p = fn_80081194(lbl_80381B80, parent);
        name = "gf_canceled";
        i = flagFindR(q, name, h);
        flagClrBit(&lbl_803CAB38, i);
        clrRun1();
        ((RunBits*)&lbl_804CB700)->b4 = 0;
        *(void**)(fn_800C3558() + 0x20) = p;
        fn_801D0D58(fn_800C3558(), x);
        fn_801D0E18(fn_800C3558());
        if (fn_800C357C() == 0) {
            eventStop();
            fn_80081A90(p);
        }
    }
}
#pragma pop

void fn_8009E694(int stop)
{
    void* p = fn_80083B84(lbl_80381B80);
    if (p != NULL) {
        if (stop) {
            eventStop();
        }
        fn_80081A90(p);
    }
}

/* The script command SuspendEvent: the battle map goes on in the middle of an event, on a VM of its own */
void fn_8009E704(void)
{
    u8* p;
    lbl_804CB700 |= 0x10;
    p = (u8*)fn_80083B84(lbl_80379FA8);
    lbl_804CB620 = p != NULL ? *(u32*)(p + 4) : 0;
    if (p == NULL) {
        fn_80081050(lbl_80379F58, fn_80081194(lbl_80379FA8, fn_80085708("GameController")));
    }
    p = (u8*)fn_80083B84(lbl_8037DB60);
    lbl_804CB624 = p != NULL ? *(u32*)(p + 4) : 0;
    fn_80084F0C("E_Event");
    fn_800C3568(lbl_803E5088);
    fn_8012FCB0();
}

/* The script command ResumeEvent: back to the event */
void fn_8009E7CC(void)
{
    u8* p;
    fn_800450A4(lbl_803CA870);
    fn_800A248C();
    lbl_804CB700 &= 0xFFBFF76F;
    p = (u8*)fn_80083B84(lbl_80379FA8);
    if (lbl_804CB620) {
        *(u32*)(p + 4) = lbl_804CB620;
    } else {
        fn_800846BC(lbl_80379FA8);
    }
    if (lbl_804CB624) {
        u8* q = (u8*)fn_80081194(lbl_8037DB60, p);
        *(u32*)(q + 4) = lbl_804CB624;
    }
    fn_800C3568(lbl_803E5040);
    fn_80083DC4(fn_80081194(lbl_80381B80, fn_800A2918()), 0);
    fn_8012FCC0();
}

#if !TARGET_PC
#pragma pool_strings off
/* E_EventCaller: runs the event entries of one kind (EvProc::kind) that pass the test EvProc::cond */
void* lbl_80381BD4[7] = {
    (void*)0x2003, (void*)"E_EventCaller",
    (void*)0x200F, (void*)fn_8009E8CC, /* the first entry */
    (void*)0x201A, (void*)fn_8009E900, /* the entries up to the next one that waits (E_Event); the end after the last one */
    0,
};
#pragma pool_strings on
#endif

#pragma push
#pragma use_lmw_stmw on
void fn_8009E900(EvProc* e)
{
    /*P*/
    const char* name;
    void* p;
    u8* s;
    u32 z;
    u32 h;
    int i;
    FlagTable* q;
/*E*/
    z = 0;
    while (e->cur != NULL) {
        if ((s8)e->cur[0xc] == e->kind && e->cond(e->cur)) {
            s = e->cur;
            if ((int)(*(u8**)(s + 8))[3] != 0x53) {
                int r;
                p = fn_80081194(lbl_80381B80, e);
                name = "gf_canceled";
                i = flagFindR(q, name, h);
                flagClrBit(&lbl_803CAB38, i);
                lbl_804CB700 &= ~1;
                ((RunBits*)&lbl_804CB700)->b4 = 0;
                *(void**)(fn_800C3558() + 0x20) = p;
                fn_801D0D58(fn_800C3558(), s);
                fn_801D0E18(fn_800C3558());
                if (fn_800C357C() == 0) {
                    *(u32*)(fn_800C3558() + 0x20) = z;
                    lbl_803C8DA0[0xa1] = z;
                    fn_80081A90(p);
                    r = 1;
                } else {
                    r = 0;
                }
                if (r == 0) {
                    e->cur = fn_800C3BC8(e->cur);
                    if (e->cur == NULL) {
                        break;
                    }
                    return;
                }
            }
        }
        e->cur = fn_800C3BC8(e->cur);
    }
    fn_80083B78(e);
}
#pragma pop

/* Trigger condition: 0x18 against b11 (negative: any), then s12 inside 0x14..0x16 (0: always).
   The callers below inline it and also pass it as their EvCond. */
int fn_8009EB54(u8* p)
{
    s16 m = *(s16*)(p + 0x18);
    if (m >= 0 && m != lbl_803CAB38.b11) {
        return 0;
    }
    if (*(s16*)(p + 0x14) == 0) {
        return 1;
    }
    if (*(s16*)(p + 0x14) > lbl_803CAB38.s12) {
        return 0;
    }
    return *(s16*)(p + 0x16) >= lbl_803CAB38.s12;
}

static inline int evRun(void* parent, int kind, EvCond c)
{
    EvProc* q;
    lbl_803E50B0.e = 0;
    q = (EvProc*)fn_80081194(lbl_80381BD4, parent);
    q->kind = kind;
    q->cond = c;
    return 1;
}

int fn_8009EBC4(void* parent)
{
    u8* p = fn_800C3BC8(NULL);
    BOOL found;
    while (p != NULL) {
        if ((int)p[0xc] == 3 && fn_8009EB54(p)) {
            found = 1;
            goto done;
        }
        p = fn_800C3BC8(p);
    }
    found = 0;
done:
    if (!found) {
        return 0;
    }
    return evRun(parent, 3, fn_8009EB54);
}

int fn_8009ECD8(void* parent)
{
    u8* p = fn_800C3BC8(NULL);
    BOOL found;
    while (p != NULL) {
        if ((int)p[0xc] == 6 && fn_8009EB54(p)) {
            found = 1;
            goto done;
        }
        p = fn_800C3BC8(p);
    }
    found = 0;
done:
    if (!found) {
        return 0;
    }
    return evRun(parent, 6, fn_8009EB54);
}

#pragma push
#pragma auto_inline off
int fn_8009EDEC(u8* p)
{
    /*P*/
    u32 h;
    int i;
    FlagTable* q;
    const char* name;
/*E*/
    name = fn_8009D948(p, *(u16*)(p + 0x14));
    if (*name == 0) {
        return 0;
    }
    i = flagFindR(q, name, h);
    return flagGetBit(&lbl_803CAB38, i);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma pop


int fn_8009F390(u8* p)
{
    void* pid = fn_8010B1D8(fn_8009D948(p, *(u16*)(p + 0x14)));
    u8* u = (u8*)fn_8002C590(lbl_803C8E80);
    if (u == NULL) {
        return 0;
    }
    return *(void**)(u + 0xec) == pid;
}

static inline BOOL evAny2(int kind)
{
    u8* p = fn_800C3BC8(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == kind && fn_8009F390(p)) {
            return 1;
        }
        p = fn_800C3BC8(p);
    }
    return 0;
}

int fn_8009F3F0(void* parent)
{
    int r;
    if (fn_8002C590(lbl_803C8E80) == NULL) {
        return 0;
    }
    if (evAny2(0xb)) {
        r = evRun(parent, 0xb, fn_8009F390);
        lbl_804CB700 |= 4;
        return r;
    }
    if (*(u32*)fn_80060728(&lbl_803CAB38) & 3) {
        return 0;
    }
    if (evAny2(0xa)) {
        r = evRun(parent, 0xa, fn_8009F390);
        lbl_804CB700 |= 4;
        return r;
    }
    r = fn_8009394C() != 0;
    if (r) {
        lbl_804CB700 |= 4;
    }
    return r;
}

#pragma push
#pragma use_lmw_stmw on
int fn_8009F630(void* ctx)
{
    char buf[0x40];
    /*P*/
    u32 h;
    int i;
    u8* u;
    FlagTable* w;
    void* q;
/*E*/
    if (!(*(u32*)(lbl_803C8E80 + 0x15ec) & 0x1000)) {
        return 0;
    }
    u = *(u8**)(lbl_803C8E80 + 0x3f0);
    fn_80290D04(buf, 0x3f, "G_TRIANGLE_%s", fn_80118DE8(*(void**)(u + 0xec)));
    i = flagFindR(w, buf, h);
    flagSetBit(&lbl_803CAB38, i);
    q = fn_8011906C(*(void**)(u + 0xec));
    if (fn_80076F54(q) == NULL) {
        return 0;
    }
    fn_8014BED4(q, ctx);
    return 1;
}
#pragma pop

}
