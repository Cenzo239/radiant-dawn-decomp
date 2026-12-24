#include "game/rB_8002E1C4/types.h"

/* Popup notice: a line of text that slides in from below, up to four at a time (process lbl_803794D0). */
struct Notice {
    u8 pad[0x30];
    f32 x30;
    f32 x34;
    s16 x38;
    s8 alpha;
    u8 pad3b[2];
    s8 slot;
    char text[0x30];
    u8 pad6e;
};
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_804CB184[4];
#else
u8 lbl_804CB184[4]; /* 1: the place on the screen with that number (Notice.slot) is taken */
#endif

#if TARGET_PC
FE10_PROTO Notice* fn_80081050(void* cls, p32arg);
#else
Notice* fn_80081050(void* cls, int k);
#endif
const char* fn_800D0864(const char* key);
char* fn_802910CC(char* d, const char* s, int n);
int fn_800CA3DC(const char* s, int n, f32 a);
void fn_80081A90(Notice* n);

void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(void* t, int a);
void fn_8007E4E4(f32 x, f32 y, f32 z, f32 w);
void fn_8007E720(f32 a);
void fn_80072EE0(int a, int b, int c);
f32 fn_8017F68C(int k, f32 a, f32 b, f32 t, f32 d);
void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, int c, int d, int e, const char* fmt, ...);
u32 fn_800C7FE8(void);

void fn_80039060(Notice* n) {
    f32 x = fn_8017F68C(6, n->x30, n->x34, n->alpha, (16.0f));
    fn_8007E154();
    fn_8007E4E4((24.0f), x, (0.0f), (1.0f));
    fn_8007E164();
    fn_80072EE0(0, 0, n->x38);
    fn_8007E154();
    fn_8007E174(0, 0x13);
    fn_8007E720((-1.0f));
    fn_8007E164();
    fn_800CB3A8((1.0f), (0.0f), 0x30, 0xe, 1, 1, 0, n->text);
    {
    u32 k = fn_800C7FE8();
    if ((k & 0xc) && (k & 2)) fn_80081A90(n);
    }
}

#if TARGET_PC
extern void* lbl_803794D0[];
#else
void fn_80039160(Notice* n);
void fn_80039178(Notice* n);
void fn_80039194(Notice* n);
void fn_800391B0(Notice* n);

#pragma push
#pragma pool_strings off
#pragma readonly_strings on /* 8 bytes: the name is in .sdata2, between the literals of fn_80039060 and fn_800391E0 */
/* Process of a notice, started by fn_800391E0. The command words are explained above lbl_803789A0 in
   rA_800068A0/fn_80023360.cpp; 0x101B sets how many frames the 0x100B after it waits. */
void* lbl_803794D0[] = {
    (void*)0x2003, (void*)"E_Popup",
    (void*)0x2004, (void*)fn_80039160, /* gives its place back */
    (void*)0x2005, (void*)fn_80039060, /* draws */
    (void*)0x200F, (void*)fn_80039178, /* slides in */
    (void*)0x201A, (void*)fn_800391B0,
    (void*)0x0078101B,                 /* stays for two seconds */
    (void*)0x100B,
    (void*)0x200F, (void*)fn_80039194, /* slides out */
    (void*)0x201A, (void*)fn_800391B0,
    0,
};
#pragma pop
#endif

void fn_800391E0(const char* key) {
    Notice* n = (Notice*)fn_80081050(lbl_803794D0, 3);
    fn_802910CC(n->text, fn_800D0864(key), 0x2f);
    n->text[0x30] = 0;
    n->x38 = fn_800CA3DC(n->text, -1, (1.0f)) + 0x60;
    const f32 ys[4] = {375.0f, 325.0f, 275.0f, 225.0f};
    for (n->slot = 0; n->slot < 4; n->slot++) {
        if (lbl_804CB184[n->slot] == 0) {
            lbl_804CB184[n->slot] = 1;
            break;
        }
    }
    if (n->slot == 4) {
        fn_80081A90(n);
    } else {
        n->x30 = (448.0f);
        n->x34 = ys[n->slot];
    }
}
}
