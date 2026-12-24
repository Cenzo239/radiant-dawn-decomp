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
extern u8 lbl_8041EB20[0x100];
int fn_800CA3DC(const char*, f32, int);
void fn_80080B70(int, f32);
void fn_80080B00(int, void*, f32);
void fn_801A1DCC(void*, void*, f32, f32);
int fn_801A2224(void*);
void fn_80253EE4(const char*, f32);
}
class AV { public: void* x0; virtual int v8(); virtual int vC(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(); virtual int v64(); virtual int v68(); virtual int v6C(); virtual int v70(); virtual int v74(); virtual int v78(); virtual int v7C(); virtual int v80(); virtual int v84(); virtual int v88(); virtual int v8C(); virtual int v90(); virtual int v94(); virtual int v98(); virtual int v9C(); virtual int vA0(); virtual int vA4(); virtual int vA8(); virtual int vAC(); virtual int vB0(); virtual int vB4(); virtual int vB8(); virtual int vBC(); virtual u32 vC0(int); virtual int vC4(); virtual int vC8(); virtual int vCC(); virtual int vD0(); 
  u8 p8[0x18]; const char* x20; };
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036ED60: "M_ASK_Y", "M_ASK_N", "") */
#if !TARGET_PC
/* Pool order: the TU's strings start with the two labels of fn_801DFF2C, ahead of the "" used
   here, and its .sdata2 has that function's 10.0f (lbl_804CF8A0) ahead of fn_801DF814's 0.5f
   (probably made by an earlier sibling of fn_801DFF2C that the link dropped). This dead helper
   (force_active off, dead-stripped; declared, so the TU generator keeps it) makes the three. */
extern "C" void fe10_pool_order_801DF530(const char** s, volatile f32* f);
#pragma push
#pragma force_active off
extern "C" void fe10_pool_order_801DF530(const char** s, volatile f32* f) {
    s[0] = "M_ASK_Y";
    s[1] = "M_ASK_N";
    f[0] = 10.0f;
}
#pragma pop
#endif
/* strtok, called by fn_801E0B68. Each of its two calls has a separator string of its own, writable and outside the pool
   (lbl_804CA944 and lbl_804CA940), as the literals of a (non-static) inline function are. */
extern "C" char* fn_8029135C(char*, const char*);
inline char* firstLine(char* s) { return fn_8029135C(s, "\n"); }
inline char* nextLine() { return fn_8029135C(0, "\n"); }
static inline const char* txt(AV* o) {
    if (o->x20) return fn_800D0864(o->x20);
    return "";
}
extern "C" void fn_801DF530(AV* o) {
    /*P*/
    int hh;
    int a;
    s16 a2;
    int h1;
    const char* s;
    f32 x;
    f32 y;
/*E*/
    o->vD0();
    if (txt(o)) {
        fn_8007E154();
        fn_8007E720(-1.0f);
        fn_8007E174(0, 0x13);
        fn_8007E164();
        s = txt(o);
        a = (s16)o->v50() / 2;
        x = a - fn_800CA3DC(s, 1.0f, -1) / 2;
        h1 = (s16)o->vCC();
        a2 = (h1 - fn_800CB0FC(-1, 1.0f)) / 2;
        {
        hh = (s16)o->vC4();
        int dd = hh - (s16)o->vCC();
        y = dd + a2;
        }
        fn_800800D4(5);
        fn_80080330(x, y);
        fn_80080508(*fn_800CD204((u8)o->vB4()));
        if ((u8)o->vC0(1)) {
            fn_80080ABC(1, 2.0f);
        } else if ((u8)o->vC0(2)) {
            fn_80080B70(1, 1.0f);
        } else if ((u8)o->vC0(4)) {
            fn_80080B00(1, fn_800CD204(0x2a), 1.0f);
        }
        fn_80080C24(txt(o));
        fn_80080308();
    }
    fn_8007E154();
    fn_8007E7E8(0x80);
    fn_8007E164();
}

