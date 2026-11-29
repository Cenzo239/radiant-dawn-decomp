/* Unit table loops: units at a position, side counts, 8012CF28..8012D07C. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int fn_8011B77C(void*, void*);
extern void fn_8010E41C(void*, int);
extern void fn_8010E27C(void*, Unit*);
extern void fn_8010E168(void*, Unit*);
extern void fn_8010DF10(void*, int);
extern void fn_8010DF24(void*);
extern void fn_8011FDD8(Unit*, int);
extern void fn_80126EB0(Unit*, int, int);
extern void* fn_80076F54(void*);
extern Unit* fn_80127B68(Unit*);
extern void fn_80121700(Unit*, void*);
extern int fn_80121A28(Unit*, void*);
extern void fn_801221E8(Unit*, int);
extern u8* fn_8024BCA0(void);
extern void fn_800F68DC(Unit*, int);
extern void fn_800F6AEC(Unit*, int);
extern void fn_800F7410(Unit*, int);
extern void fn_800F39DC(Unit*);
extern void fn_800F7A98(Unit*);
extern void fn_800F7D04(Unit*);
extern void fn_800F7BF4(Unit*);
extern void fn_800F91B8(Unit*);
extern void fn_800F93E4(Unit*);
extern void fn_800F9890(void);
extern void fn_800F98CC(void);
extern void fn_800FAD48(void);
extern void fn_800FB824(void);
#if TARGET_PC
extern FE10_PROTO void fn_800F8030(p32arg);
#else
extern void fn_800F8030(int);
#endif
extern int fn_800F69E4(Unit*);
extern int fn_800F760C(Unit*);
extern void* fn_801246A4(Unit*);
extern void fn_800C7B18(void*, int);
#if TARGET_PC
extern FE10_PROTO void fn_80102928(Unit*, int, int, int, p32arg);
#else
extern void fn_80102928(Unit*, int, int, int, int);
#endif
extern void fn_80083B78(void*);
extern void* fn_80081194(void*, void*);
extern u64 fn_8017DA30(u64);
extern u32 lbl_804CB5F4;
extern u32 lbl_804CA710;
extern void* memset(void*, int, u32);
extern void* lbl_804CA4D8;
extern char lbl_80369258[];
extern u8 lbl_80385E20[];
extern u8 lbl_80385E44[];

struct Team {
    Unit* head;
    Unit* tail;
    int n;
};

extern Team* lbl_804CB814;

static inline void SideSet(u8* tbl, const u8* a) {
    for (; *a != 0xff; a++) {
        tbl[*a] = 1;
    }
}

Unit* fn_8012CF28(int x, int y) {
    u8 tbl[0xb];
    int i;
    fn_8010E41C(tbl, 3);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person && tbl[v->team[8]] && !(v->flags & 0x80000001C) && x == v->x && y == v->y) {
            return v;
        }
    }
    return 0;
}

int fn_8012D07C(u32 t) {
    u8 tbl[0xb];
    int n = 0;
    int i;
    fn_8010E41C(tbl, (u8)t);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person && tbl[v->team[8]]) {
            n++;
        }
    }
    return n;
}

}
