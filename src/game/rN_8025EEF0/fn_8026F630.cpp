/* Sound room: the process script, the setup of the state and the creation of the process */
#include "game/rN_8025EEF0/soundroom.h"

/* The scroll bar (constructor of the base class: fn_80179660). Its class table: two zero words (no RTTI), then the
   virtual functions, the same as in the base class (lbl_80387C60). */
struct BarVt {
    void* rtti;
    int offset;
    int (*capTile)(void);   /* picture of the ends of the thumb */
    int (*bodyTile)(void);  /* picture of its middle */
    int (*v10)(void);
    void* (*destroy)(void* bar, int del);
};
struct Bar { u8 pad[0x28]; const BarVt* vt; };

extern "C" {

u8* fn_800D4228(const char* s);
u8* fn_800D4188(const char* s, void* p);
void fn_800D3990(u8* p);
void fn_80179660(void* p);
void fn_8017985C(void* p, int a);
void fn_80179864(void* p, int a);
void fn_801798A8(void* p, int a);
void fn_801C6EAC(const char* a, const char* b, char* c);
void fn_800068A0(void* a, char* b);
void fn_800068EC(void* a, const char* b, int c);
s16 fn_8024F3C8(const char* s);
int fn_802454C8(void* s, int a);
void fn_8026D63C(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80392520[21];
extern BarVt lbl_80392578;
extern char lbl_804CAB10[];
#else
void fn_8026D73C(void);
void fn_8026E9DC(void);
void fn_8026F630(void);
void fn_8026FA9C(void);
void* fn_8026FBC8(void* p, int del);
int fn_8026FC20(void);
int fn_8026FC28(void);
int fn_8026FC30(void);

/* Script of the process. Commands: the opcode in the low 12 bits (0x003 name, 0x004 function at the end, 0x005 idle
   function, 0x00A yield, 0x00F call, 0x01A loop function, 0x102 fade and 0x104 wait for it), the length in words in bits
   12-15, the argument in the high half. */
#pragma push
#pragma pool_strings off /* the name stands alone in front of the string pool (0x80373400) */
void* lbl_80392520[21] = {
    (void*)0x2003, (void*)"E_SoundRoom", (void*)0x2004, (void*)fn_8026FA9C, (void*)0x100A,
    (void*)0x32102, (void*)0x64, (void*)0x1104, (void*)0x200F, (void*)fn_8026F630, (void*)0x2005, (void*)fn_8026D73C,
    (void*)0x22102, (void*)0xFA, (void*)0x201A, (void*)fn_8026E9DC, (void*)0x1104,
    (void*)0x32102, (void*)0xFA, (void*)0x1104, 0,
};
#pragma pop
/* fn_8027D790, the constructor as a function of its own, uses it too. */
BarVt lbl_80392578 = {0, 0, fn_8026FC30, fn_8026FC28, fn_8026FC20, fn_8026FBC8};
/* The empty name that the class's operator new (fn_8027D784) gives to the allocator. */
#pragma push
#pragma explicit_zero_data on
char lbl_804CAB10[] = "";
#pragma pop
#endif

void fn_8026F630(void) {
    char buf[0x60];
/*P*/
    int i;
    int off;
    Bar* b;
    RoomPicture* e;
    void* sv;
/*E*/
    int z = 0;
    lbl_804CC044->m20 = -1;
    lbl_804CC044->m24 = z;
    lbl_804CC044->m28 = -1;
    lbl_804CC044->m40 = 0xFF;
    lbl_804CC044->m42 = 0xFF;
    lbl_804CC044->m14E = z;
    lbl_804CC044->m14C = z;
    lbl_804CC044->m148 = z;
    lbl_804CC044->m150 = z;
    lbl_804CC044->m154 = -100;
    lbl_804CC044->m156 = -100;
    lbl_804CC044->m16A = z;
    lbl_804CC044->m16C = z;
    lbl_804CC044->m162 = 0x68;
    lbl_804CC044->m164 = 0x90;
    lbl_804CC044->m166 = 400;
    lbl_804CC044->m168 = 0xE0;
    lbl_804CC044->m16E = z;
    lbl_804CC044->file = (int*)fn_80075D78("soundroom.bin");
    {
        int* fp = lbl_804CC044->file;
        RoomPicture* it;
        int j;
        lbl_804CC044->n = *fp++;
        lbl_804CC044->items = (RoomPicture*)fp;
        it = (RoomPicture*)fp;
        for (j = 0; j < lbl_804CC044->n; j++, it++) {
        }
        lbl_804CC044->m10 = *(int*)it;
        lbl_804CC044->e2 = (RoomSong*)((int*)it + 1);
    }
    lbl_804CC044->m1C = 0;
    {
        e = &lbl_804CC044->items[lbl_804CC044->m1C];
        fn_800D4188(e->name, lbl_804CC040);
    }
    lbl_804CC044->m38 = e->name;
    fn_800D3990(fn_800D4228(lbl_804CC044->m38));
    {
        f32 y = e->y;
        f32 x = e->x;
        u8* m = fn_800D4228(lbl_804CC044->m38);
        *(f32*)(m + 0x40) = x;
        *(f32*)(m + 0x44) = y;
        *(f32*)(m + 0x48) = -700.0f;
    }
    {
        f32 s = (f32)e->s / 100.0f;
        u8* m = fn_800D4228(lbl_804CC044->m38);
        *(f32*)(m + 0x54) = s;
        *(f32*)(m + 0x58) = s;
    }
    lbl_804CC044->m3C = 0;
    {
        b = (Bar*)fn_80078CCC(0x2C, lbl_804CAB10, 0);
        if (b != 0) {
            fn_80179660(b);
            b->vt = &lbl_80392578;
        }
        lbl_804CC044->bar = b;
    }
    fn_8017985C(lbl_804CC044->bar, lbl_804CC044->m10 * 0x1C);
    fn_80179864(lbl_804CC044->bar, 0xC4);
    fn_801798A8(lbl_804CC044->bar, 1);
    fn_801C6EAC("window/soundroom/soundroom", ".cms", buf);
    fn_800068A0(lbl_804CC044, buf);
    lbl_804CC044->tex2 = 0;
    if (fn_801D09F0() != 0) {
        fn_800068EC(&lbl_804CC044->tex2, "/window/fence.tpl", 0x80);
    }
    lbl_804CC044->m158 = 4;
    lbl_804CC044->m15A = lbl_804CC044->m154;
    lbl_804CC044->m15C = lbl_804CC044->m156;
    lbl_804CC044->m15E = lbl_804CC044->m162 + 0x16;
    lbl_804CC044->m160 = lbl_804CC044->m164 + 0xE + (lbl_804CC044->m24 - lbl_804CC044->m14E) * 0x1C;
    sv = fn_8024BC94();
    lbl_804CC044->m30 = 0;
    i = 0;
    off = 0;
    for (; i < lbl_804CC044->m10; off += 8, i++) {
        if (fn_802454C8(sv, fn_8024F3C8(*(const char**)((u8*)lbl_804CC044->e2 + off)))) {
            lbl_804CC044->m30++;
        }
    }
    if (lbl_804CC044->m30 != 0) {
        lbl_804CC044->m34 = (u8*)fn_80078CCC(lbl_804CC044->m30, "", 0);
    } else {
        lbl_804CC044->m34 = 0;
    }
    fn_8026D63C();
}

void fn_8026FB6C(void* parent) {
    lbl_804CC040 = (SoundRoomProc*)fn_80081194(lbl_80392520, parent);
    lbl_804CC040->m30 = (SoundRoom*)fn_80078CCC(0x170, "", 0);
    lbl_804CC044 = lbl_804CC040->m30;
}

}
