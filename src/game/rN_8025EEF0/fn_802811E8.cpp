/* fn_802811E8: save record list screen, setup. Loads the texture, registers the draw callback (fn_802818FC), fills the
   record vector from the save (last record first), pads it to four rows and creates the scroll bar.
   Proposed name: SaveRecord_Init.
   Register levers: both loops are written in the function body; the grown capacity has its own variable (assigned back
   to the old one, the parameter and the counter are coloured above the hoisted constants); the new element is stored
   through the buffer's end pointer. */
#include "game/rN_8025EEF0/calls.h"

extern "C" {
extern char __files[];
extern const char* lbl_80392AE0[][2];
extern char lbl_804CA798[8];
int fn_80290B48(void*, const char*, ...);               /* fprintf */
void fn_80291BD0(void);                                 /* abort */
void* fn_80079150(u32);                                 /* operator new */
void* fn_8001D3B4(const char* s);
void* fn_80177284(void (*f)(void*), void* p);           /* register draw callback */
void fn_802818FC(void* p);
struct Rec;
u8 fn_802457BC(void* save);                             /* number of records */
Rec* fn_80245878(void* save, int i);                    /* record i */
void* fn_80179660(void* p);                             /* scroll bar: constructor and setters */
void fn_8017985C(void* p, int a);
void fn_80179864(void* p, int a);
void fn_801798A8(void* p, int a);
void fn_80179A7C(void* p, int a);
void fn_8017980C(void* p, int a, int b, int c);
}
inline void* operator new(unsigned long, void* p) { return p; }

#pragma pool_strings on
#pragma readonly_strings on     /* "vector length error" is in .rodata (0x80373A78) */

/* One row of the list. The two u64 members give the original's copy order (low word stored first). */
struct Rec {
    u64 p0;
    s8 kind;        /* -1: empty row */
    u8 lv;
    s16 id;
    u32 pts;
    u64 time;
    Rec() {}
    Rec(const Rec& o) : p0(o.p0), kind(o.kind), lv(o.lv), id(o.id), pts(o.pts), time(o.time) {}
};

static inline const u32& Max(const u32& a, const u32& b) { return a < b ? b : a; }
static inline void msgOut(const char* m, void* f) {
    fn_80290B48(f, m);
    fn_80291BD0();
}
static inline void lengthError() { msgOut("vector length error", __files + 0xA0); }

/* Room for n rows. Not static: its literal is a writable object of its own (0x80392B64, the first of those described in
   clear_record.h, because the compiler reads this function after them); the name must be unique in the link. */
inline Rec* clearRecAlloc(u32 n) {
    Rec* mem = (Rec*)fn_80079150(n * sizeof(Rec));
    if (mem == 0) {
        fn_80290B48(__files + 0xA0, "Memory allocation failure");
        fn_80291BD0();
    }
    return mem;
}

/* The library's vector<Rec>, with its split buffer. */
#define MAX_SIZE 0x0AAAAAAA
struct SplitBuffer {
    Rec* first;
    u32 size;
    u32 cap;
    void* alloc;
    u32 start;
    SplitBuffer(u32 z, void* a) { first = (Rec*)z; size = z; cap = z; alloc = a; start = z; }
    ~SplitBuffer() { if (first) { size = 0; fn_80079210(first); } }
};
struct RecVec {
    Rec* data;
    u32 size;
    u32 cap;
    Rec* begin() { return data; }
    Rec* end() { return data + size; }
};
static inline void push_back(RecVec* v, const Rec& x) {
    u32 t1;
    u32 t2;
    u32 s;
    u32 c;
    u32 ns;
    u32 n;
    Rec* mem;
    u32 cc;
    u32 nc;
    u32 oc;
    Rec* od;
    Rec* b;
    Rec* e;
    Rec* d;
    s = v->size;
    c = v->cap;
    if (s < c) {
        ns = s + 1;
        v->size = ns;
        v->data[ns - 1] = x;
    } else {
        if (MAX_SIZE - c < 1) lengthError();
        SplitBuffer buf(0, &v->cap);
        n = v->size + 1 - v->cap;
        cc = v->cap;
        if (n > MAX_SIZE - cc) lengthError();
        if (cc < 0x38E38E3) {
            t1 = (cc + 1) * 3 / 5;
            nc = cc + Max(t1, n);
        } else if (cc < 0x71C71C6) {
            t2 = (cc + 1) / 2;
            nc = cc + Max(t2, n);
        } else {
            nc = MAX_SIZE;
        }
        if (nc > MAX_SIZE) lengthError();
        mem = clearRecAlloc(nc);
        buf.first = mem;
        buf.cap = nc;
        buf.start = v->size;
        Rec* end = buf.first + buf.start + buf.size;
        *end = x;
        d = buf.first + buf.start;
        buf.size++;
        b = v->begin();
        e = v->end();
        while (e > b) {
            --e;
            --d;
            new (d) Rec(*e);
            buf.start--;
            buf.size++;
        }
        v->size = 0;
        oc = v->cap;
        v->cap = buf.cap;
        buf.cap = oc;
        od = v->data;
        v->data = buf.first;
        buf.first = od;
        v->size = buf.size;
        buf.size = 0;
    }
}

struct RecScr {
    u8 pad0[0x30];
    void* tex;
    void* draw;
    u8 pad38[0x15];
    u8 rows;        /* 0x4D */
    u8 pad4E[2];
    void* bar;
    RecVec list;    /* 0x54 */
};

extern "C" {
#pragma use_lmw_stmw on
void fn_802811E8(RecScr* o) {
    s8 lang;
    void* save;
    int i;
    int j;
    void* bar;
    lang = fn_8024BC94()[0x1BC8];
    o->tex = fn_8001D3B4(lbl_80392AE0[lang][fn_801D09F0()]);
    o->draw = fn_80177284(fn_802818FC, o);
    save = fn_8024BC94();
    o->rows = fn_802457BC(save);
    for (i = o->rows - 1; i >= 0; i--) {
        push_back(&o->list, *fn_80245878(save, i));
    }
    if (o->rows < 4) {
        for (j = o->rows; j < 4; j++) {
            Rec e;
            e.kind = -1;
            push_back(&o->list, e);
        }
        o->rows = 4;
    }
    bar = fn_80078CCC(0x2C, lbl_804CA798, 0);
    if (bar != 0) bar = fn_80179660(bar);
    o->bar = bar;
    fn_8017985C(o->bar, o->rows);
    fn_80179864(o->bar, 4);
    fn_801798A8(o->bar, 1);
    fn_80179A7C(o->bar, 0xFF);
    fn_8017980C(o->bar, 0x235, 0x67, 0x124);
}
#pragma use_lmw_stmw off
}
