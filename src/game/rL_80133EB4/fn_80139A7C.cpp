/* fn_80139A7C (0x5D8): loads the 3D model of the map `name` (proposed name: MapModel_Load). Returns 0 when its archive
 * is missing. Kind 0 maps come from zmap/, kinds 1 to 3 from zbg/, kind 4 has no model. The last step takes the nodes
 * of the mesh quadtree, four levels and 85 nodes, from one block.
 *
 * CountNode3..0 and CreateNode3..0 are the levels of what is most likely one recursive counter and one recursive
 * builder, expanded in place by the compiler.
 *
 * What the match depends on:
 * - The node total is passed down by reference (n++ per node) and the loops count down (`while (c--)`). The IR unroller
 *   skips that form, so the code generator folds the two inner levels to 21 and keeps the outer loop. With `for` the
 *   whole total folds, and the builder then shares one `li 2` between the level byte and its unrolled loop.
 * - NewNode reads the index before the pool pointer (their two registers) and returns the bare address (registers of
 *   the root node and of the second loop's counter).
 * - The strings are used in place, so that their base is a compiler temporary. It is coloured before the locals, which
 *   leaves r27 and r28 for `name` and `heap`.
 * - LoadGroups is an inline with its own buffer: d, g and i are coloured before `f`. */
#include "game/rL_80133EB4/types.h"
#include "game/rL_80133EB4/u_80134140.h"
#pragma use_lmw_stmw off

struct QTNode {
    u8 level;         /* 0x00: 3 for the root, 0 for a leaf */
    u8 visible;       /* 0x01 */
    u16 count;        /* 0x02 */
    Vec min;          /* 0x04 */
    Vec max;          /* 0x10 */
    void* head;       /* 0x1C: list of meshes */
    void* tail;       /* 0x20 */
    QTNode* kid[4];   /* 0x24 */
};

struct MapGroup {
    u8 pad0[0xC0];
};

struct MapModel {
    void* pack;        /* 0x00: map.cmp or map.pak */
    void* bin;         /* 0x04: map.bin */
    MapGroup* group;   /* 0x08 */
    void* mesh;        /* 0x0C */
    void* x10;         /* 0x10 */
    void* x14;         /* 0x14 */
    void* x18;         /* 0x18 */
    u8 pad1C[0x50 - 0x1C];
    s16 nGroup;        /* 0x50 */
    s16 nMesh;         /* 0x52 */
    u8 pad54[0x7C - 0x54];
    void* commonTex;   /* 0x7C */
    QTNode* quad;      /* 0x80: root of the quadtree */
    QTNode* nodes;     /* 0x84: block the nodes are taken from */
    s16 nNode;         /* 0x88 */
    char name[0xB1 - 0x8A]; /* 0x8A */
    u8 kind;           /* 0xB1 */
    u8 padB2[2];
    u32 flags;         /* 0xB4 */
    u8 padB8[0xC4 - 0xB8];
    f32 xc4;           /* 0xC4 */
    f32 xc8;           /* 0xC8 */
    u8 padCC[4];
    f32 scale;         /* 0xD0 */
};

struct Map {
    u8 pad0[0x1D424];
    f32 x1d424;        /* 0x1D424: copies of the model's xc4 and xc8 */
    f32 x1d428;        /* 0x1D428 */
};

struct Camera {
    u8 pad0[0xC];
    f32 xc;            /* 0x0C */
    f32 x10;           /* 0x10 */
    u8 pad14[0x148 - 0x14];
    f32 x148;          /* 0x148 */
    f32 x14c;          /* 0x14C */
};

