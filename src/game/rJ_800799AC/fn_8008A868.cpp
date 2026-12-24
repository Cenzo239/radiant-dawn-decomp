/* fn_8008A868: exact (round m35). Lever: the loop end as a by-value iterator object (`It e = tree.endi();`, compared as `n != e.n`) while the walking node stays a plain pointer. The struct-valued inline result is coloured before the hoisted zero for the terminator bytes, so &tree.root gets r25 and the zero r26 (colouring model: call-result/struct-return copies come before machine-level constants; a plain `(Node*)&tree.root` is an address temp coloured after the constant). Builds the glyph cache for every character used by the game text tables. */
#include "game/rJ_800799AC/types.h"

struct Node {
    Node* left;   /* 0x00 */
    Node* right;  /* 0x04 */
    u32 parent;   /* 0x08 parent pointer, colour in bit 0 */
    u16 key;      /* 0x0C */
};

struct Glyph {
    u8 pix[0x120];
    u16 code;  /* 0x120 */
    u16 w;     /* 0x122 */
    u8 pad[0x140 - 0x124];
};

struct GlyphCache {
    Glyph* buf;
    int count;
};

struct Tree;

extern "C" {
u16 fn_8031C044(void);
Node* fn_8008BD3C(Tree* t, const u16* key, Node** out, u8* a, u8* b);
void fn_8008B60C(Tree* t, Node* at, u8 a, u8 b, const u16* key);
void fn_8008B730(Tree* t, Node* n);
void* fn_80078D9C(int size, const char* name, int flags);
void* fn_80078D28(int heap, int size, const char* name, int flags);
void fn_80078E24(void* p);
void fn_80079210(void* p);
void fn_8031C418(void* a, void* b);
void fn_8031C7F8(const char* s, Glyph* g, int a, int b, int* w);
void* memset(void* p, int c, u32 n);
void DCFlushRange(void* p, u32 n);
/* The file's string pool: "" and, at +1, "tree::insert length error" (fn_8008B60C). It stands right behind
 * the disc error messages in .rodata, which stay asm, so it is read through its label. */
extern const char lbl_803630C4[];

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_803810C8[];
extern const char** lbl_80381190[];
extern GlyphCache lbl_804CB5E8;
#else
/* The messages of the disc error screen are text the game shows: the strings stay asm, only the tables are here. */
extern const char lbl_803625C0[], lbl_80362618[], lbl_80362658[], lbl_803626A8[], lbl_80362734[]; /* Japanese */
extern const char lbl_80362770[], lbl_803627C8[], lbl_80362804[], lbl_80362864[], lbl_80362900[]; /* English */
extern const char lbl_80362940[], lbl_803629A0[], lbl_803629CC[], lbl_80362A58[];                 /* German */
extern const char lbl_80362AF0[], lbl_80362B40[], lbl_80362B6C[], lbl_80362BEC[];                 /* French */
extern const char lbl_80362C78[], lbl_80362CC0[], lbl_80362CE4[], lbl_80362D58[];                 /* Spanish */
extern const char lbl_80362DDC[], lbl_80362E3C[], lbl_80362E68[], lbl_80362EE4[];                 /* Italian */
extern const char lbl_80362F60[], lbl_80362FA8[], lbl_80362FD0[], lbl_8036303C[];                 /* Dutch */

/* One table per language, indexed by the code that fn_80022CCC makes of the drive status:
 * 0 cover open, 1 no disc, 2 wrong disc, 3 disc cannot be read, 4 fatal error, 5 press a button to go on. The other
 * languages of Europe have the Japanese text in place 5. */
const char* lbl_803810C8[7] = {
    lbl_803625C0, lbl_80362618, lbl_80362618, lbl_80362658, lbl_803626A8, lbl_80362734, 0,
};
const char* lbl_803810E4[7] = {
    lbl_80362770, lbl_803627C8, lbl_803627C8, lbl_80362804, lbl_80362864, lbl_80362900, 0,
};
const char* lbl_80381100[7] = {
    lbl_80362940, lbl_803629A0, lbl_803629A0, lbl_803629CC, lbl_80362A58, lbl_80362734, 0,
};
const char* lbl_8038111C[7] = {
    lbl_80362AF0, lbl_80362B40, lbl_80362B40, lbl_80362B6C, lbl_80362BEC, lbl_80362734, 0,
};
const char* lbl_80381138[7] = {
    lbl_80362C78, lbl_80362CC0, lbl_80362CC0, lbl_80362CE4, lbl_80362D58, lbl_80362734, 0,
};
const char* lbl_80381154[7] = {
    lbl_80362DDC, lbl_80362E3C, lbl_80362E3C, lbl_80362E68, lbl_80362EE4, lbl_80362734, 0,
};
const char* lbl_80381170[7] = {
    lbl_80362F60, lbl_80362FA8, lbl_80362FA8, lbl_80362FD0, lbl_8036303C, lbl_80362734, 0,
};
/* All languages. fn_8008AECC takes the messages from [1], English. */
const char** lbl_80381190[8] = {
    lbl_803810C8, lbl_803810E4, lbl_80381100, lbl_8038111C, lbl_80381138, lbl_80381154, lbl_80381170, 0,
};

GlyphCache lbl_804CB5E8; /* the characters of all messages, sorted by code; fn_8008B5F8 is its static initialiser */
#endif
}