extern "C" {
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
/* (__alloca is the compiler's: declared here it would be an ordinary function of this file's
   namespace in the generated TU; host: __builtin_alloca, mwcc_compat.h) */
}
static inline f32 yOf(AV* o, int a) { s16 h7 = o->vC4(); int dd = h7 - (s16)o->vCC(); return dd + a; }
static inline f32 xOf(AV* o, const char* s) { s16 h7 = o->v50(); return (h7 - fn_800CA3DC(s, 1.0f, -1)) >> 1; }
#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
void fn_80024DA0(void); void fn_80024DA8(void); void fn_80024DB0(void); void fn_80024DB8(void);
void fn_80024DC0(void); void fn_80024DC8(void); void fn_80024DD0(void); void fn_80024DD8(void);
void fn_80024DE0(void); void fn_80024DF0(void); void fn_80024DFC(void); void fn_80024E18(void);
void fn_80024E20(void); void fn_80024E38(void); void fn_80024E4C(void); void fn_80024E58(void);
void fn_80024E80(void); void fn_80024E90(void); void fn_80024E98(void); void fn_80024EA0(void);
void fn_80024EA8(void); void fn_80051E84(void); void fn_80051E8C(void); void fn_800A3F8C(void);
void fn_800A3F94(void); void fn_800D4538(void); void fn_800D4570(void); void fn_800D45A8(void);
void fn_800D4A10(void); void fn_800D4CF0(void); void fn_800D4D68(void); void fn_800D4DFC(void);
void fn_800D568C(void); void fn_801750FC(void); void fn_80175104(void); void fn_80175114(void);
void fn_80175154(void); void fn_8017515C(void); void fn_80175164(void); void fn_8017516C(void);
void fn_80175174(void); void fn_8017517C(void); void fn_80175188(void); void fn_80175190(void);
void fn_80175198(void); void fn_801751A0(void); void fn_801751A8(void); void fn_801751B0(void);
void fn_801751B8(void); void fn_801751C0(void); void fn_801751D0(void); void fn_801751D8(void);
void fn_80175258(void); void fn_80175264(void); void fn_80175274(void); void fn_80175284(void);
void fn_8017528C(void); void fn_801D57BC(void); void fn_801D57FC(void); void fn_801D5804(void);
void fn_801D586C(void); void fn_801D5878(void); void fn_801DDDE8(void); void fn_801DDDF8(void);
void fn_801DDE18(void); void fn_801DDEC8(void); void fn_801DE060(void); void fn_801DE160(void);
void fn_801DE348(void); void fn_801DE3B8(void); void fn_801DF0D8(void); void fn_801DF160(void);
void fn_801DF1E8(void); void fn_801DF1F8(void); void fn_801DF2D4(void); void fn_801DF4F4(void);
void fn_801DF814(void); void fn_801DFA2C(void); void fn_801DFCAC(void); void fn_801DFCB4(void);
void fn_801DFCBC(void); void fn_801E06A8(void); void fn_801E06EC(void); void fn_801E06F4(void);
void fn_801E06FC(void); void fn_801E0704(void); void fn_801E070C(void); void fn_801E0714(void);
void fn_801E0754(void); void fn_801E09C4(void); void fn_801E0A4C(void); void fn_801E0AD4(void);
void fn_801E0B10(void); void fn_801E0B18(void); void fn_801E0B20(void); void fn_801E0B28(void);
void fn_801E0EC0(void); void fn_801E0EC8(void); void fn_801E0ED0(void); void fn_801E0ED8(void);
void fn_801E0FFC(void); void fn_801E1008(void); void fn_801E1014(void); void fn_801E101C(void);
void fn_801E1024(void); void fn_801E1030(void); void fn_801E1038(void); void fn_801E1044(void);
void fn_801E104C(void); void fn_801E1054(void); void fn_801E105C(void); void fn_801E1064(void);
void fn_801E1070(void);
void fn_801E0B68(AV* o);

/* Virtual tables of the yes/no prompts, in address order. The prompts are menus (vptr at +4, tables of 0xD4 bytes) and
   their two labels are menu commands (vptr at +0, tables of 0x78 bytes). */

