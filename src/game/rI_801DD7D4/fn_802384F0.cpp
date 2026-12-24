/* fn_802384F0: loader-thread handler for message 0, "entry read from the disc" (proposed: onRead).
   With flag 0x40 the entry is first copied into a new one (fn_8023A0BC); if that can't be started the
   new entry is released again. Then packed data (0x04000000 without 0x00100000) is decompressed into a
   buffer of its own; anything else is unpacked (archives, 0x08000000), flushed and marked loaded.
   Needs --symbol-map fn_802384F0.symbols.json for the statics' base. Names are guesses.

   What decides the code:
   - `#pragma ipa file` (the -ipa file option), in fe_tu.h. Inlined bodies have had their own calls
     inlined already, which sets the register order. It also gives fn_80238EE8 its 4 levels and its
     callers 5.
   - `size` is volatile like `flags` (see fn_8023DC38.cpp) and is read through a getter: that is why
     DCFlushRange(getData(), getSize()) loads the size first.
   - fe_tu.h declares `size` without volatile, so the entry is declared again here and only the
     unit's variables come from the header. */
#include "game/rI_801DD7D4/fe_tu.h"

struct FileEntry;
extern "C" {
extern s8 lbl_804CAA9C;     /* current heap */
extern void* lbl_804CBF90;  /* MEM2 expanded heap */
extern void* lbl_804CBF94;  /* unit heap of the entries */
FileEntry* fn_8023D9B8(void);
int fn_8023A0BC(FileEntry*, const char*, FileEntry*, u32, void (*)(int, int, int, int));
void fn_8023BE80(int, int, int, int);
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
void fn_8030EC2C(void*, FileEntry*);
void fn_802FAED4(void*);
void fn_80320978(s64);
void fn_8023B894(FileEntry*);
void fn_8023B9D8(FileEntry*);
void fn_8023B6C4(FileEntry*);
void fn_802BC238(void*, FileEntry*);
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
static inline int isMem2(u32 p) { return ((u32)p & 0xF0000000) == 0x90000000; }

struct FileEntry {
    virtual ~FileEntry();  /* 0x00 vtable */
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
    void free(u32 p) {
        if (!isMem2(p)) free1(p);
        else free2(p);
    }
    void flush() { DCFlushRange((void*)getData(), getSize()); }
    /* stop a pending read, free the data and give the entry back */
    void release() {
        fn_802FAED4(fileInfo);
        while (!(flags & 0x00230000)) {
            fn_80320978((s64)5 * ((*(u32*)0x800000F8 >> 2) / 1000));
            if (name[0] == 0) break;
        }
        if (name[0] != 0) {
            VO0N* lock;
            if (flags & 0x00200000) {
                fn_8023B894(this);
                fn_8023B9D8(this);
            }
            free(data);
            lock = (VO0N*)sLock;
            lock->v08();
            if (!isMem2(data)) {
                fn_802BC238(sA, this);
            } else {
                fn_802BC238(sB, this);
            }
            lock->v10();
            this->~FileEntry();
            fn_8030EC2C(lbl_804CBF94, this);
        }
    }
};

extern "C" {
#pragma push
#pragma use_lmw_stmw on
void fn_802384F0(FileEntry* e, s32 result) {
    if (e->flags & 0x40) {
        FileEntry* c;
        e->flags |= 4;
        c = fn_8023D9B8();
        if (c != NULL && fn_8023A0BC(c, e->name, e, 0x80484, fn_8023BE80) != 0) {
            c->heap = -1;
            if ((e->flags & 0x04000000) && !(e->flags & 0x00100000)) {
                e->decompress();
            }
            return;
        }
        e->flags &= ~4;
        if (c != NULL && !(c->flags & 0x10000000)) c->release();
    }
    if ((e->flags & 0x04000000) && !(e->flags & 0x00100000)) {
        e->decompress();
    } else {
        if (e->flags & 0x08000000) fn_8023B6C4(e);
        e->flush();
        e->flags |= 0x200000;
    }
}
#pragma pop
}
