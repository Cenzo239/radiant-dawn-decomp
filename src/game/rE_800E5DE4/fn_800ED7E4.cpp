#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct BSeq { u8 pad[2]; s16 kind; } BSeq;
typedef struct BtlProc {
    u8 pad[0x30];
    BSeq* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
    void* v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
} BtlProc;

extern "C" {
extern BOOL fn_801CFCE0(BSeq*);
extern BOOL fn_801CFC0C(BSeq*);
extern void fn_800EBB74(BtlProc*);
extern void fn_800EB988(BtlProc*);
extern void fn_800EBE80(BtlProc*);
extern void fn_800EFEB8(Handle*, int, BtlProc*);
extern Vec fn_800D5C44(Handle*);
extern void fn_800EE61C(const Vec&, int, BtlProc*);
extern void* fn_80103234(void*, int, int, void*);

static inline void* HandleActorX(Handle* h) { return h->obj ? h->obj->actor : 0; }
static inline void Pop(const Vec& v, int n, BtlProc* p) {
    Vec w = v;
    fn_800EE61C(w, n, p);
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern void fn_800D6C28(BtlProc*);
extern void fn_800D6C38();
extern BOOL fn_800E44CC();
extern void fn_800E4548(BtlProc*);
extern void fn_800EC0C8(BtlProc*);
extern void fn_800EC204(BtlProc*);
extern void fn_800EC294(BtlProc*);
extern void fn_800EC2A8(BtlProc*);
extern void fn_800EC320(BtlProc*);
extern void fn_800EC358(BtlProc*);
extern void fn_800EC3C8(BtlProc*);
extern void fn_800EC460(BtlProc*);
extern BOOL fn_800EC46C(BtlProc*);
extern void fn_800EC5A8(BtlProc*);
extern void fn_800ECCCC(BtlProc*);
extern void fn_800ED100(BtlProc*);
extern BOOL fn_800ED24C(BtlProc*);
extern BOOL fn_800ED4AC(BtlProc*);
extern void fn_800ED6A0(BtlProc*);
extern void fn_800ED6F4(BtlProc*);
extern void fn_800ED6FC(BtlProc*);
extern void fn_800ED720(BtlProc*);
extern void fn_800ED744(BtlProc*);
extern void fn_800ED7E4(BtlProc*);
extern void fn_800ED8F8();
extern void fn_800ED908();
extern void fn_800ED918(BtlProc*);
extern void fn_800EDA80(BtlProc*);
extern void fn_800EDA94(BtlProc*);
extern void fn_800EDAA8(BtlProc*);
extern void fn_800EDAB4(BtlProc*);
extern BOOL fn_800EFC04();
extern BOOL fn_800EFFE8();
extern BOOL fn_80104F18();
extern void fn_801774DC(void*, int);

/* Class table of the battle sequence process: command words, some followed by an argument. Its factory is
 * fn_800EDB70 (fn_800EDB70.c feeds two more link units, so the table cannot be defined there). The class name is
 * not in the string pool: it stands alone in .rodata (lbl_80367294), after fn_800ECE7C's vector initialiser. */
// Original address: 0x80384B90.
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_80384B90[] = {
    (void*)0x2003, (void*)"E_OnBtSeq",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800E4548,
    (void*)0x200F, (void*)fn_800ED918,
    (void*)0x2004, (void*)fn_800EDAB4,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_800D6C28,
    (void*)0x200F, (void*)fn_800EDA80,
    (void*)0x200F, (void*)fn_800EC0C8,
    (void*)0x200F, (void*)fn_800EC204,
    (void*)0x200F, (void*)fn_800EC460,
    (void*)0x2014, (void*)fn_800EC46C,
    (void*)0x1001,
    (void*)0x2014, (void*)fn_800EFFE8,
    (void*)0x2014, (void*)fn_80104F18,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_800EC2A8,
    (void*)0x1110,
    (void*)0x11001,
    (void*)0x200F, (void*)fn_800EC320,
    (void*)0x200F, (void*)fn_800EC460,
    (void*)0x2014, (void*)fn_800EC46C,
    (void*)0x200F, (void*)fn_800EC358,
    (void*)0x41001,
    (void*)0x200F, (void*)fn_800EC5A8,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_800ECCCC,
    (void*)0x2014, (void*)fn_800ED4AC,
    (void*)0x200F, (void*)fn_800EC3C8,
    (void*)0x71001,
    (void*)0x200F, (void*)fn_800ED6A0,
    (void*)0x2014, (void*)fn_800EFFE8,
    (void*)0x100C,
    (void*)0x21001,
    (void*)0x200F, (void*)fn_800ED6F4,
    (void*)0x200F, (void*)fn_800EC5A8,
    (void*)0x200F, (void*)fn_800ED8F8,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_800ECCCC,
    (void*)0x200F, (void*)fn_800ED6FC,
    (void*)0x2014, (void*)fn_800ED4AC,
    (void*)0x2014, (void*)fn_800E44CC,
    (void*)0x200F, (void*)fn_800ED720,
    (void*)0x200F, (void*)fn_800ED908,
    (void*)0x200F, (void*)fn_800EC3C8,
    (void*)0x31001,
    (void*)0x200F, (void*)fn_800ED6F4,
    (void*)0x200F, (void*)fn_800EC5A8,
    (void*)0x200F, (void*)fn_800ED8F8,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_800ED100,
    (void*)0x2014, (void*)fn_800ED24C,
    (void*)0x2014, (void*)fn_800E44CC,
    (void*)0x200F, (void*)fn_800ED908,
    (void*)0x200F, (void*)fn_800EC3C8,
    (void*)0x51001,
    (void*)0x200F, (void*)fn_800ED6F4,
    (void*)0x200F, (void*)fn_800EC5A8,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_800ECCCC,
    (void*)0x2014, (void*)fn_800ED4AC,
    (void*)0x2014, (void*)fn_800E44CC,
    (void*)0x200F, (void*)fn_800ED720,
    (void*)0x200F, (void*)fn_800EC3C8,
    (void*)0x61001,
    (void*)0x200F, (void*)fn_800ED6F4,
    (void*)0x200F, (void*)fn_800EC5A8,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_800ECCCC,
    (void*)0x2014, (void*)fn_800ED4AC,
    (void*)0x2014, (void*)fn_800E44CC,
    (void*)0x200F, (void*)fn_800ED720,
    (void*)0x200F, (void*)fn_800EC3C8,
    (void*)0x81001,
    (void*)0x200F, (void*)fn_800ED7E4,
    (void*)0x2014, (void*)fn_800EFFE8,
    (void*)0x200F, (void*)fn_800EC3C8,
    (void*)0x91001,
    (void*)0xA2016, (void*)fn_801774DC,
    (void*)0x200F, (void*)fn_800EC294,
    (void*)0x200F, (void*)fn_800ED744,
    (void*)0x2014, (void*)fn_800EFC04,
    (void*)0x2014, (void*)fn_80104F18,
    (void*)0x2014, (void*)fn_800E44CC,
    (void*)0x200F, (void*)fn_800EDA94,
    (void*)0x200F, (void*)fn_800D6C38,
    (void*)0x200F, (void*)fn_800EDAA8,
    (void*)0x0,
    (void*)0x0
};
#pragma pop
#endif

void fn_800ED7E4(BtlProc* p) {
    switch (p->seq->kind) {
    case 0x6E:
    case 0x6F:
        if (fn_801CFCE0(p->seq)) {
            fn_800EBB74(p);
            break;
        }
        fn_800EB988(p);
        if (fn_801CFC0C(p->seq)) {
            s16 n = p->h1->unkE;
            if (n) {
                fn_800EFEB8(p->h1, n, p);
                if (p->b40 != 2) {
                    Pop(fn_800D5C44(p->h1), n, p);
                }
                fn_80103234(HandleActorX(p->h1), 1, 0x20, p);
            }
        }
        break;
    case 0x70:
        fn_800EBE80(p);
        break;
    }
}
}