/* the prompt with labels of the caller (fn_801E041C), no text of its own */
void* lbl_8038C2F8[53] = {
    0, 0, (void*)fn_80024EA8, (void*)fn_80024EA0, (void*)fn_801E06A8, (void*)fn_801DF1E8, (void*)fn_801DDDF8,
    (void*)fn_801DF1F8, (void*)fn_800D4538, (void*)fn_801DFCAC, (void*)fn_80024E98, (void*)fn_80024E90,
    (void*)fn_801DF814, (void*)fn_801DFA2C, (void*)fn_800D4CF0, (void*)fn_800D4D68, (void*)fn_800D4DFC,
    (void*)fn_80024E80, (void*)fn_801751A8, (void*)fn_801751A0, (void*)fn_80175154, (void*)fn_8017515C,
    (void*)fn_801751D8, (void*)fn_801751C0, (void*)fn_801751B8, (void*)fn_801751B0, (void*)fn_8017516C,
    (void*)fn_80175164, (void*)fn_80175188, (void*)fn_801E070C, (void*)fn_801E0704, (void*)fn_801E104C,
    (void*)fn_80024E58, (void*)fn_80024E4C, (void*)fn_801E1024, (void*)fn_800D45A8, (void*)fn_801E0714,
    (void*)fn_801DF2D4, (void*)fn_80175198, (void*)fn_80175190, (void*)fn_8017517C, (void*)fn_80175174,
    (void*)fn_801E0FFC, (void*)fn_801E1008, (void*)fn_8017528C, (void*)fn_80175284, (void*)fn_80175274,
    (void*)fn_80175264, (void*)fn_80175258, (void*)fn_801E06FC, (void*)fn_801E06F4, (void*)fn_801E06EC,
    (void*)fn_801DF4F4,
};
/* its "no" and "yes" */
void* lbl_8038C3D0[30] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801DFCB4, (void*)fn_80024DF0, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801E105C, (void*)fn_800D568C, (void*)fn_801E0754,
    (void*)fn_801E09C4, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
    (void*)fn_801E1044, (void*)fn_801E1054, (void*)fn_800A3F8C, (void*)fn_801E1030, (void*)fn_80175104,
    (void*)fn_800A3F94, (void*)fn_801E1038, (void*)fn_801750FC,
};
void* lbl_8038C448[30] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801DFCB4, (void*)fn_80024DF0, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801E105C, (void*)fn_800D568C, (void*)fn_801E0754,
    (void*)fn_801E0A4C, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
    (void*)fn_801E1044, (void*)fn_801E1054, (void*)fn_800A3F8C, (void*)fn_801E1030, (void*)fn_80175104,
    (void*)fn_800A3F94, (void*)fn_801E1038, (void*)fn_801750FC,
};
/* the prompt of fn_801E0274 */
void* lbl_8038C4C0[53] = {
    0, 0, (void*)fn_80024EA8, (void*)fn_80024EA0, (void*)fn_801DF530, (void*)fn_801DF1E8, (void*)fn_801DDDF8,
    (void*)fn_801DF1F8, (void*)fn_800D4538, (void*)fn_801DFCAC, (void*)fn_80024E98, (void*)fn_80024E90,
    (void*)fn_801DF814, (void*)fn_801DFA2C, (void*)fn_800D4CF0, (void*)fn_800D4D68, (void*)fn_800D4DFC,
    (void*)fn_80024E80, (void*)fn_801751A8, (void*)fn_801751A0, (void*)fn_80175154, (void*)fn_8017515C,
    (void*)fn_801751D8, (void*)fn_801751C0, (void*)fn_801751B8, (void*)fn_801751B0, (void*)fn_8017516C,
    (void*)fn_80175164, (void*)fn_80175188, (void*)fn_801E1070, (void*)fn_801E1064, (void*)fn_801E104C,
    (void*)fn_80024E58, (void*)fn_80024E4C, (void*)fn_801E1024, (void*)fn_800D45A8, (void*)fn_801E0B28,
    (void*)fn_801DF2D4, (void*)fn_80175198, (void*)fn_80175190, (void*)fn_8017517C, (void*)fn_80175174,
    (void*)fn_801E0FFC, (void*)fn_801E1008, (void*)fn_8017528C, (void*)fn_80175284, (void*)fn_80175274,
    (void*)fn_80175264, (void*)fn_80175258, (void*)fn_801E0B20, (void*)fn_801E0B18, (void*)fn_801E0B10,
    (void*)fn_801E0AD4,
};
/* the prompt of fn_801E00D0: a text of several lines (fn_801E0B68) */
void* lbl_8038C594[53] = {
    0, 0, (void*)fn_80024EA8, (void*)fn_80024EA0, (void*)fn_801E0B68, (void*)fn_801DF1E8, (void*)fn_801DDDF8,
    (void*)fn_801DF1F8, (void*)fn_800D4538, (void*)fn_801DFCAC, (void*)fn_80024E98, (void*)fn_80024E90,
    (void*)fn_801DF814, (void*)fn_801DFA2C, (void*)fn_800D4CF0, (void*)fn_800D4D68, (void*)fn_800D4DFC,
    (void*)fn_80024E80, (void*)fn_801751A8, (void*)fn_801751A0, (void*)fn_80175154, (void*)fn_8017515C,
    (void*)fn_801751D8, (void*)fn_801751C0, (void*)fn_801751B8, (void*)fn_801751B0, (void*)fn_8017516C,
    (void*)fn_80175164, (void*)fn_80175188, (void*)fn_801E1070, (void*)fn_801E1064, (void*)fn_801E104C,
    (void*)fn_80024E58, (void*)fn_80024E4C, (void*)fn_801E1024, (void*)fn_800D45A8, (void*)fn_801E0ED8,
    (void*)fn_801DF2D4, (void*)fn_80175198, (void*)fn_80175190, (void*)fn_8017517C, (void*)fn_80175174,
    (void*)fn_801E0FFC, (void*)fn_801E1008, (void*)fn_8017528C, (void*)fn_80175284, (void*)fn_80175274,
    (void*)fn_80175264, (void*)fn_80175258, (void*)fn_801E0EC0, (void*)fn_801E0ED0, (void*)fn_801E0EC8,
    (void*)fn_801DF4F4,
};
/* the plain prompt (fn_801DFF2C) */
void* lbl_8038C668[53] = {
    0, 0, (void*)fn_80024EA8, (void*)fn_80024EA0, (void*)fn_801DF530, (void*)fn_801DF1E8, (void*)fn_801DDDF8,
    (void*)fn_801DF1F8, (void*)fn_800D4538, (void*)fn_801DFCAC, (void*)fn_80024E98, (void*)fn_80024E90,
    (void*)fn_801DF814, (void*)fn_801DFA2C, (void*)fn_800D4CF0, (void*)fn_800D4D68, (void*)fn_800D4DFC,
    (void*)fn_80024E80, (void*)fn_801751A8, (void*)fn_801751A0, (void*)fn_80175154, (void*)fn_8017515C,
    (void*)fn_801751D8, (void*)fn_801751C0, (void*)fn_801751B8, (void*)fn_801751B0, (void*)fn_8017516C,
    (void*)fn_80175164, (void*)fn_80175188, (void*)fn_801E1070, (void*)fn_801E1064, (void*)fn_801E104C,
    (void*)fn_80024E58, (void*)fn_80024E4C, (void*)fn_801E1024, (void*)fn_800D45A8, (void*)fn_80175114,
    (void*)fn_801DF2D4, (void*)fn_80175198, (void*)fn_80175190, (void*)fn_8017517C, (void*)fn_80175174,
    (void*)fn_801E0FFC, (void*)fn_801E1008, (void*)fn_8017528C, (void*)fn_80175284, (void*)fn_80175274,
    (void*)fn_80175264, (void*)fn_80175258, (void*)fn_801E101C, (void*)fn_801E1014, (void*)fn_801751D0,
    (void*)fn_801DF4F4,
};
/* "no" and "yes" of the last three, and the base class of all the labels */
void* lbl_8038C740[30] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801DFCB4, (void*)fn_80024DF0, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801E105C, (void*)fn_800D568C, (void*)fn_801DFCBC,
    (void*)fn_801DF160, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
    (void*)fn_801E1044, (void*)fn_801E1054, (void*)fn_800A3F8C, (void*)fn_801E1030, (void*)fn_80175104,
    (void*)fn_800A3F94, (void*)fn_801E1038, (void*)fn_801750FC,
};
void* lbl_8038C7B8[30] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801DFCB4, (void*)fn_80024DF0, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801E105C, (void*)fn_800D568C, (void*)fn_801DFCBC,
    (void*)fn_801DF0D8, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
    (void*)fn_801E1044, (void*)fn_801E1054, (void*)fn_800A3F8C, (void*)fn_801E1030, (void*)fn_80175104,
    (void*)fn_800A3F94, (void*)fn_801E1038, (void*)fn_801750FC,
};
void* lbl_8038C830[30] = {
    0, 0, (void*)fn_80024E18, (void*)fn_801DFCB4, (void*)fn_80024DF0, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_801E105C, (void*)fn_800D568C, (void*)fn_801DFCBC,
    (void*)fn_80024E38, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_801DE348, (void*)fn_801DE3B8,
    (void*)fn_801E1044, (void*)fn_801E1054, (void*)fn_800A3F8C, (void*)fn_801E1030, (void*)fn_80175104,
    (void*)fn_800A3F94, (void*)fn_801E1038, (void*)fn_801750FC,
};
/* the framed menu from which the prompts derive; other units derive menus from it too (fn_801D2458, fn_801F243C) */
void* lbl_8038C8A8[42] = {
    0, 0, (void*)fn_80024EA8, (void*)fn_80024EA0, (void*)fn_801DE060, (void*)fn_801DDDE8, (void*)fn_801DDDF8,
    (void*)fn_801DDE18, (void*)fn_800D4538, (void*)fn_800D4570, (void*)fn_80024E98, (void*)fn_80024E90,
    (void*)fn_801DE160, (void*)fn_800D4A10, (void*)fn_800D4CF0, (void*)fn_800D4D68, (void*)fn_800D4DFC,
    (void*)fn_80024E80, (void*)fn_801751A8, (void*)fn_801751A0, (void*)fn_80175154, (void*)fn_8017515C,
    (void*)fn_801D5804, (void*)fn_801D57FC, (void*)fn_801751B8, (void*)fn_801751B0, (void*)fn_8017516C,
    (void*)fn_80175164, (void*)fn_80175188, (void*)fn_80051E8C, (void*)fn_80051E84, (void*)fn_801D5878,
    (void*)fn_80024E58, (void*)fn_80024E4C, (void*)fn_801D586C, (void*)fn_800D45A8, (void*)fn_801D57BC,
    (void*)fn_801DDEC8, (void*)fn_80175198, (void*)fn_80175190, (void*)fn_8017517C, (void*)fn_80175174,
};

