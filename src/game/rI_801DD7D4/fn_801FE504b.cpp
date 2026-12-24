/* fn_80211D2C and fn_80212070: the tab strips of the item shop (three categories) and of the weapon shop (six) move with
   left and right; at either end they go round. The same function as fn_801FFE90 (fn_801FE5F8.cpp) and fn_8020540C (fn_80203838.cpp); these
   two are here because their sound is in the string pool of the shop screens (shop_str.h), which only that unit owns. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/shop_str.h"
#pragma auto_inline off

extern "C" {

extern VO0N* lbl_804CB5B8; /* the pad: v3C repeated, v48 pressed buttons */
void fn_80253EE4(const char*, f32);
class T; /* the list the strip belongs to; its member function picks the category */
typedef void (T::*PFn)(void*, int, int);
typedef struct Bp { u8 pad[0x3c]; T* x3c; int x40; PFn x44; } Bp;
/* last: the last tab */
#define SEL(fn, last) \
void fn(Bp* o, void* a) { \
    u32 k; \
    int cur; \
    int n; \
    if (inputBlocked()) { \
        return; \
    } \
    k = lbl_804CB5B8->v3C(); \
    lbl_804CB5B8->v48(); \
    cur = o->x40; \
    if (k & 0x100001) { \
        n = cur - 1; \
        if (cur == 0) { \
            n = last; \
        } \
        if (cur != n) { \
            if (o->x3c != NULL && o->x44 != NULL) { \
                (o->x3c->*o->x44)(a, n, 1); \
            } \
            fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f); \
        } \
    } else if (k & 0x200002) { \
        n = cur + 1; \
        if (cur == last) { \
            n = 0; \
        } \
        if (cur != n) { \
            if (o->x3c != NULL && o->x44 != NULL) { \
                (o->x3c->*o->x44)(a, n, 2); \
            } \
            fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f); \
        } \
    } \
}
SEL(fn_80211D2C, 2)
SEL(fn_80212070, 5)

}
