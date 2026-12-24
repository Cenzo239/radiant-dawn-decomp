/* fn_8023BB70: DVDReadAsyncPrio callback of the archive/file entry manager. Reads the rest of the
   file in chunks of at most lbl_804CAA98 bytes and posts a "loaded" message to the loader thread
   when everything has arrived. After a read error other than a fatal one it retries from the
   current position.
   `size` is volatile like `flags` (see fn_8023DC38.cpp) and is read through a getter: that keeps its
   load ahead of the one of `pos` in `size - pos`. fe_tu.h declares it without volatile, so the entry
   is declared again here and only the unit's variables come from the header.
   lbl_804CAAA0 and lbl_804CAAA4 are the compiler's objects for the two literal 1s bound to max()'s
   reference parameter. Names are guesses. */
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

    u32 getSize() const { return size; }
};
struct DVDFileInfo { u8 p0[0x2C]; void* userData; u8 p30[0xC]; };
struct LoadMsg { u8 kind; u8 p1[3]; FileEntry* entry; s32 result; };
typedef void (*DVDCallback)(s32, DVDFileInfo*);

extern "C" {
int fn_802F6BA8(DVDFileInfo*, void*, s32, s32, DVDCallback, s32); /* DVDReadAsyncPrio */
s32 fn_802F6DC0(DVDFileInfo*);                                    /* DVDGetTransferredSize */
int fn_802F69C4(DVDFileInfo*);                                    /* DVDClose */
extern u32 lbl_804CAA98;                                          /* largest read, 0x10000 */
}

static inline u32 getMaxRead() { return lbl_804CAA98; }
template <class T> inline const T& min(const T& a, const T& b) { return b < a ? b : a; }
template <class T> inline const T& max(const T& a, const T& b) { return a < b ? b : a; }
#define ROUND_UP_32(x) (((x) + 0x1F) & ~0x1F)

static inline void postLoaded(FileEntry* e, s32 result) {
    LoadMsg* msg;

    fn_8031D34C(sQ2, &msg, 1);
    msg->kind = 0;
    msg->entry = e;
    msg->result = result;
    fn_8031D284(sQ1, msg, 1);
}

extern "C" void fn_8023BB70(s32 result, DVDFileInfo* fi) {
    FileEntry* e = (FileEntry*)fi->userData;

    if (result == -3) { /* DVD_RESULT_CANCELED */
        e->flags |= 0x10000;
    } else if (result < 0) {
        e->flags |= 0x20000;
        if (result != -1) { /* DVD_RESULT_FATAL_ERROR */
            u32 len = ROUND_UP_32(e->getSize() - e->pos);
            if (e->flags & 0x800) {
                len = ROUND_UP_32(min(len, getMaxRead()));
            }
            void* dst = (void*)(e->data + e->pos);
            fn_802F6BA8(fi, dst, len, e->pos, fn_8023BB70, max(1, e->prio - 1));
        }
        return;
    } else {
        e->pos += fn_802F6DC0(fi);
        if (e->pos < e->getSize()) {
            u32 len = ROUND_UP_32(min(e->getSize() - e->pos, getMaxRead()));
            void* dst = (void*)(e->data + e->pos);
            fn_802F6BA8(fi, dst, len, e->pos, fn_8023BB70, max(1, e->prio - 1));
            return;
        }
        postLoaded(e, result);
    }
    fn_802F69C4(fi);
}
