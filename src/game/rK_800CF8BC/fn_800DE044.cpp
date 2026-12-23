/* Script command: open the door tile event at (x, y). In skip mode the event is
   applied at once, otherwise through the door-open proc. Proposed name: ScrDoorOpen. */
#include "game/rK_800CF8BC/types.h"

#pragma use_lmw_stmw on

struct TileEv {
    u8 pad0;
    s8 x;
    s8 y;
};

extern u32 lbl_804CB700;
extern u8 lbl_803CB770[];

extern "C" {
void* fn_8013B9A8();
void* fn_80135800(void*, int, int, int, int);
u8* fn_800661A0(u8*, int, int, int, int);
int fn_80135F88(void*, void*, void**);
int fn_801CA248(void*);
void fn_801CA444(void*, int);
void fn_801379F8(void*, int);
void fn_8012D908();
void* fn_8009E898();
void fn_8013DCF0(void*, void*);
u8* fn_800C3558();

static inline void SceneDirty() {
    u8* s = fn_800C3558();
    s[0x1C] = 1;
}

static inline void OpenNow(int x, int y) {
    void* list[16];
    void* e;
    void* mm;
    void* m2;
    void* t;
    int i;
    int n;
    mm = fn_8013B9A8();
    if (mm) {
        e = fn_80135800(mm, x, y, 0x800, 0x10);
        if (e) {
            fn_800661A0(lbl_803CB770, (s8)x, (s8)y, 0x22, 0);
            m2 = fn_8013B9A8();
            if (m2) {
                n = fn_80135F88(m2, e, list);
                for (i = 0; i < n; i++) {
                    t = list[i];
                    if (fn_801CA248(t) == 0) {
                        fn_801CA444(t, 0);
                    }
                }
            }
            fn_801379F8(mm, 1);
            fn_8012D908();
        }
    }
}

int fn_800DE044(int x, int y) {
    TileEv* e;
    void* m = fn_8013B9A8();
    if (m == 0) {
        return 0;
    }
    if (lbl_804CB700 & 0x8001) {
        OpenNow(x, y);
        return 0;
    }
    e = (TileEv*)fn_80135800(m, x, y, 0x800, 0x10);
    if (e == 0) {
        return 0;
    }
    fn_8013DCF0(e, fn_8009E898());
    fn_800661A0(lbl_803CB770, e->x, (s8)*(u8*)&e->y, 0x22, 0);
    SceneDirty();
    return 1;
}
}
