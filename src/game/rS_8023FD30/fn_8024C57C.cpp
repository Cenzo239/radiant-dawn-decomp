/* fn_8024C57C: static initialiser (__sinit) of the save-worker file (0x80242920..0x8024CCF8).
   Exact; check with --symbol-map fn_8024C57C.symbols.json ("...bss.0" = lbl_80427810).

   It constructs the file's two big statics and registers their destructors:
     sSysData     lbl_80427820  system block FE10ASYS (docs/formats/save.md, section 3)
     sSlotHeader  lbl_80429400  slot header FE10ADAT (section 4.1)
   Both constructors end in the object's own Clear().

   Hand-written stand-in for two global C++ objects. A constructor can't be called on a file
   static from a function with another name, so here each constructor is an inline function that
   stores its own vtable, and the destructor-chain records are declared by hand. The same classes
   with virtual functions, constructors and plain `static SysData sSysData;` definitions compile
   to the same code under the name __sinit. Port: use the real global objects.

   What shaped the code:
   - BitSet's constructor stores only the vtable. The object at +0x18B0 clears itself in its
     constructor and SysData clears everything again at the end, so the first set of zeroes
     shows for that part only.
   - The constructor loop of the array member is a do-while that reads its bound through the
     object every time (`r < p->records + 30`). A local for the end address keeps a register.
   - The named functor in ClearSysData and the two Init levels of SysExtra are here only for the
     stack slots of the temporaries (the original is probably for_each(first, last,
     mem_fun_ref(&ClearRecord::Clear)) and a plain Clear()). */
#include "game/rS_8023FD30/savejob.h"

extern "C" {
extern const u8 lbl_8037F7E0[];              /* vtable of BitSet<128>, kept in another file */
void fn_8024CC5C(void*, void*);              /* BitSet<64>: save, load */
void fn_8024CC70(void*, void*);
void fn_8024CC84(void*, void*);              /* BitSet<32>: save, load */
void fn_8024CC98(void*, void*);
void fn_801E74CC(void);                      /* registers the named flags */
u8 fn_80244D88(void);                        /* returns 1 */
void fn_801095FC(void* options);             /* constructor of the options block */
void fn_8017F44C(void* dst, s32 c, u32 size); /* memset */
void fn_8024CCB8(void* p, int del);          /* destructors */
void fn_8019FAC8(void* p, int del);
void __register_global_object(void* obj, void (*dtor)(void*, int), void* record);
}

/* The vtables of BitSet<32> and BitSet<64>, and the constant behind the functor of ClearSysData.
   The vtables are weak like any vtable of a template class: the compiler then addresses them one
   by one instead of pooling them with the file's own data. The constant has a name because
   tools/build/place.py takes weak data for a copy that lives in another object unless it lies
   between two named objects or touches one. */
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const void* lbl_80391150[4];
extern const void* lbl_80391160[4];
extern void (ClearRecord::*lbl_80391170)();
#else
__declspec(weak) const void* lbl_80391150[4] = {0, 0, (void*)fn_8024CC84, (void*)fn_8024CC98};
__declspec(weak) const void* lbl_80391160[4] = {0, 0, (void*)fn_8024CC5C, (void*)fn_8024CC70};
void (ClearRecord::*lbl_80391170)() = &ClearRecord::Clear;
#endif
}

/* SysData::Clear(), out of line at fn_80244D90 */
static inline void ClearSysData(SysData* s) {
    s->ClearStart();
    s->extra.Clear();
    fn_801E74CC();
    ClearRecordFn clear(lbl_80391170);
    ForEach(s->records, s->records + 30, clear);
    s->x1BC8 = fn_80244D88();
    s->lastSlot = -1;
}

/* The constructors. */
static inline void Construct(BitSet<32>* p) { p->vt = lbl_80391150; }
static inline void Construct(BitSet<64>* p) { p->vt = lbl_80391160; }
static inline void Construct(BitSet<128>* p) { p->vt = lbl_8037F7E0; }
static inline void Construct(ClearRecord* p) { p->difficulty = -1; }

static inline void Init2(SysExtra* p) { p->Clear(); }
static inline void Init(SysExtra* p) { Init2(p); }
static inline void Construct(SysExtra* p) {
    Construct(&p->x00);
    Construct(&p->x14);
    Construct(&p->x20);
    Construct(&p->x2C);
    Init(p);
}

static inline void Construct(SysData* p) {
    Construct(&p->x1C);
    Construct(&p->x28);
    Construct(&p->x189C);
    Construct(&p->extra);
    ClearRecord* r = p->records;
    do {
        Construct(r);
        r++;
    } while (r < p->records + 30);
    ClearSysData(p);
}

static inline void Construct(SlotHeader* p) {
    Construct(&p->x3C);
    fn_801095FC(p->options);
    p->ClearStart();
    fn_8017F44C(p->transfer, -1, 0x1000);
}

extern "C" void fn_8024C57C(void) {
    Construct(&sSysData);
    __register_global_object(&sSysData, fn_8024CCB8, &sSysDataRecord);
    Construct(&sSlotHeader);
    __register_global_object(&sSlotHeader, fn_8019FAC8, &sSlotHeaderRecord);
}
