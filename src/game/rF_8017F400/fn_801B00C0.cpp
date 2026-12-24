#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036DCE0) */

extern "C" {

/* Scaffolding, not game code: the pool offsets of the strings of the unit's other files. */
#pragma push
#pragma force_active off
void StringPool_801B00C0(const char** p) {
    p[0] = "TUT_CHAPTER";
    p[1] = "TUT_CATEGORY";
    p[2] = "TUT_INITIAL";
    p[3] = "TUT_DATA";
    p[4] = "MH_TUT_CHAPTER_TAB";
    p[5] = "MH_TUT_CATEGORY_TAB";
    p[6] = "MH_TUT_INITIAL_TAB";
    p[7] = "MH_TUT_TAG";
    p[8] = "MH_TUT_ITEM";
    p[9] = "SFX_SYS_CANCEL1";
    p[10] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    p[11] = "SFX_SYS_MISS1";
    p[12] = "SFX_SYS_SELECT3";
    p[13] = "AllPush";
    p[14] = "AllPop";
    p[15] = "Startup";
    p[16] = "MapReload";
    p[17] = "UnitDispReload";
    p[18] = "MapUpdate";
    p[19] = "TutEntryCommon";
    p[20] = "ComebackFunc";
    p[21] = "MT_EX";
    p[22] = "MT_CAP_ITEM";
    p[23] = "MT_CAP_TAG";
    p[24] = "MT_CAP_TAB";
}
#pragma pop

extern void fn_8023F1A0(const char* path, int a);

struct E { E() {} char c; };

extern void fn_801B3B3C(void* p, E e);
extern void fn_801B3E68(void* p, E e);
extern void fn_801B4280(void* p, E e);
extern void fn_801B05F8(void);

void fn_801B00C0(void) {
    fn_8023F1A0(TutDataPath(), 0);
    fn_8023F1A0(TutPicPath(), 0);
}

static inline void Draw0(void* x) { fn_801B3B3C(x, E()); }
static inline void Draw1(void* x) { fn_801B3E68(x, E()); }
static inline void Draw2(void* x) { fn_801B4280(x, E()); }

void fn_801B0418(void) {
    switch (lbl_804CB9BC->x24) {
    case 0:
        Draw0(lbl_804CB9BC->list);
        break;
    case 1:
        Draw1(lbl_804CB9BC->list);
        break;
    case 2:
        Draw2(lbl_804CB9BC->list);
        break;
    }
}

static inline void Move(int y, int x) {
    lbl_804CB9BC->x54 = lbl_804CB9BC->x4C;
    lbl_804CB9BC->x58 = lbl_804CB9BC->x50;
    lbl_804CB9BC->x5C = x;
    lbl_804CB9BC->x60 = y;
    lbl_804CB9BC->x48 = 0;
}

void fn_801B04A4(void) {
    lbl_804CB9BC->x1C = 0x18;
    lbl_804CB9BC->x20 = 0x48;
    lbl_804CB9BC->x24 = 0;
    lbl_804CB9BC->x2C = 0;
    lbl_804CB9BC->x28 = 2;
    lbl_804CB9BC->x3C = 0;
    lbl_804CB9BC->x38 = 0;
    { int x = lbl_804CB9BC->x1C + 0xF5; int y = lbl_804CB9BC->x20 + 0x22; Move(y, x); }
    fn_801B05F8();
}

void fn_801B0530(void) {
    lbl_804CB9BC->x1C = 0x18;
    lbl_804CB9BC->x20 = 0x48;
    lbl_804CB9BC->x24 = lbl_804CB9C0;
    lbl_804CB9BC->x2C = lbl_804CB9C4;
    lbl_804CB9BC->x38 = lbl_804CB9C8;
    lbl_804CB9BC->x28 = 2;
    {
        int v = lbl_804CB9BC->x38;
        lbl_804CB9BC->x44 = v;
        lbl_804CB9BC->x40 = v;
        lbl_804CB9BC->x3C = v;
    }
    { int x = lbl_804CB9BC->x1C + 0xF5; int y = lbl_804CB9BC->x20 + 0x22 + (lbl_804CB9BC->x2C - lbl_804CB9BC->x38 / 32) * 32; Move(y, x); }
    fn_801B05F8();
}

extern const char* fn_800D0864(const char* s);

const char* fn_801B092C(void) {
    const char* s;
    switch (lbl_804CB9BC->x28) {
    case 0:
        switch (lbl_804CB9BC->x24) {
        case 0:
            s = "MH_TUT_CHAPTER_TAB";
            break;
        case 1:
            s = "MH_TUT_CATEGORY_TAB";
            break;
        case 2:
            s = "MH_TUT_INITIAL_TAB";
            break;
        }
        break;
    case 1:
        s = "MH_TUT_TAG";
        break;
    case 2:
        s = "MH_TUT_ITEM";
        break;
    }
    return fn_800D0864(s);
}

void fn_801B0DD8(void) {
    lbl_804CB9BC->x2C--;
    if (lbl_804CB9BC->x2C - lbl_804CB9BC->x38 / 32 <= 0) {
        lbl_804CB9BC->x38 -= 32;
        if (lbl_804CB9BC->x38 < 0) {
            lbl_804CB9BC->x38 = 0;
        }
    }
}

void fn_801B0E28(void) {
    int max = (lbl_804CB9BC->list->size - 8) * 32;
    lbl_804CB9BC->x2C++;
    if (lbl_804CB9BC->x2C - lbl_804CB9BC->x38 / 32 >= 7) {
        lbl_804CB9BC->x38 += 32;
        if (lbl_804CB9BC->x38 > max) {
            lbl_804CB9BC->x38 = max;
        }
    }
}

extern void* fn_800C3558(void);
extern void fn_801D0C88(void* a, const char* s);
extern void fn_80062598(void* a, void* b);

void fn_801B1DC8(void) {
    fn_801D0C88(fn_800C3558(), "AllPush");
}

void fn_801B1ED4(void) {
    fn_80062598(lbl_803CAB38, lbl_804CB9B8);
}

extern void fn_801BCA5C(f32 v);
extern void fn_80072ACC(int a, int b, int c, int d, int e, int f, int g);
extern void fn_800712E8(int a, int b, int c);

void fn_801B3688(void) {
    fn_801BCA5C(-5.0f);
    if (lbl_804CB9BC->x28 == 2) {
        lbl_804CB9BC->x64 = lbl_804CB9BC->x50 + 0xD;
        lbl_804CB9BC->x68 += 0.2f;
        if (lbl_804CB9BC->x68 > 1.0f) {
            lbl_804CB9BC->x68 = 1.0f;
        }
    } else {
        lbl_804CB9BC->x68 -= 0.2f;
    }
    if (lbl_804CB9BC->x68 < 0.0f) {
        lbl_804CB9BC->x68 = 0.0f;
    }
    if (lbl_804CB9BC->x68 > 0.0f) {
        fn_80072ACC(lbl_804CB9BC->x1C + 0x187, lbl_804CB9BC->x64, 290.0f * lbl_804CB9BC->x68, 0x18, 0x19, 0x4B, 1);
    }
    fn_801BCA5C(-5.0f);
    fn_800712E8(lbl_804CB9BC->x4C, lbl_804CB9BC->x50, 1);
    fn_801BCA5C(10.0f);
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80389328[];
#else
extern void fn_80068C08(void);
extern void fn_80068C58(void);
extern void fn_80185720(void);
extern void fn_801930DC(void);
extern void fn_801B01E4(void);
extern void fn_801B0850(void);
extern void fn_801B10B0(void);
extern void fn_801B1B10(void);
extern void fn_801B1DF8(void);
extern void fn_801B1EE4(void);
#pragma pool_strings off /* the name is an object of its own, not part of the functions' pool */
/* Process script of the menu. fn_80083DC4 sends it to a label (0x1001 and the number in the high half): 1 input,
 * 2 show the chosen tutorial, 3 come back from it (fn_801B3A30), 5 close. */
void* lbl_80389328[79] = {
    (void*)0x2003, (void*)"E_TutorialMenu",
    (void*)0x54911001,
    (void*)0x100A,
    (void*)0x32102, (void*)0xC8,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80068C58,
    (void*)0x200F, (void*)fn_80185720,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_801B00C0,
    (void*)0x201A, (void*)fn_801B01E4,
    (void*)0x2004, (void*)fn_801B0850,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_801B04A4,
    (void*)0x22102, (void*)0xC8,
    (void*)0x11001,
    (void*)0x201A, (void*)fn_801B10B0,
    (void*)0x21001,
    (void*)0x200F, (void*)fn_801B1B10,
    (void*)0x32102, (void*)0xC8,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80068C08,
    (void*)0x200F, (void*)fn_801B1DC8,
    (void*)0x200F, (void*)fn_801B1ED4,
    (void*)0x200F, (void*)fn_801B1EE4,
    (void*)0x100A,
    (void*)0x22102, (void*)0xC8,
    (void*)0x1100C,
    (void*)0x31001,
    (void*)0x12102, (void*)0,
    (void*)0x200F, (void*)fn_80068C58,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801B1ED4,
    (void*)0x200F, (void*)fn_801B1DF8,
    (void*)0x200F, (void*)fn_80068C58,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_801B00C0,
    (void*)0x201A, (void*)fn_801B01E4,
    (void*)0x2004, (void*)fn_801B0850,
    (void*)0x200F, (void*)fn_801B0530,
    (void*)0x22102, (void*)0xC8,
    (void*)0x1100C,
    (void*)0x51001,
    (void*)0x32102, (void*)0xC8,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80068C08,
    (void*)0x22102, (void*)0xC8,
    0,
};
#pragma pool_strings on
/* message of the list node allocator (an inline function, see Push in fn_801B05F8.cpp); other units share this copy */
char lbl_80389464[] = "Memory allocation failure";
#endif
extern void* fn_80081194(void* cls, void* parent);
extern void* fn_80078CCC(u32 size, const char* tag, int arg);
extern void memset(void* p, int v, u32 n);
extern void fn_8009E694(int a);
extern void fn_800C835C(int a, int b);
extern void* fn_800A2918(void);
extern void fn_80083DC4(void* p, int r);

typedef struct LProc {
    u8 pad[0x30];
    TutMenu* d;
} LProc;

static inline void NewProc(void* parent) {
    lbl_804CB9B8 = fn_80081194(lbl_80389328, parent);
    ((LProc*)lbl_804CB9B8)->d = (TutMenu*)fn_80078CCC(0x6C, "", 0);
    lbl_804CB9BC = ((LProc*)lbl_804CB9B8)->d;
    memset(lbl_804CB9BC, 0, 0x6C);
}

void* fn_801B39C4(void* parent) {
    NewProc(parent);
    return lbl_804CB9B8;
}

void fn_801B3A30(void) {
    fn_8009E694(1);
    fn_800C835C(1, 0);
    NewProc(fn_800A2918());
    fn_80083DC4(lbl_804CB9B8, 3);
}

const char* fn_801B3ABC(void) {
    return TutDataPath();
}

}
