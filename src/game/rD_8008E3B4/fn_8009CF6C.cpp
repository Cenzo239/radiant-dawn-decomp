/* Script system startup, global flags and the item of a location event: fn_8009CF6C, fn_8009D958 and fn_8009DA7C of the
   original file 0x8009CF5C-0x8009DF28. */
#include "game/rD_8008E3B4/types.h"

/* The strings of the original file are one read-only object (lbl_80364A70, 0x98 bytes), in order of first use */
#pragma pool_strings on
#pragma readonly_strings on

extern "C" {

typedef struct FlagTable {
    u8 pad0[0x144];
    char* names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;

extern FlagTable lbl_803CAB38;
u32 fn_80076D18(const char* s);        /* string hash */
int fn_80291188(const char* a, const char* b); /* strcmp */

/* A script VM (fn_801D0EC0 runs it); fn_801D0B20 gives it a stack */
typedef struct ScriptVm {
    int* stack;       /* 0x00 */
    int stackWords;   /* 0x04 */
    u8* func;         /* 0x08 header of the function that runs */
    u8* pc;           /* 0x0C */
    int globalsTop;   /* 0x10 */
    int* locals;      /* 0x14 */
    int* sp;          /* 0x18 */
    s8 halt;          /* 0x1C a command that waits sets it: the script goes on in the next frame */
    s8 argc;          /* 0x1D arguments pushed for the next call */
    u8 inCommand;     /* 0x1E */
    u8 replaced;      /* 0x1F another VM took its place as the running one */
    void* proc;       /* 0x20 the process the script runs in (E_Event) */
} ScriptVm;

/* The .bss of the original file: its three VMs. Other files use them by name. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern ScriptVm lbl_803E5040;
extern ScriptVm lbl_803E5064;
extern ScriptVm lbl_803E5088;
#else
ScriptVm lbl_803E5040; /* the events */
ScriptVm lbl_803E5064; /* the tutorials (process E_TutEvent) */
ScriptVm lbl_803E5088; /* takes over while the event is suspended (command SuspendEvent) */
#endif

void fn_800C3784(int a, int b);
void fn_801D0B20(void* ctx, int n);
void fn_800C3560(void* ctx);
void fn_80091E38(void);
void fn_8009AE54(void);
void fn_800A35E0(void);
void fn_80181318(void);
void fn_800E1048(void);
void fn_8009CEA4(void);
void fn_801D0B08(void);
void fn_800C3840(const char* name, int k);
u8* fn_800C3558(void);
void fn_801D0C88(void* ctx, const char* name); /* runs a script function */
void* fn_800C3BC8(void* p);

static inline int flagFind(FlagTable* t, const char* const& name)
{
    u32 h = fn_80076D18(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline BOOL flagSlotUsed(FlagTable* t, int i)
{
    return i >= 0 && i < 0x80 && t->names[i] != NULL;
}

static inline void flagClearBit(FlagTable* t, int i)
{
    if (i >= 0 && i < 0x80) {
        t->bits[i >> 3] &= ~(1 << (i & 7));
    }
}

static inline void flagRegist(char* name)
{
    int i;
    if (flagFind(&lbl_803CAB38, name) < 0) {
        for (i = 0; i < 0x80; i++) {
            if (!flagSlotUsed(&lbl_803CAB38, i)) {
                lbl_803CAB38.names[i] = name;
                lbl_803CAB38.hashes[i] = fn_80076D18(name);
                flagClearBit(&lbl_803CAB38, i);
                break;
            }
        }
    }
}

static inline BOOL flagTestBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return 0;
    }
    return (t->bits[i >> 3] & (1 << (i & 7))) != 0;
}

static inline BOOL flagGetBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return 0;
    }
    return flagTestBit(t, i);
}

static inline int flagFindR(FlagTable*& q, const char* name, u32& h)
{
    int k;
    h = fn_80076D18(name);
    q = &lbl_803CAB38;
    for (k = 0; k < 0x80; k++, q = (FlagTable*)((u32*)q + 1)) {
        if (h == q->hashes[0] && fn_80291188(q->names[0], name) == 0) {
            return k;
        }
    }
    return -1;
}

