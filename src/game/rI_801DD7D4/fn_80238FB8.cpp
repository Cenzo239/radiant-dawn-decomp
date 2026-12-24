/* fn_80238FB8: loader thread of the archive/file entry manager (proposed: loaderThread). Takes a message,
   handles it unless its entry has been given back, and returns the message to the free queue.
   Kinds, with the function that posts them: 0 = entry read from the disc (fn_8023BB70), handled by
   fn_802384F0; 1 = its copy of `source` has arrived (fn_8023BE08); 2 = the copy that replaces the old
   data of `source` has arrived (fn_8023BE80); 3 = decompression is done (fn_8023BEF8).
   Names are guesses.

   What decides the code (fn_802384F0.cpp is built the same way):
   - `#pragma ipa file` (the -ipa file option), in fe_tu.h. Inlined bodies have had their own calls
     inlined already, which sets the register order: one inline per kind of message, and decRef()
     written out level by level. Don't write decRef() as a recursive member template: the compiler
     doesn't finish.
   - `size` is volatile like `flags` (see fn_8023DC38.cpp) and is read through a getter. fe_tu.h declares
     it without volatile, so the entry is declared again here and only the unit's variables come from
     the header.
   - Kind 3 masks the value of the assignment to `flags` straight into a local. That leaves the new flags
     in r0 and the test in r4; with the flags in a local too, or with the test in the `if`, they swap. */
#include "game/rI_801DD7D4/fe_tu.h"

struct FileEntry;
extern "C" {
extern s8 lbl_804CAA9C;     /* current heap */
extern void* lbl_804CBF90;  /* MEM2 expanded heap */
void fn_802384F0(FileEntry*, s32);
int fn_80238EE8(FileEntry*);
void fn_8023BEF8(void*, void*);
u32 fn_8017F658(void*);
void fn_8017FBCC(void*, void*, void (*)(void*, void*), void*);
u32 strlen(const char*);
u32 fn_80079088(int);
void* fn_80078D28(int, u32, const char*, u32);
void fn_80078E24(void*);
void fn_8007914C(void);
void fn_8023DE84(void);
void fn_8023E264(int, int);
void fn_8023E8EC(int, int);
u32 fn_8030E4C0(void*, int);
void* fn_8030E344(void*, u32, int);
void fn_8030E3F4(void*, void*);
void fn_8023B6C4(FileEntry*);
void DCFlushRange(void*, u32);
}

/* kind of entry to throw out next: 0x2000, 0, 0x1000, then nothing left (-1) */
static inline int nextMode(int mode) {
    int next = -1;
    switch (mode) {
    case 0x2000: next = 0; break;
    case 0: next = 0x1000; break;
    case 0x1000: next = -1; break;
    }
    return next;
}
static inline void makeRoom1(int heap, u32 size) {
    if (fn_80079088(heap) < size) {
        int mode = 0x2000;
        while (mode != -1 && fn_80079088(heap) < size) {
            fn_8023E264(heap, mode);
            mode = nextMode(mode);
        }
    }
}
static inline void makeRoom2(int heap, u32 size) {
    if (fn_8030E4C0(lbl_804CBF90, 0x20) < size) {
        int mode = 0x2000;
        while (mode != -1 && fn_8030E4C0(lbl_804CBF90, 0x20) < size) {
            fn_8023E8EC(heap, mode);
            if (fn_8030E4C0(lbl_804CBF90, 0x20) < size) {
                fn_8023E8EC(-1, mode);
            }
            mode = nextMode(mode);
        }
    }
}
static inline void* alloc1(u32 size, const char* tag) {
    int heap = lbl_804CAA9C;
    makeRoom1(heap, size);
    return fn_80078D28(heap, size, tag, size);
}
static inline void* alloc2(u32 size, const char* tag) {
    int heap = lbl_804CAA9C;
    makeRoom2(heap, size);
    return fn_8030E344(lbl_804CBF90, size, 0x20);
}
static inline void outOfMemory() {
    fn_8007914C();
    fn_8023DE84();
}
static inline int isMem2(u32 p) { return (p & 0xF0000000) == 0x90000000; }

struct FileEntry {
    void* vt;              /* 0x00 */
    FileEntry* prev;       /* 0x04, nw4r list link */
    FileEntry* next;
    char name[0x3F];       /* 0x0C */
    s8 heap;               /* 0x4B */
    u32 hash;
    volatile u32 flags;    /* 0x50 */
    u16 refCount;
    s8 prio;               /* 0x56 */
    u8 p57;
    u32 time;
    FileEntry* parent;     /* 0x5C */
    u32 data;             /* 0x60 */
    volatile u32 size;     /* 0x64 */
    u32 pos;
    u8 fileInfo[0x2C];     /* 0x6C, DVDFileInfo; its userData is the entry this one is made from */
    FileEntry* source;     /* 0x98 */
    u8 fileInfo30[0xC];