/* sound names the prompts return: decide yes, decide no, open, close, move the cursor (fn_801E0FFC, fn_801E1008,
   fn_801E1070, fn_801E1064, fn_801E1024) */
char lbl_8038C950[] = "SFX_SYS_SELECT3";
char lbl_8038C960[] = "SFX_SYS_SELECT1";
char lbl_8038C970[] = "SFX_SYS_ATT_WINDOW_OPEN1";
char lbl_8038C98C[] = "SFX_SYS_ATT_WINDOW_CLOSE1";
char lbl_8038C9A8[] = "SFX_SYS_CURSOR_WINDOW_MOVE2";
}
#endif
extern "C" void fn_801E0B68(AV* o) {
    /*P*/
    char* s;
    f32 y;
    int a;
    s16 h;
    s16 hh;
    int hi;
    f32 x;
    char* buf;
/*E*/
    o->vD0();
    if (txt(o)) {
        buf = (char*)__alloca(strlen(txt(o)) + 1);
        strcpy(buf, txt(o));
        fn_8007E154();
        fn_8007E720(-1.0f);
        fn_8007E174(0, 0x13);
        fn_8007E164();
        h = o->vCC();
        a = (h - fn_800CB0FC(-1, 1.0f)) >> 1;
        hh = o->vC4();
        {
        int dd = hh - (s16)o->vCC();
        y = dd + a;
        }
        s = firstLine(buf);
        while (s) {
            hi = (s16)o->v50();
            x = (hi - fn_800CA3DC(s, 1.0f, -1)) >> 1;
            fn_800800D4(5);
            fn_80080330(x, y);
            fn_80080508(*fn_800CD204((u8)o->vB4()));
            if ((u8)o->vC0(1)) {
                fn_80080ABC(1, 2.0f);
            } else if ((u8)o->vC0(2)) {
                fn_80080B70(1, 1.0f);
            } else if ((u8)o->vC0(4)) {
                fn_80080B00(1, fn_800CD204(0x2a), 1.0f);
            }
            fn_80080C24(s);
            fn_80080308();
            y += (f32)(s16)o->vCC();
            s = nextLine();
        }
    }
    fn_8007E154();
    fn_8007E7E8(0x80);
    fn_8007E164();
}