void fn_8009CF6C(void)
{
    int i;
    fn_800C3784(0x20, 0x300);
    fn_801D0B20(&lbl_803E5040, 0x80);
    fn_801D0B20(&lbl_803E5064, 0x80);
    fn_801D0B20(&lbl_803E5088, 0x80);
    fn_800C3560(&lbl_803E5040);
    fn_80091E38();
    fn_8009AE54();
    fn_800A35E0();
    fn_80181318();
    fn_800E1048();
    fn_8009CEA4();
    fn_801D0B08();
    fn_800C3840("scripts/startup.cmb", 0);
    for (i = 0; i < 0x80; i++) {
        lbl_803CAB38.names[i] = NULL;
        lbl_803CAB38.hashes[i] = 0;
    }
    for (i = 0; i < 0x10; i++) {
        lbl_803CAB38.bits[i] = 0;
    }
    flagRegist("gf_canceled");
    flagRegist("gf_gameover");
    flagRegist("gf_complete");
    flagRegist("gf_reserved2");
    flagRegist("gf_reserved3");
    flagRegist("gf_reserved4");
    flagRegist("gf_reserved5");
    flagRegist("gf_reserved6");
    fn_801D0C88(fn_800C3558(), "RegistGlobalFlags");
}

static inline s16 rd16(u8* p)
{
    int t = p[0] << 8;
    t += p[1];
    return t;
}

static inline int rd32(u8* p)
{
    int a = p[0] << 24;
    a += p[1] << 16;
    a += p[2] << 8;
    a += p[3];
    return a;
}

/* The string a script function passes to the command `name`: the last one it pushes before the first call of it */
#pragma push
#pragma use_lmw_stmw on
void* fn_8009D958(u8* obj, const char* name)
{
    /*P*/
    u8* p;
    int run;
    char* s;
    int v;
    /*E*/
    v = 0;
    run = 1;
    p = *(u8**)(obj + 4);
    while (run) {
        u8 op = *p++;
        switch (op) {
        case 0:
            run = 0;
            break;
        case 0x1: case 0x3: case 0x5: case 0x7: case 0x9: case 0xb: case 0xd: case 0xf:
        case 0x11: case 0x13: case 0x15: case 0x17: case 0x19: case 0x37: case 0x41:
            p += 1;
            break;
        case 0x2: case 0x4: case 0x6: case 0x8: case 0xa: case 0xc: case 0xe: case 0x10:
        case 0x12: case 0x14: case 0x16: case 0x18: case 0x1a: case 0x3a: case 0x3b: case 0x3c:
        case 0x3d: case 0x3e:
            p += 2;
            break;
        case 0x1b: case 0x40:
            p += 4;
            break;
        case 0x1c:
            v = *p++;
            break;
        case 0x1d:
            v = rd16(p);
            p += 2;
            break;
        case 0x1e:
            v = rd32(p);
            p += 4;
            break;
        case 0x38: {
            s16 k = rd16(p);
            p += 3;
            s = *(char**)(*(u8**)(obj + 8) + 0x24);
            if (fn_80291188(name, s + k) == 0) {
                return s + v;
            }
            break;
        }
        }
    }
    return NULL;
}

/* The item that the location event of the tile gives, NULL: no such event, or its flag is set already */
void* fn_8009DA7C(int x, int y)
{
    /*P*/
    const char* name;
    u32 h;
    FlagTable* q;
    int i;
    u8* p;
/*E*/
    p = (u8*)fn_800C3BC8(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == 5 && (s8)x == *(s16*)(p + 0x14) && (s8)y == *(s16*)(p + 0x16)) {
            BOOL r;
            name = *(char**)(*(u8**)(p + 8) + 0x24) + *(u16*)(p + 0x1a);
            if (*name == 0) {
                r = 0;
            } else {
                i = flagFindR(q, name, h);
                r = flagGetBit(&lbl_803CAB38, i);
            }
            if (!r) {
                return fn_8009D958(p, "MindGetItem");
            }
        }
        p = (u8*)fn_800C3BC8(p);
    }
    return NULL;
}
#pragma pop

}