    u32 getData() const { return data; }
    u32 getSize() const { return size; }

    int hasFlag(int m) const { return flags & m; }
    FileEntry* getParent() const { return parent; }
    int decRef4() { if (hasFlag(0x10000000) != 0) fn_80238EE8(getParent()); return --refCount; }
    int decRef3() { if (hasFlag(0x10000000) != 0) getParent()->decRef4(); return --refCount; }
    int decRef2() { if (hasFlag(0x10000000) != 0) getParent()->decRef3(); return --refCount; }
    int decRef1() { if (hasFlag(0x10000000) != 0) getParent()->decRef2(); return --refCount; }
    int decRef() { if (hasFlag(0x10000000) != 0) getParent()->decRef1(); return --refCount; }
    void allocBuf1(u32 sz) {
        int n = strlen(name) - 0xF;
        const char* tag = name + n;
        if (flags & 0x10) {
            u32* p = (u32*)alloc1(sz + 4, tag);
            if (p == NULL) outOfMemory();
            data = (u32)p;
            size = sz;
            ((u32*)((u32)p + 0x40000000))[sz] = 0;
        } else {
            void* p = alloc1(sz, tag);
            if (p == NULL) outOfMemory();
            data = (u32)p;
            size = sz;
        }
    }
    void allocBuf2(u32 sz) {
        int n = strlen(name) - 0xF;
        const char* tag = name + n;
        if (flags & 0x10) {
            u32* p = (u32*)alloc2(sz + 4, tag);
            if (p == NULL) outOfMemory();
            data = (u32)p;
            size = sz;
            ((u32*)((u32)p + 0x40000000))[sz] = 0;
        } else {
            void* p = alloc2(sz, tag);
            if (p == NULL) outOfMemory();
            data = (u32)p;
            size = sz;
        }
    }
    /* unpack `data` into a buffer of its own; fn_8023BEF8 is called when it is done */
    void decompress() {
        u32 packed = getData();
        pos = 0;
        flags |= 2;
        if (!isMem2(getData())) {
            allocBuf1(fn_8017F658((void*)packed));
        } else {
            allocBuf2(fn_8017F658((void*)packed));
        }
        fn_8017FBCC((void*)packed, (void*)data, fn_8023BEF8, this);
    }
    void free1(u32 p) {
        if (p == 0) p = data;
        fn_80078E24((void*)p);
    }
    void free2(u32 p) {
        if (p == 0) p = data;
        fn_8030E3F4(lbl_804CBF90, (void*)p);
    }
    void freeData(u32 p) {
        if (p == 0) p = data;
        if (!isMem2(p)) free1(p);
        else free2(p);
    }
    void flush() { DCFlushRange((void*)getData(), getSize()); }
};
struct LoadMsg { s8 kind; u8 p1[3]; FileEntry* entry; u32 arg; };

extern "C" {
#pragma push
#pragma use_lmw_stmw on
/* kind 1: the copy of `source` has arrived */
static inline void onCopied(FileEntry* e) {
    e->source->decRef();
    if ((e->flags & 0x04000000) && !(e->flags & 0x00100000)) {
        e->decompress();
    } else {
        if (e->flags & 0x08000000) fn_8023B6C4(e);
        e->flush();
        e->flags |= 0x200020;
    }
}
/* kind 2: the copy that replaces `source`'s old data has arrived */
static inline void onMoved(FileEntry* e, u32 old) {
    FileEntry* s = e->source;
    s->decRef();
    if (s->flags & 0x04000000) {
        if (s->flags & 0x00200000) s->freeData(old);
    } else {
        s->flush();
        s->flags |= 0x200000;
    }
    s->flags &= ~4;
    e->flags = (e->flags & ~4) | 0xA80000;
}
/* kind 3: decompress() is done, `packed` is the old data */
static inline void onDecompressed(FileEntry* e, u32 packed) {
    u32 keep = (e->flags = (e->flags & ~2) | 0x100000) & 4;
    if (!keep) e->freeData(packed);
    if (e->flags & 0x08000000) fn_8023B6C4(e);
    e->flush();
    e->flags |= 0x200000;
}
void fn_80238FB8(void*) {
    for (;;) {
        LoadMsg* msg = NULL;
        FileEntry* e;
        fn_8031D34C(sQ1, &msg, 1);
        e = msg->entry;
        if (e->name[0] != 0) {
            switch (msg->kind) {
            case 0: fn_802384F0(e, (s32)msg->arg); break;
            case 1: onCopied(e); break;
            case 2: onMoved(e, msg->arg); break;
            case 3: onDecompressed(e, msg->arg); break;
            }
        }
        fn_8031D284(sQ2, msg, 1);
    }
}
#pragma pop
}
