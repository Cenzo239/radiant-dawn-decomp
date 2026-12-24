/* Battle map, main file: opening and closing the heap of a chapter's map, its opening movie, and small callbacks of the
   scripts in fn_80044530.cpp. */
#include "game/rT_80026898/types.h"
#include "game/rT_80026898/u_80042AE8.h"
#pragma use_lmw_stmw on
extern "C" {
extern GameState lbl_803CAB38;
extern char lbl_80379FA8[];
extern char lbl_8037A1B0[];
extern u8 lbl_803EC898[];
void fn_80114D00(void*);
#if TARGET_PC
FE10_PROTO void fn_801484B4(p32arg);
#else
void fn_801484B4(int);
#endif
void* fn_80083B84(void*);
void fn_80083DC4(void*, u8);
u8* fn_8006074C(void*);
#if TARGET_PC
FE10_PROTO ptr32<void> fn_800680D0(void*);
#else
void* fn_800680D0(void*);
#endif
void fn_80257340(void*, int);
void fn_800785FC(const char*, int);
void fn_80092A00(u8);
int fn_8023F9F4(const char*);
void fn_80075FB4(const char*, int);
void fn_8023F1A4(const char*, int);
void fn_800F35AC(void);
int fn_8007857C(void);
void fn_80078C2C(const char*);
void fn_8012D58C(void);
void fn_8012FA44(void);
int fn_80257628(void*);
void fn_80320978(s64);
void fn_80062598(void*, void*);
char* strcpy(char*, const char*);
void fn_80291110(char*, const char*);
int fn_80060960(void*);
int fn_80060988(void*);
int fn_800609B0(void*);
void fn_8009E554(char*, void*);
void fn_8012D78C(void);
void* fn_800811E4(void*, void*);

void fn_800443F0(int a) {
    fn_80114D00(lbl_803EC898);
    fn_801484B4(a);
}

void fn_800444F4(int a) {
    fn_80083DC4(fn_80083B84(lbl_80379FA8), a);
}

void fn_80044654(void) {
    u8* d = fn_8006074C(&lbl_803CAB38);
    void* h = fn_800680D0(d);
    fn_80257340(h, 0x10000);
    fn_800785FC("BMAP_MEM", 0x180000);
    fn_80092A00(d[0x84]);
    if (fn_8023F9F4("zmap/always/dispos_c.bin") != 0x40000) {
        fn_80075FB4("zmap/always/dispos_c.bin", 0x40);
    }
    fn_8023F1A4("zmap/common.cmp", 0);
    fn_800F35AC();
    fn_800785FC("BMAP_FILE", fn_8007857C());
    fn_80078C2C("BMAP_MEM");
    fn_8012D58C();
    fn_8012FA44();
    while (fn_80257628(h) == 0) {
        fn_80320978(5LL * (*(u32*)0x800000F8 / 4 / 1000));
    }
}

void fn_80044758(u8* d) {
    void* h = fn_800680D0(d);
    fn_80257340(h, 0x10000);
    fn_800785FC("BMAP_MEM", 0x180000);
    fn_80092A00(d[0x84]);
    if (fn_8023F9F4("zmap/always/dispos_c.bin") != 0x40000) {
        fn_80075FB4("zmap/always/dispos_c.bin", 0x40);
    }
    fn_8023F1A4("zmap/common.cmp", 0);
    fn_800F35AC();
    fn_800785FC("BMAP_FILE", fn_8007857C());
    fn_80078C2C("BMAP_MEM");
    fn_8012D58C();
    fn_8012FA44();
    while (fn_80257628(h) == 0) {
        fn_80320978(5LL * (*(u32*)0x800000F8 / 4 / 1000));
    }
}

void fn_80044914(void* a) {
    fn_80062598(&lbl_803CAB38, a);
}

void fn_80044924(void* a) {
    char buf[0x48];
    int* d = (int*)fn_8006074C(&lbl_803CAB38);
    int n = *d;
    strcpy(buf, "Opening");
    fn_80291110(buf, (char*)n + 1);
    if (fn_80060960(&lbl_803CAB38)) {
        fn_80291110(buf, "_2");
    } else if (fn_80060988(&lbl_803CAB38)) {
        fn_80291110(buf, "_3");
    } else if (fn_800609B0(&lbl_803CAB38)) {
        fn_80291110(buf, "_4");
    }
    fn_8009E554(buf, a);
}

void fn_80044A04(void* a) {
    fn_80062598(&lbl_803CAB38, a);
    fn_8012D78C();
}

void fn_80044AF0(void* a, void* b) {
    *(void**)((u8*)fn_800811E4(lbl_8037A1B0, b) + 0x54) = a;
}
}
