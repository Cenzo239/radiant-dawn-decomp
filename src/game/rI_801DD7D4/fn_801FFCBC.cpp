typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#define NULL 0
extern "C" {
extern u32 lbl_804CB700;
extern char lbl_803E7290[];
extern char lbl_803C8E80[];
struct C4 { u8 r, g, b, a; };
int fn_800CB0FC(int, f32);
void fn_8007E154(void);
void fn_8007E164(void);
#if TARGET_PC
FE10_PROTO void fn_8007E174(p32arg, int);
#else
void fn_8007E174(int, int);
#endif
void fn_8007E720(f32);
#if TARGET_PC
FE10_PROTO void fn_8007E74C(ptr32<const void>, ptr32<const void>);
#else
void fn_8007E74C(void*, void*);
#endif
void fn_8007E7B4(void);
void fn_8007E7E8(int);
void fn_800800D4(int);
void fn_80080308(void);
void fn_80080330(f32, f32);
void fn_80080ABC(int, f32);
void fn_80080C24(const char*);
void fn_80176EA8(int, int, int, const char*);
void fn_801D8ADC(int, int, int, int);
const char* fn_800D0864(const char*);
void fn_800CB3A8(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
void fn_800CB278(int, int, int, const char*, ...);
C4* fn_800CD204(int i);
void fn_80080508(C4);
void fn_80176F7C(int, int, int, int, int);
u32* fn_801E2204(void*, void*, void*);
void fn_801E2104(void* p, void* arg);
}
struct DB { u8 pad[0x44]; };
class DV : public DB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
    virtual int v18(int, int, int);
    virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48();
    virtual int v4C(); virtual int v50();
};
#define FONT ((DV*)lbl_803E7290)
class WV { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34(); };
static inline void ALPHA(f32 f) { fn_8007E154(); fn_8007E720(f); fn_8007E164(); }

extern "C" {
void fn_801D820C(s16, s16, int, int, int, int);
}
class OW { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(void*); u32 x4; u8 p8[0x34]; void* x3c; u32 x40; };
struct KB2 { u8 p[0x2d]; u8 x2d, x2e; u8 p2f[5]; int x34; struct { u8 p[8]; void* x8; }* x38; };
static inline BOOL idle(OW* o, KB2* c) { BOOL r = 0; if (c->x2d == 0 && c->x2e == 0 && o->x3c != 0) r = 1; return r; }
static inline void* top(KB2* c) { return c->x34 != 0 ? c->x38->x8 : 0; }

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* .data 0x8038D714-0x8038DDF8: what the original translation unit has between the jump tables of fn_801FE5F8 and
   fn_801FFCBC, in address order (the .data of the link unit is one block, so with both functions in C the objects
   between their tables belong to it). The other files of the unit use them through their labels: member function
   constants, the vtables of the screens' menu commands, menus, title strips and item lists, and the class of the
   process fn_801FE520 starts. Of the functions named here only the addresses matter. */
