/* fn_8023DC38: destructor of an archive/file entry, the only function of its vtable (lbl_80390C58):
   resets every field and deletes the entry when asked to.
   `size` is volatile like `flags`: the compiler keeps the two volatile stores in order, which puts
   the `flags` store at the front of the block. fe_tu.h declares `size` without volatile, so the
   entry is declared again here. Field names are guesses. */
#include "game/rI_801DD7D4/fe_tu.h"

struct FileEntry {
    void* vt;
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
    u32 data;
    volatile u32 size;     /* 0x64 */
    u32 pos;
    u8 fileInfo[0x3C];     /* 0x6C, DVDFileInfo */

    void init();
};

extern "C" {
void fn_80079210(void*);   /* operator delete */
}

inline void FileEntry::init() {
    vt = lbl_80390C58;
    name[0] = 0;
    heap = -1;
    hash = 0;
    flags = 0;
    refCount = 0;
    prio = 2;
    parent = NULL;
    data = 0;
    size = 0;
    pos = 0;
    prev = NULL;
    next = NULL;
}

extern "C" FileEntry* fn_8023DC38(FileEntry* e, int del) {
    if (e != NULL) {
        e->init();
        if (del > 0) {
            fn_80079210(e);
        }
    }
    return e;
}
