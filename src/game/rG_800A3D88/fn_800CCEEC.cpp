/* The two icon sheets of the texts, both from "window/icon.cms": their static initialiser (fn_800CCEEC) and the methods
 * of their classes (TextIcons24 and TextIcons32, textfont.h), which the compiler wrote out behind it. The vtables are here:
 * lbl_80383024 of the base class, and lbl_80383070 of TextIcons32 and lbl_803830BC of TextIcons24, which the compiler
 * makes. */
#include "game/rG_800A3D88/textfont.h"

extern "C" {

void fn_80079210(void*); /* operator delete */
void __register_global_object(void* object, void* dtor, void* record);
TextIcons24* fn_800CCF84(TextIcons24* t, int del);
TextIcons32* fn_800CCFF8(TextIcons32* t, int del);

/* The record with which __register_global_object chains the destructor of a static object */
struct DtorRecord {
    DtorRecord* next;
    void* dtor;
    void* object;
};

#if TARGET_PC /* the port takes the data objects, vtables included, from the dtk split */
extern DtorRecord lbl_803E7278;
extern DtorRecord lbl_803E7284;
extern u8 lbl_80383024[];
extern u8 lbl_80383070[];
extern u8 lbl_803830BC[];
static inline void Construct(TextIcons* t, void* vtable) {
    *(void**)t = vtable;
    t->file.p = NULL;
}
static inline void DestroyBase(TextIcons* t) {
    *(void**)t = lbl_80383024;
    t->file.free();
}

void fn_800CCEEC() {
    Construct(&lbl_804CB6E0, lbl_803830BC);
    __register_global_object(&lbl_804CB6E0, (void*)fn_800CCF84, &lbl_803E7278);
    Construct(&lbl_804CB6E8, lbl_80383070);
    __register_global_object(&lbl_804CB6E8, (void*)fn_800CCFF8, &lbl_803E7284);
}
#else
#define DestroyBase(t) t->TextIcons::~TextIcons()

/* The methods of TextIcons: fn_800C9918.cpp, and fn_800B5D14.cpp for fn_800C986C */
void fn_800C9770(TextIcons* t);
void fn_800C97C0(TextIcons* t);
void fn_800C986C(TextIcons* t);
void fn_800C9918(TextIcons* t);
void fn_800C99DC(TextIcons* t, int cell, const TextRgba* c, f32 x, f32 y, f32 z);
int fn_800C9D58(TextIcons* t);
int fn_800C9D60(TextIcons* t);
int fn_800C9D68(TextIcons* t);
int fn_800C9DB4(TextIcons* t);
int fn_800C9E00(TextIcons* t);
int fn_800C9E5C(TextIcons* t);

/* The vtable of TextIcons, under the name the compiler gives it; NULL stands for the pure virtual methods. It is written
   out because of its place in .data: the compiler would put it behind those of the derived classes (it writes the tables in
   reverse order of the classes). In the original it stands first, because there only the static initialiser, which the
   compiler itself makes at the very end, needs the other two. */
struct TextIconsVt {
    void* rtti;
    void* offset;
    TextIcons* (*destroy)(TextIcons*, int);
    void (*begin)(TextIcons*);
    void (*end)(TextIcons*);
    void (*loadTexture)(TextIcons*);
    void (*loadMatrix)(TextIcons*);
    void (*draw)(TextIcons*, int, const TextRgba*, f32, f32, f32);
    const char* (*fileName)(TextIcons*);
    int (*texture)(TextIcons*);
    int (*palette)(TextIcons*);
    int (*texW)(TextIcons*);
    int (*texH)(TextIcons*);
    int (*columns)(TextIcons*);
    int (*rows)(TextIcons*);
    int (*cellW)(TextIcons*);
    int (*cellH)(TextIcons*);
    int (*drawW)(TextIcons*);
    int (*drawH)(TextIcons*);
};
TextIconsVt __vt__9TextIcons = {
    NULL, NULL,
    NULL,
    fn_800C9770,
    fn_800C97C0,
    fn_800C986C,
    fn_800C9918,
    fn_800C99DC,
    NULL,
    fn_800C9D58,
    fn_800C9D60,
    fn_800C9D68,
    fn_800C9DB4,
    fn_800C9E00,
    fn_800C9E5C,
    NULL, NULL, NULL, NULL,
};

DtorRecord lbl_803E7278; /* of lbl_804CB6E0 */
DtorRecord lbl_803E7284; /* of lbl_804CB6E8 */

/* __ct is the compiler's own name of a constructor (a placement new tests the address first). */
void fn_800CCEEC() {
    lbl_804CB6E0.__ct();
    __register_global_object(&lbl_804CB6E0, (void*)fn_800CCF84, &lbl_803E7278);
    lbl_804CB6E8.__ct();
    __register_global_object(&lbl_804CB6E8, (void*)fn_800CCFF8, &lbl_803E7284);
}
#endif

TextIcons24* fn_800CCF84(TextIcons24* t, int del) {
    if (t != NULL) {
        DestroyBase(t);
        if (del > 0) {
            fn_80079210(t);
        }
    }
    return t;
}

TextIcons32* fn_800CCFF8(TextIcons32* t, int del) {
    if (t != NULL) {
        DestroyBase(t);
        if (del > 0) {
            fn_80079210(t);
        }
    }
    return t;
}

int fn_800CD06C(TextIcons32* t) { return 0x20; }
int fn_800CD074(TextIcons32* t) { return fn_801D09F0() ? 24.442211f : 32.0f; }
int fn_800CD0B4(TextIcons32* t) { return 0x20; }
int fn_800CD0BC(TextIcons32* t) { return fn_801D09F0() ? 24.442211f : 32.0f; }
int fn_800CD0FC(TextIcons32* t) { return 1; }
const char* fn_800CD104(TextIcons32* t) { return t->iconFile(); }

int fn_800CD13C(TextIcons24* t) { return 0x18; }
int fn_800CD144(TextIcons24* t) { return fn_801D09F0() ? 18.331657f : 24.0f; }
int fn_800CD184(TextIcons24* t) { return 0x18; }
int fn_800CD18C(TextIcons24* t) { return fn_801D09F0() ? 18.331657f : 24.0f; }
const char* fn_800CD1CC(TextIcons24* t) { return t->iconFile(); }

}