static inline void del0(Tree* t, Node* n) {
    if (n->left) fn_8008B730(t, n->left);
    if (n->right) fn_8008B730(t, n->right);
    fn_80079210(n);
}
static inline void del1(Tree* t, Node* n) {
    if (n->left) del0(t, n->left);
    if (n->right) del0(t, n->right);
    fn_80079210(n);
}
static inline void del2(Tree* t, Node* n) {
    if (n->left) del1(t, n->left);
    if (n->right) del1(t, n->right);
    fn_80079210(n);
}
static inline void del3(Tree* t, Node* n) {
    if (n->left) del2(t, n->left);
    if (n->right) del2(t, n->right);
    fn_80079210(n);
}

struct It { Node* n; It(Node* p) : n(p) {} It() {} bool operator!=(const It& o) const { return n != o.n; } Node* operator->() const { return n; } It& operator++() { incr(); return *this; } void incr() {
    if (n->right) {
        Node* m = n->right;
        while (m->left) m = m->left;
        n = m;
    } else {
        Node* p;
        while (n != (p = (Node*)(n->parent & ~1))->left) n = p;
        n = p;
    }
} };
struct Tree {
    int size;
    Node* root;
    Node* first;
    It endi() { return It((Node*)&root); }
    Tree() { size = 0; root = 0; first = (Node*)&root; }
    ~Tree() { if (root) del3(this, root); }
    void insert(const u16* key) {
        Node* out;
        u8 a, b;
        Node* at = fn_8008BD3C(this, key, &out, &a, &b);
        if (out == 0 || out->key < *key) fn_8008B60C(this, at, a, b, key);
    }
};



static inline BOOL isSjis(const u8* s) {
    if (((s[0] >= 0x81 && s[0] <= 0x9F) || (s[0] >= 0xE0 && s[0] <= 0xFC))
        && ((s[1] >= 0x40 && s[1] <= 0x7E) || (s[1] >= 0x80 && s[1] <= 0xFC))) {
        return 1;
    }
    return 0;
}

extern "C" {

#pragma use_lmw_stmw on
void fn_8008A868(void) {
    Tree tree;
    const char*** pp;
    const char** tbl;
    const u8* s;
    void* h1;
    void* h2;
    for (pp = lbl_80381190; (tbl = *pp) != 0; pp++) {
        if (fn_8031C044() != 1 && tbl == lbl_803810C8) continue;
        for (; (s = (const u8*)*tbl) != 0; tbl++) {
            while ((s8)*s != 0) {
                if ((s8)*s == '\n') {
                    s++;
                } else if (fn_8031C044() != 1) {
                    u16 c = *s++;
                    tree.insert(&c);
                } else {
                    BOOL sj = 0;
                    if (fn_8031C044() == 1) sj = isSjis(s);
                    if (!sj) {
                        u16 c = *s++;
                        tree.insert(&c);
                    } else {
                        tree.insert((const u16*)s);
                        s += 2;
                    }
                }
            }
        }
    }
    if (fn_8031C044() == 1) {
        h1 = fn_80078D9C(-0x90EE4, lbl_803630C4, 0);
        h2 = fn_80078D9C(-0x4D000, lbl_803630C4, 0);
    } else {
        h1 = fn_80078D9C(-0x10120, lbl_803630C4, 0);
        h2 = fn_80078D9C(-0x3000, lbl_803630C4, 0);
    }
    fn_8031C418(h1, h2);
    GlyphCache* gc = &lbl_804CB5E8;
    lbl_804CB5E8.buf = (Glyph*)fn_80078D28(0, tree.size * 0x140, lbl_803630C4, 0);
    memset(lbl_804CB5E8.buf, 0, tree.size * 0x140);
    lbl_804CB5E8.count = tree.size;
    {
        Node* n = tree.first;
        Glyph* g = lbl_804CB5E8.buf;
        It e = tree.endi();
        for (; n != e.n; ((It*)&n)->incr(), g++) {
            char buf[3];
            int w;
            if ((n->key & 0xFF00) == 0) {
                buf[0] = n->key;
                buf[1] = 0;
            } else {
                buf[0] = (u8)((u32)(n->key & 0xFF00) >> 8);
                buf[1] = n->key;
                buf[2] = 0;
            }
            fn_8031C7F8(buf, g, 0, 6, &w);
            g->code = n->key;
            g->w = w;
        }
    }
    DCFlushRange(gc->buf, tree.size * 0x140);
    fn_80078E24(h2);
    fn_80078E24(h1);
}
#pragma use_lmw_stmw off

}