extern "C" {
void fn_80024DA0(void); void fn_80024DA8(void); void fn_80024DB0(void); void fn_80024DB8(void);
void fn_80024DC0(void); void fn_80024DC8(void); void fn_80024DD0(void); void fn_80024DD8(void);
void fn_80024DE0(void); void fn_80024DFC(void); void fn_80024E18(void); void fn_80024E20(void);
void fn_80024E4C(void); void fn_80024E58(void); void fn_80024E80(void); void fn_80024E90(void);
void fn_80024E98(void); void fn_80024EA0(void); void fn_80024EA8(void); void fn_80051E84(void);
void fn_80051E8C(void); void fn_800D4538(void); void fn_800D4570(void); void fn_800D45A8(void);
void fn_800D4CF0(void); void fn_800D4D68(void); void fn_800D4DFC(void); void fn_800D568C(void);
void fn_80175154(void); void fn_8017515C(void); void fn_80175164(void); void fn_8017516C(void);
void fn_80175174(void); void fn_8017517C(void); void fn_80175188(void); void fn_80175190(void);
void fn_80175198(void); void fn_801751A0(void); void fn_801751A8(void); void fn_801751B0(void);
void fn_801751B8(void); void fn_801D57FC(void); void fn_801D586C(void); void fn_801D5878(void);
void fn_801D5884(void); void fn_801D588C(void); void fn_801DDDF8(void); void fn_801DDEC8(void);
void fn_801DE060(void); void fn_801DE160(void); void fn_801DE348(void); void fn_801DE3B8(void);
void fn_801DE450(void); void fn_801DE6E0(void); void fn_801DE85C(void); void fn_801E0F18(void);
void fn_801E0FA0(void); void fn_801E0FA8(void); void fn_801E2424(void); void fn_801E2924(void);
void fn_801E2DF4(void); void fn_801E2DF8(void); void fn_801E2DFC(void); void fn_801E30C8(void);
void fn_801E31D4(void); void fn_801FC014(void); void fn_801FC0D8(void); void fn_801FC114(void);
void fn_801FC120(void); void fn_801FC12C(void); void fn_801FC1C4(void); void fn_801FC260(void);
void fn_801FC268(void); void fn_801FC274(void); void fn_801FC338(void); void fn_801FC3D0(void);
void fn_801FC3D8(void); void fn_801FC3E4(void); void fn_801FC4A8(void); void fn_801FC55C(void);
void fn_801FC564(void); void fn_801FC570(void); void fn_801FC680(void); void fn_801FC724(void);
void fn_801FC730(void); void fn_801FC73C(void); void fn_801FC7D4(void); void fn_801FC810(void);
void fn_801FC818(void); void fn_801FC824(void); void fn_801FC8BC(void); void fn_801FC934(void);
void fn_801FC940(void); void fn_801FC94C(void); void fn_801FC9E4(void); void fn_801FC9EC(void);
void fn_801FC9F8(void); void fn_801FCA04(void); void fn_801FCA58(void); void fn_801FCAA0(void);
void fn_801FCCEC(void); void fn_801FCEFC(void); void fn_801FCF7C(void); void fn_801FCFC0(void);
void fn_801FD0EC(void); void fn_801FD198(void); void fn_801FD234(void); void fn_801FD23C(void);
void fn_801FD244(void); void fn_801FD24C(void); void fn_801FD28C(void); void fn_801FD3FC(void);
void fn_801FD434(void); void fn_801FD518(void); void fn_801FD594(void); void fn_801FD5A0(void);
void fn_801FD5AC(void); void fn_801FD690(void); void fn_801FD700(void); void fn_801FD70C(void);
void fn_801FD718(void); void fn_801FD858(void); void fn_801FD894(void); void fn_801FDAA4(void);
void fn_801FDBB0(void); void fn_801FE048(void); void fn_801FE088(void); void fn_801FE0C8(void);
void fn_801FE108(void); void fn_801FE4C4(void); void fn_801FE504(void); void fn_801FE520(void);
void fn_801FE5C8(void); void fn_801FE5D4(void); void fn_801FE5E8(void); void fn_801FE5F8(void);
void fn_801FE698(void); void fn_801FE710(void); void fn_801FE724(void); void fn_801FE72C(void);
void fn_801FE8BC(void); void fn_801FE938(void); void fn_801FEEBC(void); void fn_801FEF10(void);
void fn_801FEFE0(void); void fn_801FF00C(void); void fn_801FF064(void); void fn_801FF6D4(void);
void fn_801FF9F0(void); void fn_801FFC14(void); void fn_801FFE80(void); void fn_801FFE90(void);
void fn_80200008(void); void fn_80200018(void); void fn_80200058(void); void fn_80200064(void);
void fn_8020029C(void); void fn_80200570(void);
void fn_801FFCBC(OW* o, KB2* c);
extern char lbl_8036F020[]; /* name of the process class */

/* a pointer to member function: a virtual one has its vtable offset, any other -1 and the function */
struct MemFn { int delta; int vtOffset; void* fn; };

MemFn lbl_8038D714 = { 0, -1, (void*)fn_801FDBB0 }; /* fn_801F4850 */
MemFn lbl_8038D720 = { 0, 0x60, 0 };                /* fn_801F4850 */
MemFn lbl_8038D72C = { 0, -1, (void*)fn_801FDBB0 }; /* fn_801F9030 */
MemFn lbl_8038D738 = { 0, 0x60, 0 };                /* fn_801F9030 */

/* menu commands built by fn_801F243C */
void* lbl_8038D748[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FC120, (void*)fn_801FC114, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FC0D8, (void*)fn_800D568C, (void*)fn_801DE450,
    (void*)fn_801FC014, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
};
void* lbl_8038D7A0[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FC268, (void*)fn_801FC260, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FC1C4, (void*)fn_800D568C, (void*)fn_801DE450,
    (void*)fn_801FC12C, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
};
void* lbl_8038D7F8[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FC3D8, (void*)fn_801FC3D0, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FC338, (void*)fn_800D568C, (void*)fn_801DE450,
    (void*)fn_801FC274, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
};
void* lbl_8038D850[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FC564, (void*)fn_801FC55C, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FC4A8, (void*)fn_800D568C, (void*)fn_801DE450,
    (void*)fn_801FC3E4, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
};
void* lbl_8038D8A8[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FC730, (void*)fn_801FC724, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FC680, (void*)fn_800D568C, (void*)fn_801DE450,
    (void*)fn_801FC570, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
};
void* lbl_8038D900[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FC818, (void*)fn_801FC810, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FC7D4, (void*)fn_800D568C, (void*)fn_801DE450,
    (void*)fn_801FC73C, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
};
void* lbl_8038D958[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FC940, (void*)fn_801FC934, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FC8BC, (void*)fn_800D568C, (void*)fn_801DE450,
    (void*)fn_801FC824, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
};
void* lbl_8038D9B0[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FC9F8, (void*)fn_801FC9EC, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FC9E4, (void*)fn_800D568C, (void*)fn_801DE450,
    (void*)fn_801FC94C, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
};
/* the menu itself */
void* lbl_8038DA08[42] = {
    0, 0, (void*)fn_80024EA8, (void*)fn_80024EA0, (void*)fn_801DE060, (void*)fn_801FCA58, (void*)fn_801FCA04,
    (void*)fn_801DE6E0, (void*)fn_800D4538, (void*)fn_800D4570, (void*)fn_80024E98, (void*)fn_80024E90,
    (void*)fn_801DE160, (void*)fn_801DE85C, (void*)fn_800D4CF0, (void*)fn_800D4D68, (void*)fn_800D4DFC,
    (void*)fn_80024E80, (void*)fn_801751A8, (void*)fn_801751A0, (void*)fn_80175154, (void*)fn_8017515C,
    (void*)fn_801E0F18, (void*)fn_801D57FC, (void*)fn_801751B8, (void*)fn_801751B0, (void*)fn_8017516C,
    (void*)fn_80175164, (void*)fn_80175188, (void*)fn_80051E8C, (void*)fn_80051E84, (void*)fn_801D5878,
    (void*)fn_80024E58, (void*)fn_80024E4C, (void*)fn_801D586C, (void*)fn_800D45A8, (void*)fn_801FE0C8,
    (void*)fn_801DDEC8, (void*)fn_80175198, (void*)fn_80175190, (void*)fn_801E0FA8, (void*)fn_801E0FA0,
};

/* the two-command menu built by fn_801F977C, and its commands */
void* lbl_8038DAB0[43] = {
    0, 0, (void*)fn_80024EA8, (void*)fn_80024EA0, (void*)fn_801FCF7C, (void*)fn_801FD198, (void*)fn_801DDDF8,
    (void*)fn_801FD0EC, (void*)fn_800D4538, (void*)fn_800D4570, (void*)fn_80024E98, (void*)fn_80024E90,
    (void*)fn_801FCCEC, (void*)fn_801FCAA0, (void*)fn_800D4CF0, (void*)fn_800D4D68, (void*)fn_800D4DFC,
    (void*)fn_80024E80, (void*)fn_801751A8, (void*)fn_801751A0, (void*)fn_80175154, (void*)fn_8017515C,
    (void*)fn_801FCEFC, (void*)fn_801D57FC, (void*)fn_801751B8, (void*)fn_801751B0, (void*)fn_8017516C,
    (void*)fn_80175164, (void*)fn_80175188, (void*)fn_801FD244, (void*)fn_801FD23C, (void*)fn_801D5878,
    (void*)fn_80024E58, (void*)fn_80024E4C, (void*)fn_801D586C, (void*)fn_800D45A8, (void*)fn_801FD24C,
    (void*)fn_801FCFC0, (void*)fn_80175198, (void*)fn_80175190, (void*)fn_8017517C, (void*)fn_80175174,
    (void*)fn_801FD234,
};
void* lbl_8038DB60[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FD5A0, (void*)fn_801FD594, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FD518, (void*)fn_800D568C, (void*)fn_801FD28C,
    (void*)fn_801FD434, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801FD3FC, (void*)fn_801DE3B8,
};
void* lbl_8038DBB8[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801FD70C, (void*)fn_801FD700, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801FD690, (void*)fn_800D568C, (void*)fn_801FD28C,
    (void*)fn_801FD5AC, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801FD3FC, (void*)fn_801DE3B8,
};

/* title strip and item detail box */
void* lbl_8038DC10[12] = {
    0, 0, (void*)fn_801FE088, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801FD718, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_801FD858,
};
void* lbl_8038DC40[12] = {
    0, 0, (void*)fn_801FE048, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801FD894, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_801FDAA4,
};
/* header with the twelve category icons (drawn by fn_801FFCBC): the class and its base */
void* lbl_8038DC70[12] = {
    0, 0, (void*)fn_801FE72C, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801FFCBC, (void*)fn_801FFE80, (void*)fn_801FFE90, (void*)fn_80200008, (void*)fn_801FE504,
};
void* lbl_8038DCA0[12] = {
    0, 0, (void*)fn_801FE4C4, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801FFCBC, (void*)fn_801FFE80, (void*)fn_801FFE90, (void*)fn_80200008, (void*)fn_801FE504,
};
/* item list: the class and its abstract base */
void* lbl_8038DCD0[25] = {
    0, 0, (void*)fn_801FE698, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801FF064, (void*)fn_801FF6D4, (void*)fn_801FF9F0, (void*)fn_801FFC14, (void*)fn_801FE108,
    (void*)fn_801FE5E8, (void*)fn_801FE5C8, (void*)fn_801FE5D4, (void*)fn_801FE710, (void*)fn_801FE724,
    (void*)fn_801FE5F8, (void*)fn_801FE8BC, (void*)fn_801FE938, (void*)fn_801FEEBC, (void*)fn_801FEF10,
    (void*)fn_801FEFE0, (void*)fn_801FF00C, (void*)fn_801FE520,
};
void* lbl_8038DD34[25] = {
    0, 0, 0, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924, (void*)fn_801FF064,
    (void*)fn_801FF6D4, (void*)fn_801FF9F0, (void*)fn_801FFC14, 0, 0, 0, 0, (void*)fn_801FE710, (void*)fn_801FE724,
    (void*)fn_801FE5F8, (void*)fn_801FE8BC, (void*)fn_801FE938, (void*)fn_801FEEBC, (void*)fn_801FEF10,
    (void*)fn_801FEFE0, (void*)fn_801FF00C, 0,
};

MemFn lbl_8038DD98 = { 0, 0x1c, 0 }; /* fn_801FF064 */
MemFn lbl_8038DDA4 = { 0, 0x20, 0 }; /* fn_801FF6D4 */
MemFn lbl_8038DDB0 = { 0, 0x28, 0 }; /* fn_801FFC14 */

/* class of the process fn_801FE520 starts */
void* lbl_8038DDC0[14] = {
    (void*)0x2003, (void*)lbl_8036F020, (void*)0x2004, (void*)fn_80200018, (void*)0x100a, (void*)0x200f,
    (void*)fn_80200058, (void*)0x201a, (void*)fn_80200064, (void*)0x200f, (void*)fn_8020029C, (void*)0x201a,
    (void*)fn_80200570, 0,
};
}
#endif

extern "C" void fn_801FFCBC(OW* o, KB2* c) {
    /*P*/
    u32 i;
    f32 x;
    f32 y;
    f32 st;
    /*E*/
    o->v18(c);
    x = 0.0f;
    y = x;
    st = 20.0f;
    for (i = 0; (int)i < 12; i++) {
        int tex;
        int on;
        ALPHA(0.01f);
        switch (i) {
        case 0: tex = 0xb; break;
        case 1: tex = 0xc; break;
        case 2: tex = 0xd; break;
        case 3: tex = 0xe; break;
        case 4: tex = 0xf; break;
        case 5: tex = 0x11; break;
        case 6: tex = 0x12; break;
        case 7: tex = 0x13; break;
        case 8: tex = 0x14; break;
        case 9: tex = 0x15; break;
        case 10: tex = 0x16; break;
        case 11: tex = 0x17; break;
        default: tex = 0xb; break;
        }
        on = 0;
        if (idle(o, c)) { void* k = o->x3c; if (top(c) == k) on = 1; }
        fn_801D820C(x, y, tex, i == o->x40, on, 0x10);
        x += st;
    }
}
