/* fn_8023DCC0: find a loaded archive/file entry by name (hash, then string compare) in both lists.
   Needs --symbol-map fn_8023DCC0.symbols.json for the pooled file statics.
   The local entry only carries the normalised name and its hash; its constructor and destructor
   both reset every field (same body as fn_8023DC38).
   `size` is volatile like `flags` (see fn_8023DC38.cpp); fe_tu.h declares it without volatile, so
   the entry is declared again here and only the unit's variables come from the header. Field names
   are guesses. */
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

    FileEntry() { init(); }
    ~FileEntry() { init(); }
    void init() {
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
};

extern "C" {
FileEntry* fn_802BC2A4(void*, FileEntry*);           /* nw4r::ut::List_GetNext */
void fn_8023B5B0(FileEntry*, const char*);           /* set the normalised name and its hash */
int fn_80291188(const char*, const char*);           /* strcmp */

FileEntry* fn_8023DCC0(const char* name) {
    FileEntry* found = NULL;
    FileEntry key;

    fn_8023B5B0(&key, name);
    VO0N* lock = (VO0N*)sLock;
    lock->v08();
    for (FileEntry* e = fn_802BC2A4(sA, NULL); e != NULL; e = fn_802BC2A4(sA, e)) {
        if (key.hash == e->hash && fn_80291188(key.name, e->name) == 0) {
            found = e;
            goto done;
        }
    }
    for (FileEntry* e = fn_802BC2A4(sB, NULL); e != NULL; e = fn_802BC2A4(sB, e)) {
        if (key.hash == e->hash && fn_80291188(key.name, e->name) == 0) {
            found = e;
            goto done;
        }
    }
done:
    lock->v10();
    return found;
}
}
