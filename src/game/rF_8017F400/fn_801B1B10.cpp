#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036DCE0) */
extern "C" {
/* Scaffolding, not game code: the pool offsets of the strings of the unit's other functions. */
#pragma push
#pragma force_active off
void StringPool_801B1B10(const char** p) {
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
}
#pragma pop

extern void fn_80083DC4(void*, int);
extern void fn_80253EE4(const char*, f32);
extern void* fn_800C3558(void);
#if TARGET_PC
extern FE10_PROTO void fn_801D0C68(void*, ptr32<const void>);
#else
extern void fn_801D0C68(void*, const char*);
#endif
extern void fn_801D0C88(void*, const char*);
extern void fn_8009E554(const char*, void*);

static inline TutNode* Adv(TutNode* it, int n) {
    if (n >= 0) {
        for (int k = n; k > 0; k--) it = it->next;
    } else {
        for (int k = n; k < 0; k++) it = it->prev;
    }
    return it;
}
static inline u32 Lk(u32* w, u32 k) {
    while (k >= 32) { k -= 32; w++; }
    return *w & (1 << k);
}
/* opens the chosen tutorial, if the player has met it */
void fn_801B1B10(void) {
    TutNode* it = Adv(lbl_804CB9BC->list->first, lbl_804CB9BC->x2C);
    if (Lk((u32*)(lbl_803CAB38 + 0xDC), it->val->id) == 0) {
        fn_80083DC4(lbl_804CB9B8, 1);
        fn_80253EE4("SFX_SYS_MISS1", 0.0f);
    } else if (it->val->x10 == 0 || it->val->x14 == 0) {
        fn_80083DC4(lbl_804CB9B8, 1);
        fn_80253EE4("SFX_SYS_MISS1", 0.0f);
    } else {
        lbl_804CB9C0 = lbl_804CB9BC->x24;
        lbl_804CB9C4 = lbl_804CB9BC->x2C;
        lbl_804CB9C8 = lbl_804CB9BC->x38;
        fn_80253EE4("SFX_SYS_SELECT3", 0.0f);
    }
}
static inline void Bit(u32* w, u32 k) {
    while (k >= 32) { k -= 32; w++; }
    *w |= 1 << k;
}
/* marks it seen and runs its scripts */
void fn_801B1EE4(void) {
    TutNode* it = Adv(lbl_804CB9BC->list->first, lbl_804CB9BC->x2C);
    Bit((u32*)(lbl_803CAB38 + 0xF0), it->val->id);
    fn_801D0C68(fn_800C3558(), it->val->x10);
    fn_801D0C68(fn_800C3558(), it->val->x14);
    fn_801D0C88(fn_800C3558(), "TutEntryCommon");
    fn_8009E554("ComebackFunc", lbl_804CB9B8);
}
}
