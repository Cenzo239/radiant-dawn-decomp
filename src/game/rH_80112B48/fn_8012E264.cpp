/* Unit initialiser with the slot constructor, 8012E264 (split from fn_80118D24.cpp: other TU). */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {
extern void* memset(void*, int, u32);
extern void fn_80111B34(void*);
extern void fn_80111C24(void*, int);
extern void fn_8028BFD8(void*, void*, void*, u32, u32);
extern void fn_80129150(void*);
extern u8 lbl_80379438[];

#if TARGET_PC
struct Slot {
    FE10_P32(u8) item; /* host: 32-bit window offset, see fn_8011ABCC.cpp */
    u8 uses;
    u8 flags;
#else
struct Slot {
    u8* item;
    u8 uses;
    u8 flags;
#endif
    void init() {
        item = 0;
        uses = 2;
        flags = 0;
        if (item) {
            flags |= item[0x20] == 0 ? 1 : 0;
        }
    }
};

Unit* fn_8012E264(Unit* u) {
    u32 z = 0;
    *(u16*)u = z;
    u->flags = z;
    u->stat[7] = z;
    u->stat[6] = z;
    u->stat[5] = z;
    u->stat[4] = z;
    u->stat[3] = z;
    u->stat[2] = z;
    u->stat[1] = z;
    u->stat[0] = z;
    u->pad121[7] = z;
    u->pad121[6] = z;
    u->pad121[5] = z;
    u->pad121[4] = z;
    u->pad121[3] = z;
    u->pad121[2] = z;
    u->pad121[1] = z;
    u->pad121[0] = z;
    {
        Slot* s = (Slot*)u->skills;
        do {
            s->init();
            s++;
        } while (s < (Slot*)u->inv);
    }
    fn_8028BFD8(u->inv, (void*)fn_80111B34, (void*)fn_80111C24, 0x28, 7);
    *(u16*)((u8*)u + 0x382) = 0;
    *(u8**)((u8*)u + 0x2ec) = lbl_80379438;
    *(u8**)((u8*)u + 0x348) = lbl_80379438;
    *(u8**)((u8*)u + 0x358) = lbl_80379438;
    *(u8**)((u8*)u + 0x368) = lbl_80379438;
    *(u16*)((u8*)u + 0x384) = 0;
    *(u16*)((u8*)u + 0x386) = 0;
    *(u16*)((u8*)u + 0x388) = 0;
    *(u16*)((u8*)u + 0x38a) = 0;
    *(u16*)((u8*)u + 0x38c) = 0;
    *((u8*)u + 0x38e) = 0;
    *((u8*)u + 0x38f) = 0;
    fn_80129150((u8*)u + 0x3c4);
    return u;
}

}
