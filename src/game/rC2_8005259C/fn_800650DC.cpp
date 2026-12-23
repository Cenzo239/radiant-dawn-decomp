/* Exact: fn_800650DC, swaps the two chosen items of the item exchange screen, closes the gaps in both columns,
 * recomputes which slots can be picked and moves the cursor to the nearest usable slot.
 * Levers: every loop indexes the slot array directly (no walking pointers); compact() reuses i for its last loop and
 * sets n in the for header; the slot test is an inline two levels deep whose result is counted up (v++), so it is
 * not coloured before the row counter. */
#pragma use_lmw_stmw on
extern "C" {
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int BOOL;
struct F { u32 f0; u32 flags; };
struct Item { void* p; u8 b4; u8 mark : 1; u8 b5 : 7; u8 rest[0x22]; };
struct Slot { s16 x, y; Item item; u8 enabled, pad[3]; };
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; void* a; void* b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; void* child;
};
extern Slot lbl_803CB4D0[2][7];
void fn_80111B34(Item*);
void fn_80111C24(Item*, int);
void fn_80111C78(Item*, Item*);
void fn_80110D38(Item*);
F* fn_801116B8(Item*);

/* Item with its constructor and destructor (fn_80111B34 / fn_80111C24) as a local object. */
struct ItemL : Item {
    ItemL() { fn_80111B34(this); }
    ~ItemL() { fn_80111C24(this, -1); }
};

static inline int prev(int row, int i) {
    for (;; i--) {
        if (i < 0) break;
        if (lbl_803CB4D0[row][i].enabled) break;
    }
    return i;
}
static inline BOOL pickable(Slot* s) {
    BOOL v = 0;
    if (s->item.p && (fn_801116B8(&s->item)->flags & 0x60)) v++;
    return v;
}
static inline BOOL pickableAt(int i, int j) { return pickable(&lbl_803CB4D0[i][j]); }
static inline void compact(int row) {
    ItemL t[7];
    int i, n;
    for (i = 0; i < 7; i++) {
        fn_80110D38(&t[i]);
    }
    for (i = 0, n = 0; i < 7; i++) {
        if (lbl_803CB4D0[row][i].item.p) {
            fn_80111C78(&t[n++], &lbl_803CB4D0[row][i].item);
        }
        fn_80110D38(&lbl_803CB4D0[row][i].item);
    }
    for (i = 0; i < n; i++) {
        fn_80111C78(&lbl_803CB4D0[row][i].item, &t[i]);
    }
}
static inline void refresh(O* o) {
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            if (o->filter) {
                lbl_803CB4D0[i][j].enabled = pickableAt(i, j);
            } else {
                lbl_803CB4D0[i][j].enabled = lbl_803CB4D0[i][j].item.p != 0;
            }
        }
    }
}

void fn_800650DC(O* o) {
    int i;
    o->mode = 1;
    lbl_803CB4D0[o->side][o->index].item.mark = 0;
    lbl_803CB4D0[o->oldSide][o->oldIndex].item.mark = 0;
    ItemL tmp;
    fn_80111C78(&tmp, &lbl_803CB4D0[o->side][o->index].item);
    fn_80111C78(&lbl_803CB4D0[o->side][o->index].item, &lbl_803CB4D0[o->oldSide][o->oldIndex].item);
    fn_80111C78(&lbl_803CB4D0[o->oldSide][o->oldIndex].item, &tmp);
    compact(0);
    compact(1);
    refresh(o);
    i = prev(o->oldSide, o->oldIndex);
    if (i >= 0) {
        o->side = o->oldSide;
        o->index = i;
    }
}
}
