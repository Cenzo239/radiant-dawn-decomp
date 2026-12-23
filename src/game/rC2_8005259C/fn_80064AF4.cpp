/* Exact: fn_80064AF4, input handler of the item exchange screen while the second item is picked (cancel restores the
 * first cursor; sibling of fn_8006436C).
 * Levers: cursor movement and button handling are two inlines (early returns, one v48() read each); the slot
 * searches index the array directly in for (;;) loops, so the compiler makes the walking pointer; the slot test is
 * an inline taking the slot address; the MW_ISTR string goes straight into the fn_800D0864 call. */
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80362168) */
extern "C" {
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef float f32;
typedef int BOOL;
struct F { u32 f0; u32 flags; };
struct Item { void* p; u8 b4; u8 top : 5; u8 bit : 1; u8 low : 2; u8 rest[0x22]; };
struct Slot { s16 x, y; Item item; u8 enabled, pad[3]; };
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; void* a; void* b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; void* child;
};
struct Win { u32 flags; u8 pad[0x40]; };
extern Slot lbl_803CB4D0[2][7];
extern Win lbl_8041EB20;
extern char lbl_8037F914[];
void fn_80083B78(void*);
struct Pad { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
extern Pad* lbl_804CB5B8;
void fn_80253EE4(const char*, f32);
const char* fn_800D0864(const char*);
int fn_801A2224(void*);
void fn_801A1F64(void*, void*, f32, f32);
void fn_801A1BE0(void*, void*, void*, f32, f32);
void fn_801A23E0(int, int, const char*, void*);
void fn_801A1CFC(void*);
void fn_80083DC4(void* p, int n);
F* fn_801116B8(void*);

static inline int prev(int row, int i) {
    for (;; i--) {
        if (i < 0) break;
        if (lbl_803CB4D0[row][i].enabled) break;
    }
    return i;
}
static inline int next(int row, int i) {
    for (;; i++) {
        if (i >= 7) { i = -1; break; }
        if (lbl_803CB4D0[row][i].enabled) break;
    }
    return i;
}
static inline Slot* cur(O* o) { return &lbl_803CB4D0[o->side][o->index]; }

static inline BOOL hasInfo(O* o) {
    BOOL a = 0;
    Slot* s = cur(o);
    if (s->item.p && (fn_801116B8(&s->item)->flags & 4)) a = 1;
    return a;
}
static inline BOOL usable(Slot* s) {
    BOOL c = 1;
    if (!(fn_801116B8(&s->item)->f0 & 0x1000000) && s->item.bit == 0) c = 0;
    return c;
}
static inline BOOL slotOk(Slot* s) {
    BOOL b = 0;
    if (s->item.p && usable(s)) b = 1;
    return b;
}
static inline BOOL canSend(O* o) { return slotOk(&lbl_803CB4D0[o->side][o->index]); }
static inline void moveCursor(O* o) {
    u32 btn = lbl_804CB5B8->v3C();
    u32 rep = lbl_804CB5B8->v48();
    int index = o->index;
    int side = o->side;
    int i;
    if ((btn & 0x100001) && side == 1) {
        i = prev(0, o->index);
        if (i < 0) return;
        o->index = i;
        o->side = 0;
    }
    if ((btn & 0x200002) && o->side == 0) {
        i = prev(1, o->index);
        if (i < 0) return;
        o->index = i;
        o->side = 1;
    }
    if (btn & 0x800008) {
        i = prev(o->side, o->index - 1);
        if (i < 0) {
            if (!(rep & 0x800008)) return;
            i = prev(o->side, 6);
        }
        o->index = i;
    }
    if (btn & 0x400004) {
        i = next(o->side, o->index + 1);
        if (i < 0) {
            if (!(rep & 0x400004)) return;
            i = next(o->side, 0);
        }
        o->index = i;
    }
    if (side != o->side || index != o->index) {
        fn_80253EE4(lbl_8037F914, 0.0f);
        if (fn_801A2224(&lbl_8041EB20)) {
            Slot* s = cur(o);
            if (s->item.p) {
                fn_801A1F64(&lbl_8041EB20, &s->item, s->x, s->y + 0x28);
            } else {
                fn_801A1CFC(&lbl_8041EB20);
            }
        }
    }
}
static inline void handleButtons(O* o) {
    u32 rep = lbl_804CB5B8->v48();
    if (fn_801A2224(&lbl_8041EB20)) {
        if (rep & 0x2800) {
            fn_801A1CFC(&lbl_8041EB20);
        }
    } else if (rep & 0x400) {
        if (hasInfo(o)) {
            int index = o->index;
            int side = o->side;
            fn_801A23E0(lbl_803CB4D0[side][index].x, lbl_803CB4D0[side][index].y + 0x28, fn_800D0864("MW_IPTR"), o);
        } else if (canSend(o)) {
            int index = o->index;
            int side = o->side;
            fn_801A23E0(lbl_803CB4D0[side][index].x, lbl_803CB4D0[side][index].y + 0x28, fn_800D0864("MW_ISTR"), o);
        } else {
            fn_80083B78(o);
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
        }
    } else if (rep & 0x800) {
        o->side = o->oldSide;
        o->index = o->oldIndex;
        fn_80083DC4(o, 0);
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
    } else if (rep & 0x2000) {
        Slot* s = cur(o);
        if (s->item.p) {
            fn_801A1BE0(&lbl_8041EB20, o, &s->item, s->x, s->y + 0x28);
            lbl_8041EB20.flags |= 2;
        }
    }
}
void fn_80064AF4(O* o) {
    moveCursor(o);
    handleButtons(o);
}
}
