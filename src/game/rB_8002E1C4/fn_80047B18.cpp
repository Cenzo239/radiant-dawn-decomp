#include "game/rT_80026898/types.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_803619D0) */
#pragma use_lmw_stmw on
extern "C" {
/* Scaffolding: sets the offsets of the unit's string pool in this file, not game code. It is not force_active, so
   the linker strips it, and it has a name of its own. */
#pragma push
#pragma force_active off
void StringPool_80047B18(const char** p) {
    p[0] = "EID_ENCOUNT";
    p[1] = "SFX_SYS_BIKKURI_MARK1";
    p[2] = "IID_REST";
    p[3] = "IID_LIVE";
    p[4] = "IID_FLUTTER";
    p[5] = "IID_TREASUREKEY";
    p[6] = "IID_SPRT_HEAL";
    p[7] = "IID_SPRT_HEAL_SP";
    p[8] = "%s%s#P%03X";
    p[9] = "MNT_BROKEN";
    p[10] = "SFX_FF_ITEM_LOST1";
}
#pragma pop

extern GameState lbl_803CAB38;
extern u8 lbl_803EC898[];
extern u8 lbl_803CB770[];
extern u8* lbl_804CB810;
extern Unit** lbl_804CB814;
extern int lbl_804CA0A0;
extern void* lbl_804CA500;
extern void* lbl_804CA58C;
extern char lbl_8037AE18[];
extern char lbl_8037DB60[];
extern char lbl_803CA9A0[];
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_804CA0B0[8];
extern char lbl_804CA0B8[8];
extern char lbl_804CA0C0[8];
#endif
extern char* lbl_8037AB10[];
extern u8 lbl_803E9000[];
void* memset(void*, int, int);
char* strcpy(char*, const char*);
void fn_80126EB0(Unit*, int, int);
void fn_8010354C(Unit*, Unit*, int, int, void*);
void fn_800F39DC(Unit*);
#if TARGET_PC
FE10_PROTO void fn_80108A20(void*, Unit*, int);
#else
void* fn_80108A20(void*, Unit*, int);
#endif
int fn_8011B77C(void*, void*);
void fn_8011EED4(Unit*, Unit*, int, void*, void*);
void* fn_80066130(void*, int, int, int);
void* fn_80081194(void*, void*);
int* fn_80077064(const char*);
int fn_8012E9B4(Unit*, Unit*);
char* fn_80291314(const char*, int);
u8* fn_8024BC94(void);
u8* fn_8024BCA0(void);
int fn_80290D04(char*, int, const char*, ...);
void fn_8023F1A0(char*, int);
void fn_80250D64(int, f32, f32);
int fn_8023F880(char*);
void* fn_80075FB4(const char*, int);
void fn_80083B78(void*);
#if TARGET_PC
FE10_PROTO void fn_801030B8(Unit*, int, int, int, int, p32arg);
#else
void fn_801030B8(Unit*, int, int, int, int, int);
#endif
Unit* fn_800CFB0C(void*);
#if TARGET_PC
FE10_PROTO void fn_8010301C(Unit*, Unit*, int, int, p32arg);
#else
void fn_8010301C(Unit*, Unit*, int, int, int);
#endif
void fn_80026C44(void*, Unit*, Unit*);
void fn_8002C53C(void*, int);
void fn_8002742C(void*, int);
int fn_80060914(void*);
void fn_8010E770(Unit**);
void fn_800610A4(void*);
void fn_8011B430(void*, void*);
void fn_8011A36C(void*);
void fn_8012D620(void);
void fn_80068A58(void);
void fn_8010E41C(char*, int);
void fn_80122460(Unit*);
void* fn_80062A9C(void*, u32 k);
u32* fn_80060728(void*);
void fn_801657DC(void*);
void fn_80165764(void*);
void fn_801657A0(void*);
void fn_80083DC4(void*, int);
int fn_8011799C(void*, int, int);
Unit* fn_8012D2B0(int k);
Unit* fn_8012D280(u8);
void fn_800620A8(f32, f32, void*);
int fn_8006041C(void*);
void fn_80060528(void*, int, u8*, u16*, u32*);
void* fn_80287358(void);
void fn_80245614(u8*, u8*, u32, u32, int, u8, u16, int, s64);
void* fn_801059B0(void);
int fn_80105158(void*);
void fn_801053EC(void*, u8*);
void fn_80105704(void*);
void fn_8011E300(Unit*, int, int, int);
void fn_80109078(void*);
s16 fn_801237EC(Unit*);
void fn_80126D9C(Unit*, int);
void fn_80128E14(Unit*, int);
void fn_801283F8(Unit*);
void fn_80060580(void*, u8);
void fn_802512C4(f32);
void fn_80250E38(int, f32, f32);
void fn_8025095C(f32, f32);
void fn_80250A08(f32, f32);


void fn_80046F80(void);

void fn_80046FE4(Act* q, void* proc, int n);

struct Yell {
    u8 pad[0x30];
    void* a;
    void* b;
    u8* base;
    int n;
};

#if !TARGET_PC
void fn_80047AA8(u8* p);
void fn_80047AD8(u8* p);
int fn_800474C8(void* p);
int fn_8004763C(int p);
void fn_80049558(void);
int fn_80049618(int p);
/* The strings of an initialiser are objects of their own, not part of the unit's pool. */
#pragma push
#pragma pool_strings off
/* Action 16: the unit uses a staff */
void* lbl_8037AE90[] = {
    (void*)0x2003, (void*)"E_RodSeq",
    (void*)0x200F, (void*)fn_80047AA8, /* the effect of the staff */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80049558, /* the units take over the result */
    (void*)0x2012, (void*)fn_80049618, /* class change */
    (void*)0x2012, (void*)fn_8004763C, /* message MNT_WL, a weapon level went up */
    (void*)0x2012, (void*)fn_800474C8, /* message MNT_BROKEN */
    (void*)0x200F, (void*)fn_80047AD8, /* the closing function of the staff */
    0,
};
#pragma pop

/* The strings of yellPath: the path of a file of the current language, with and without a folder, and its prefix if
   there is none (l < 0). Units that build such a path with the prefix table lbl_8037AB10 use lbl_804CA0C0 as well. */
#pragma push
#pragma explicit_zero_data on /* keeps the "" in .sdata */
char lbl_804CA0B0[] = "%s/%s%s";
char lbl_804CA0B8[] = "%s%s";
char lbl_804CA0C0[] = "";
#pragma pop
#endif

static inline u8* cellY(Yell* p, s8 row) { int rr = row * 0xc; u8* r = p->base + rr * (p->n + 1); return r; }
static inline void yellPath(Yell* p, Unit* u, char* out) {
    char* c;
    s8 r = fn_8012E9B4(u, u);
    strcpy(lbl_803CA9A0, *(char**)(cellY(p, r) + 8));
    c = fn_80291314(lbl_803CA9A0, 0x2f);
    if (c == 0) c = fn_80291314(lbl_803CA9A0, 0x5c);
    if (c == 0) {
        s8 l = fn_8024BC94()[0x1bc8];
        fn_80290D04(out, 0x7f, lbl_804CA0B8, l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0, lbl_803CA9A0);
    } else {
        s8 l;
        *c++ = 0;
        l = fn_8024BC94()[0x1bc8];
        fn_80290D04(out, 0x7f, lbl_804CA0B0, lbl_803CA9A0, l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0, c);
    }
    out[0x7f] = 0;
}



void fn_80047B18(Yell* p) {
    char buf[0x80];
    int* d;
    p->a = 0;
    p->b = 0;
    d = fn_80077064("CONVERSATION_MINI_YELL_DATA");
    p->base = (u8*)d;
    p->n = *d;
    p->base = (u8*)(d + 1);
    yellPath(p, lbl_803CA870.unit, buf);
    fn_8023F1A0(buf, 0x80);
    yellPath(p, lbl_803CA870.unit2, buf);
    fn_8023F1A0(buf, 0x80);
    fn_80250D64(6, 0.5f, 500.0f);
}

}
