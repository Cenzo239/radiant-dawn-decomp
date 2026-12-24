/* fn_80047DCC: load the two battle-yell sound files of the acting pair (names guessed; exact with
   --symbol-map fn_80047DCC.symbols.json: ...bss.0 = lbl_803CA870).
   The command state is three objects of this translation unit, not one 0x130-byte struct: the original
   reaches the record and the two path buffers from the pooled .bss base and never folds their offsets.
   They are defined here. rT_80026898/types.h declares the label as the whole struct, for the files that
   only read it, so this file does without that header. */
#if TARGET_PC /* the port takes the data objects from the dtk split: one struct there */
#include "game/rT_80026898/types.h"
#define sBuf30 lbl_803CA870.buf30
#define sBufB0 lbl_803CA870.bufB0
#else
typedef unsigned char u8;
typedef signed char s8;
struct Unit;
#endif
#pragma use_lmw_stmw on
extern "C" {
#if TARGET_PC
extern char lbl_803CA9A0[];
#endif
extern char lbl_804CA0B0[8];
extern char lbl_804CA0B8[5];
extern char lbl_804CA0C0[1];
extern char* lbl_8037AB10[];
char* strcpy(char*, const char*);
int fn_8012E9B4(Unit*, Unit*);
char* fn_80291314(const char*, int);
u8* fn_8024BC94(void);
int fn_80290D04(char*, int, const char*, ...);
int fn_8023F880(char*);
void* fn_80075FB4(const char*, int);
void fn_80083B78(void*);

#if !TARGET_PC
struct CmdHead {
    Unit* unit;
    Unit* unit2;
    u8 pad8[0x28];
};
CmdHead lbl_803CA870;
static char sBuf30[0x80];
static char sBufB0[0x80];
/* The file name yellName splits. Weak: the original reaches it by name, not from the pooled base of the three
   objects above, as it does with a static of an inline function. */
__declspec(weak) char lbl_803CA9A0[0x80];
#endif

struct Yell {
    u8 pad[0x30];
    void* a;
    void* b;
    u8* base;
    int n;
};

static inline u8* cellY(Yell* p, s8 row) { int rr = row * 0xc; u8* r = p->base + rr * (p->n + 1); return r; }
static inline void yellName(Yell* p, Unit* u, char* out) {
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
}
static inline void yellPath(Yell* p, Unit* u, char* out) { yellName(p, u, out); out[0x7f] = 0; }

void fn_80047DCC(Yell* p) {
    yellPath(p, lbl_803CA870.unit, sBuf30);
    char* a = sBuf30;
    yellPath(p, lbl_803CA870.unit2, sBufB0);
    char* b = sBufB0;
    if (!fn_8023F880(a) || !fn_8023F880(b)) return;
    p->a = fn_80075FB4(a, 0x80);
    p->b = fn_80075FB4(b, 0x80);
    fn_80083B78(p);
}
}
