/* Event script containers: set-up of the variables and tables, loading a file into the list, taking a file out of use
   (the 'S' at the end of its magic) and back, and the walk over all commands. Layout and variables: cmb.h. */
#include "game/rG_800A3D88/cmb.h"

#pragma auto_inline off

extern "C" {

void fn_80076D48(const char*, CmbCmd*);
void fn_80077174(const char*);
void* fn_80079940(u32, int);
void fn_8017F44C(void*, int, u32);
u32 fn_8023F7B8(const char*);
CmbFile* fn_8023F1A4(const char*, int);
void fn_8023F7EC(const char*, u32);
int fn_80291188(const char*, const char*);

static inline void Swap32(void* v) {
    u8* p = (u8*)v;
    u8 a, b, c;
    c = p[2];
    b = p[1];
    a = p[0];
    p[0] = p[3];
    p[1] = c;
    p[2] = b;
    p[3] = a;
}

static inline void Swap16(void* v) {
    u8* p = (u8*)v;
    u8 a = p[0];
    p[0] = p[1];
    p[1] = a;
}

void fn_800C358C(CmbFile*, int);

BOOL fn_800C3784(u32 a, int b) {
    lbl_804CB6A4 = a;
    lbl_804CB6B8 = 0;
    lbl_804CB6A0 = NULL;
    lbl_804CB6A6 = 0;
    lbl_804CB6A8 = (int*)fn_80079940(a * 4, 0x40);
    if (lbl_804CB6A8 == NULL) {
        lbl_804CB6B8 = 4;
        return 0;
    }
    lbl_804CB6AC = b;
    lbl_804CB6AE = 0;
    u32 sz = b * 16;
    lbl_804CB6B0 = (CmbCmd*)fn_80079940(sz, 0x40);
    fn_8017F44C(lbl_804CB6B0, 0, sz);
    if (lbl_804CB6B0 == NULL) {
        lbl_804CB6B8 = 4;
        return 0;
    }
    return 1;
}

BOOL fn_800C3840(const char* name, int mode) {
    u32 flag = (fn_8023F7B8(name) >> 22) & 1;
    CmbFile* f = fn_8023F1A4(name, mode);
    if (flag == 0) {
        u8* p = (u8*)f;
        Swap32(p + 0x18);
        Swap32(p + 0x1C);
        Swap16(p + 0x22);
        Swap32(p + 0x24);
        Swap32(p + 0x28);
    }
    lbl_804CB6B8 = 0;
    CmbFile* h = lbl_804CB6A0;
    if (h == NULL) {
        lbl_804CB6A0 = f;
    } else {
        CmbFile* n;
        while ((n = h->next) != NULL) {
            h = n;
        }
        h->next = f;
    }
    fn_800C358C(f, flag);
    fn_8023F7EC(name, 0x400000);
    return 1;
}

static inline void UnregCmds(CmbFile* f) {
    for (int i = 0;; i++) {
        CmbCmd* c = f->cmds[i];
        if (c == NULL) {
            break;
        }
        if (c->name != NULL) {
            fn_80077174(c->name);
        }
    }
}

void fn_800C3B1C() {
    for (CmbFile* f = lbl_804CB6A0; f != NULL; f = f->next) {
        if (f->magic[0] == 'c' && f->magic[1] == 'm' && f->magic[2] == 'b' && f->magic[3] == 'S') {
            f->magic[3] = ' ';
            for (int i = 0;; i++) {
                CmbCmd* c = f->cmds[i];
                if (c == NULL) {
                    break;
                }
                if (c->name != NULL) {
                    fn_80076D48(c->name, c);
                }
            }
        }
    }
}

BOOL fn_800C3A48(const char* name) {
    CmbFile* f;
    if (name == NULL || *name == 0) {
        f = lbl_804CB6A0;
        CmbFile* n;
        while ((n = f->next) != NULL) {
            f = n;
        }
        if (f == NULL) {
            return 0;
        }
    } else {
        for (f = lbl_804CB6A0; f != NULL; f = f->next) {
            if (fn_80291188(f->title, name) == 0) {
                goto found;
            }
        }
        return 0;
    }
found:
    f->magic[3] = 'S';
    for (int i = 0;; i++) {
        CmbCmd* c = f->cmds[i];
        if (c == NULL) {
            break;
        }
        if (c->name != NULL) {
            fn_80077174(c->name);
        }
    }
    return 1;
}

CmbCmd* fn_800C3BC8(CmbCmd* c) {
    if (c == NULL) {
        return lbl_804CB6A0->cmds[0];
    }
    CmbFile* f = c->file;
    CmbCmd* n = f->cmds[c->m10 + 1];
    if (n != NULL) {
        return n;
    }
    for (f = f->next; f != NULL; f = f->next) {
        if (f->magic[3] != 'S') {
            break;
        }
    }
    if (f == NULL) {
        return NULL;
    }
    return f->cmds[0];
}

} // extern "C"