extern "C" {
extern Map lbl_803EC898;

extern long long OSGetTime(void);
extern char* strcpy(char*, const char*);
extern void fn_80290DDC(char*, const char*, ...); /* sprintf */
extern Camera* fn_8000F470(void);
extern void fn_8000FA18(int, f32, f32);
extern void* fn_8001D3B4(const char*);
extern void* fn_80075D78(void*);
extern int fn_80076F54(const char*);
extern void* fn_80077064(const char*);
extern void* fn_800791B0(int);
extern void* fn_80081050(void*, int);
extern void fn_8010DB48(char*);
extern void fn_8013608C(MapModel*);
extern void fn_80136164(MapModel*);
extern void fn_80136348(MapModel*);
extern void fn_8013677C(MapModel*);
extern void fn_801369BC(MapModel*);
extern void fn_801379F8(MapModel*, int);
extern void fn_8013A054(MapModel*);
extern void fn_8013A638(MapModel*);
extern void fn_8013A8D8(MapModel*, int);
extern void fn_8013AC48(MapModel*);
extern void fn_8013AF10(MapModel*);
extern void* fn_801436DC(void*);
extern void* fn_80146A4C(void*);
extern void fn_801475F4(void);
extern void* fn_8017F37C(const char*, const char*, const char*);
extern void* fn_801C9FC4(MapGroup*, void*, const char*);
extern void* fn_8023F1A4(const void*, void*);
extern u32 fn_8023F9F4(void*);

static inline void LoadGroups(MapModel* mm, const char* dir) {
    char desc[0x40];
    fn_80290DDC(desc, STR_MAPDESC, mm->name);
    if (fn_80076F54(desc)) {
        void* d = fn_80077064(desc);
        if (mm->nGroup > 0) mm->group = (MapGroup*)fn_800791B0(mm->nGroup * sizeof(MapGroup));
        else mm->group = 0;
        MapGroup* g = mm->group;
        for (int i = 0; i < mm->nGroup; i++, g++) d = fn_801C9FC4(g, d, dir);
    }
}

static inline void CountNode0(int& n) { n++; }
static inline void CountNode1(int& n) {
    n++;
    int c = 4;
    while (c--) CountNode0(n);
}
static inline void CountNode2(int& n) {
    n++;
    int c = 4;
    while (c--) CountNode1(n);
}
static inline void CountNode3(int& n) {
    n++;
    int c = 4;
    while (c--) CountNode2(n);
}

static inline QTNode* NewNode(MapModel* mm) {
    int i = mm->nNode++;
    return &mm->nodes[i];
}
static inline void InitNode(QTNode* q, u8 level) {
    q->level = level;
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    q->visible = 0;
    q->kid[0] = 0;
    q->kid[1] = 0;
    q->kid[2] = 0;
    q->kid[3] = 0;
}
static inline QTNode* CreateNode0(MapModel* mm) {
    QTNode* q = NewNode(mm);
    InitNode(q, 0);
    return q;
}
static inline QTNode* CreateNode1(MapModel* mm) {
    QTNode* q = NewNode(mm);
    InitNode(q, 1);
    for (int i = 0; i < 4; i++) q->kid[i] = CreateNode0(mm);
    return q;
}
static inline QTNode* CreateNode2(MapModel* mm) {
    QTNode* q = NewNode(mm);
    InitNode(q, 2);
    for (int i = 0; i < 4; i++) q->kid[i] = CreateNode1(mm);
    return q;
}
static inline QTNode* CreateNode3(MapModel* mm) {
    QTNode* q = NewNode(mm);
    InitNode(q, 3);
    for (int i = 0; i < 4; i++) q->kid[i] = CreateNode2(mm);
    return q;
}
static inline void CreateQuadtree(MapModel* mm) {
    int n = 0;
    CountNode3(n);
    mm->nodes = (QTNode*)fn_800791B0(n * sizeof(QTNode));
    mm->nNode = 0;
    mm->quad = CreateNode3(mm);
}

/* E_MapDisp, the parent of the processes that draw the effects and the weather of the map. It does nothing itself:
 * 0x2003 name, 0x100B wait for the end, 0 end. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_80386148[4] = {
    (void*)0x2003, (void*)"E_MapDisp",
    (void*)0x100B,
    0
};
#pragma pop
#else
extern void* lbl_80386148[4];
#endif

int fn_80139A7C(MapModel* mm, const char* name, void* heap) {
    char dir[0x40];
    void* f;
    OSGetTime();
    fn_8013A054(mm);
    mm->x10 = fn_80081050(lbl_80386148, 4);
    strcpy(mm->name, name);
    switch (mm->kind) {
    case 0:
        fn_80290DDC(dir, STR_MODEL_DIR, STR_ZMAP_DIR, name);
        f = fn_8017F37C(dir, STR_ZMAP_FILE, STR_CMP);
        if (fn_8023F9F4(f) == 0x40000) f = fn_8017F37C(dir, STR_ZMAP_FILE, STR_PAK);
        if (fn_8023F9F4(f) == 0x40000) return 0;
        mm->pack = fn_8023F1A4(f, heap);
        mm->bin = fn_80075D78(fn_8017F37C(dir, STR_MAP_BIN, 0));
        mm->scale = 0.2f;
        fn_8010DB48(mm->name);
        fn_80136164(mm);
        lbl_803EC898.x1d424 = mm->xc4;
        lbl_803EC898.x1d428 = mm->xc8;
        fn_80136348(mm);
        fn_8013677C(mm);
        fn_801369BC(mm);
        LoadGroups(mm, dir);
        fn_8013608C(mm);
        fn_801379F8(mm, 1);
        fn_801475F4();
        break;
    case 1:
    case 2:
    case 3:
        fn_80290DDC(dir, STR_MODEL_DIR, STR_ZBG_DIR, name);
        f = fn_8017F37C(dir, STR_ZBG_FILE, STR_CMP);
        if (fn_8023F9F4(f) == 0x40000) f = fn_8017F37C(dir, STR_ZBG_FILE, STR_PAK);
        if (fn_8023F9F4(f) == 0x40000) return 0;
        mm->pack = fn_8023F1A4(f, heap);
        mm->bin = fn_80075D78(fn_8017F37C(dir, STR_MAP_BIN, 0));
        mm->scale = 3.0f;
        fn_80136164(mm);
        fn_80136348(mm);
        fn_8013677C(mm);
        fn_801369BC(mm);
        LoadGroups(mm, dir);
        fn_8013608C(mm);
        break;
    case 4:
        mm->pack = 0;
        mm->bin = 0;
        mm->group = 0;
        mm->mesh = 0;
        mm->nGroup = 0;
        mm->nMesh = 0;
        mm->scale = 3.0f;
        break;
    }
    fn_8013AC48(mm);
    fn_8013A8D8(mm, 0);
    CreateQuadtree(mm);
    fn_8013AF10(mm);
    Camera* c = fn_8000F470();
    c->x14c = 30.0f;
    c->x148 = c->xc / c->x10;
    fn_8000FA18(0, 2.0f, 2000.0f);
    fn_8023F1A4(STR_COMMON_CMP, 0);
    mm->commonTex = fn_8001D3B4(STR_COMMON_TPL);
    mm->x14 = fn_801436DC(mm->x10);
    mm->x18 = fn_80146A4C(mm->x10);
    fn_8013A638(mm);
    mm->flags |= 0x40000000;
    OSGetTime();
    return 1;
}
}
