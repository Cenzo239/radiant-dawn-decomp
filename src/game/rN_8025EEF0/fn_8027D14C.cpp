/* fn_8027D14C: exact (round m27a). The stores through fn_80272A8C and fn_80272B08 and the 802732FC call are written as
 * expressions (sibling fn_8027C5CC's cntm1/go2 spellings) instead of named locals; i = 0 before off = 0. */
/* Conversation room setup (normal and FE8 data) */
#include "game/rN_8025EEF0/room.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

void* memset(void* p, int v, u32 n);
Room* fn_80272A14(void);
u8* fn_80272A8C(void);
f32* fn_80272B08(void);
void fn_80272FAC(int a, int b, int c);
void* fn_8027D784(int n);
void* fn_8027D790(void* p);
void fn_801798A8(void* p, int a);
C4* fn_800CD204(int i);
void fn_80179A58(void* p, C4* c);
void fn_801C6EAC(const char* a, const char* b, char* c);
void fn_800068A0(void* a, char* b);
void* fn_80076F54(const char* s);
void fn_80274A14(void);
void fn_802732FC(int a, int b, int c);
void fn_8027D6F8(void* p);
int fn_8027D700(void* p);
int fn_8027D728(void* p);
int fn_8027D708(void* p);
int fn_80272E3C(int id);
int fn_802401F4(void* p);
f32 fn_80272D58(void);
int fn_80272B84(void);

static inline int cntm1(void) { return fn_802401F4(&lbl_804CC074->items[*(s16*)(fn_80272A8C() + 8)]) - 1; }

void fn_8027D14C(void) {
    char buf[0x60];
    int off;
    int* f;
    void* rr;
    int i;
    s16 v1;
    s16 v2;
    u8* e;
    f32 c;
    f32 n;
    memset(lbl_804CC074, 0, sizeof(Fe8St));
    lbl_804CC074->mEC = 0xFF;
    fn_80272A14()->m48 = 304.0f;
    fn_80272A14()->m4C = 244.0f;
    fn_80272A14()->m50 = 1.0f;
    fn_80272FAC(-100, -100, 0);
    lbl_804CC074->flags = fn_8024BC94();
    {
        rr = fn_8027D784(0x2C);
        if (rr != 0) rr = fn_8027D790(rr);
        fn_80272A14()->m58 = rr;
    }
    fn_801798A8(fn_80272A14()->m58, 1);
    {
        C4 cc = *fn_800CD204(4);
        fn_80179A58(fn_80272A14()->m58, &cc);
    }
    fn_801C6EAC("window/conversationroom/conversationroom", ".cms", buf);
    fn_800068A0(&lbl_804CC074->room.m5C, buf);
    fn_80075D78("Mess/e_yell_fe8.m");
    {
        f = (int*)fn_80076F54("CONVERSATION_FE8_YELL_DATA");
        lbl_804CC074->n = *f;
        lbl_804CC074->items = (Fe8Item*)(f + 1);
    }
    fn_80272A14()->m44 = 0x1B0;
    fn_80272A14()->m46 = 0xF8;
    { v1 = fn_80272A14()->m44; fn_80272A14()->m40 = -v1 / 2; }
    { v2 = fn_80272A14()->m46; fn_80272A14()->m42 = -v2 / 2; }
    fn_80272A14()->m54 = 0;
    *(s16*)(fn_80272A8C() + 0xC) = 5;
    *(s16*)(fn_80272A8C() + *(s16*)(fn_80272A8C() + 0xC) * 2) = cntm1();
    *(f32*)((u8*)fn_80272B08() + *(s16*)(fn_80272A8C() + 0xC) * 4) = 0.0f;
    fn_802732FC(fn_80272B84(), (int)fn_80272D58(), 0);
    c = 0.0f;
    n = 3.0f * (f32)lbl_804CC074->n;
    i = 0;
    off = 0;
    for (; i < lbl_804CC074->n; off += 0x2C, i++) {
        e = (u8*)lbl_804CC074->items + off;
        if (fn_80272E3C(fn_8027D700(e)) != 0) c += 1.0f;
        if (fn_80272E3C(fn_8027D728(e)) != 0) c += 1.0f;
        if (fn_80272E3C(fn_8027D708(e)) != 0) c += 1.0f;
    }
    lbl_804CC074->mF0 = (int)(100.0f * (c / n));
}

}
