/* fn_80105BBC: true when a valid suspend save exists whose owner is the save
   file h. The save buffer holds six 0x4000-byte chapter saves from +0x2000 and
   two 0x6000-byte suspend saves from +0x1A000. The inner loop counter belongs
   to the caller of FindFile (register order). */
#include "game/rP_80105B04/rp.h"

struct FHdr {
    u8 pad[0x40];
    u32 magic;
    u32 ver;
    u8 pad48[0x18];
    u8 x60, x61, x62, x63;
};

extern "C" {
extern u8* lbl_804CB778;

static inline BOOL Valid(FHdr* h) {
    if (h->magic != 0x4645384A) return 0;
    return h->ver == 0x20050201;
}
static inline FHdr* FileAt(u8* const& base, int i) {
    return (FHdr*)(base + (i * 0x4000 + 0x2000));
}
static inline FHdr* SuspendAt(u8* const& base, int i) {
    return (FHdr*)(base + (i * 0x6000 + 0x1A000));
}
static inline FHdr* FindFile(u8* const& base, int id, int& i) {
    FHdr* f;
    for (i = 0; i < 6; i++) {
        f = FileAt(base, i);
        if (Valid(f) && id == f->x62) return f;
    }
    return 0;
}
static inline FHdr* FindSuspend(u8* const& base) {
    FHdr* c;
    int j;
    for (j = 0; j < 2; j++) {
        c = SuspendAt(base, j);
        if (Valid(c)) {
            int id = c->x63;
            int i;
            if (FindFile(base, id, i)) return c;
        }
    }
    return 0;
}

int fn_80105BBC(FHdr* h) {
    FHdr* g;
    if (!Valid(h)) return 0;
    if (h->x60 != 2) return 0;
    g = FindSuspend(lbl_804CB778);
    if (g == 0) return 0;
    return g->x63 == h->x62;
}
}
