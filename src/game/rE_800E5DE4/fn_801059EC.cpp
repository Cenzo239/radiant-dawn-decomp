/* fn_801059EC: static initialiser of the item/save unit that starts at
   fn_80105B04 (rP_80105B04). Round 21, exact (needs fn_801059EC.symbols.json:
   "...bss.0" = lbl_803E8FF0). Hand-written; the original is the compiler's
   __sinit for roughly

       FixedArray<Item, 16> sObj;               // lbl_803E9000, destructor fn_80105B04
       Something sObj2;                         // lbl_803E9288, constructor zeroes its six s16
       Item sPool[300];                         // lbl_803E92A0, Item ctor fn_80111B34, dtor
                                                // fn_80111C24, array destructor fn_80105B6C
       Span all   = { 300, sPool };             // lbl_804CB750
       Span a     = { 100, sPool };             // lbl_804CB758
       Span b     = { 100, sPool + 100 };       // lbl_804CB760
       Span c     = { 100, sPool + 200 };       // lbl_804CB768
       Span bc    = { 200, sPool + 100 };       // lbl_804CB770

   Port caveats: sChainA/sChainB are the compiler's destructor-chain records
   (use real static objects instead); the local `ca` only fixes the order of
   the pooled statics; __register_global_object is called with object 0 for
   the second record exactly as the original does. */
#include "game/rE_800E5DE4/types.h"

struct Item { u8 b[0x28]; };
struct Arr16 { int n; Item* p; Item a[16]; };
struct Span { int n; Item* p; };

extern "C" {
void fn_8028BFD8(void*, void*, void*, u32, u32);   /* __construct_array */
void __register_global_object(void* o, void* dtor, void* chain);
void* memset(void*, int, u32);
void fn_80111B34(void*);
void fn_80111C24(void*, int);
void fn_80105B04(void*, int);
void fn_80105B6C(void*, int);

/* The slot tables: parts of the 300 slots of sPool. The code of the tables is in fn_80105154.c and fn_80103638.c (SlotTbl
   there); lbl_803856A0 gives the table of a side by its number. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Span lbl_804CB750;
extern Span lbl_804CB758;
extern Span lbl_804CB760;
extern Span lbl_804CB768;
extern Span lbl_804CB770;
#else
Span lbl_804CB750; /* number 5: all the slots */
Span lbl_804CB758; /* 1: slots 0 to 99 */
Span lbl_804CB760; /* 2: 100 to 199 */
Span lbl_804CB768; /* 3: 200 to 299 */
Span lbl_804CB770; /* 4: 100 to 299, those of 2 and 3 */
#endif

/* The .bss block at lbl_803E8FF0, in the original's order. The objects other units reach are
   globals under their symbols.txt labels, so that this unit defines them; only this function
   uses the chain records. MWCC pools globals and statics of one section alike. */
static u32 sChainA[4];      /* +0x000 */
Arr16 lbl_803E9000;         /* +0x010 sObj */
s16 lbl_803E9288[6];        /* +0x298 sObj2 */
static u32 sChainB[3];      /* +0x2a4 */
Item lbl_803E92A0[300];     /* +0x2b0 sPool */

void fn_801059EC(void) {
    void* ca = sChainA;
    lbl_803E9000.n = 0x10;
    lbl_803E9000.p = lbl_803E9000.a;
    fn_8028BFD8(lbl_803E9000.a, fn_80111B34, fn_80111C24, 0x28, 0x10);
    __register_global_object(&lbl_803E9000, fn_80105B04, ca);
    memset(lbl_803E9288, 0, 0xc);
    fn_8028BFD8(lbl_803E92A0, fn_80111B34, fn_80111C24, 0x28, 300);
    __register_global_object(0, fn_80105B6C, sChainB);
    lbl_804CB750.n = 300;
    lbl_804CB750.p = lbl_803E92A0;
    lbl_804CB758.n = 100;
    lbl_804CB758.p = lbl_803E92A0;
    lbl_804CB760.n = 100;
    lbl_804CB760.p = lbl_803E92A0 + 100;
    lbl_804CB768.n = 100;
    lbl_804CB768.p = lbl_803E92A0 + 200;
    lbl_804CB770.n = 200;
    lbl_804CB770.p = lbl_803E92A0 + 100;
}
}
