/* Name plate of the speaking face, brightness fades of the faces, event message display flags, 8014CAEC..8014D370
 * (the functions before 8014CAEC belong to the talk window: rL_80133EB4/fn_8014C9C8.cpp). */
#include "game/rM_8014C9F8/u_8014CAEC.h"
#pragma auto_inline off
#pragma readonly_strings on

extern "C" {

class Pad5B8 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 v48();
};
extern Pad5B8* lbl_804CB5B8;

extern f32 fn_8017F68C(int, f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO char* fn_800C4058(p32arg);
#else
extern char* fn_800C4058(u32);
#endif
extern int fn_800CA3DC(char*, int, f32);
extern char* strcpy(char*, const char*);
#if TARGET_PC
extern FE10_PROTO int fn_80291188(const char*, const char*);
#else
extern int fn_80291188(u32, u32);
#endif

void fn_8014CAEC(Banner* b) {
    b->fadeFrom = 0;
    b->fadeTo = 0xFF;
    b->fadeCur = 0;
    b->fadeLen = 8;
    b->sleep = 8;
}

void fn_8014CB10(Banner* b) {
    b->fadeFrom = fn_8017F68C(0, b->fadeFrom, b->fadeTo, b->fadeCur, b->fadeLen);
    b->fadeTo = 0;
    b->fadeCur = 0;
    b->fadeLen = 8;
    b->sleep = 8;
}

void fn_8014CBB8(Banner* b) { b->fadeCur++; }

#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_8014CBC8(Banner* b);
/* the name plate: one per script; fades in and stays, fades out when fn_80083B78 stops the wait */
void* lbl_80386C80[15] = {
    (void*)0x1007,                     /* end if there is one already */
    (void*)0x2003, (void*)"E_FaceName",
    (void*)0x2005, (void*)fn_8014CBC8, /* every frame: draw */
    (void*)0x200F, (void*)fn_8014CAEC, /* from 0 to 0xFF in 8 frames */
    (void*)0x201A, (void*)fn_8014CBB8,
    (void*)0x100B,                     /* stay */
    (void*)0x200F, (void*)fn_8014CB10, /* back to 0 */
    (void*)0x201A, (void*)fn_8014CBB8,
    0,
};
#endif

void fn_8014CEBC(u32 id, int x, int y, void* parent) {
    Banner* b = (Banner*)fn_80083B84(lbl_80386C80);
    if (b != NULL) {
        if (b->id == id && b->x == x && b->y == y) {
            return;
        }
        fn_80081A90(b);
    }
    if (!(lbl_804CB878.w & 0x40)) {
        b = (Banner*)fn_80081050(lbl_80386C80, parent);
        b->id = id;
        strcpy(b->str, fn_800C4058(id));
        b->x = x;
        b->y = y;
        b->width = fn_800CA3DC(b->str, -1, 1.0f);
    }
}

void fn_8014CF98(void) {
    Proc* p;
    if (lbl_804CB878.w & 0x40) {
        return;
    }
    p = fn_80083B84(lbl_80386C80);
    if (p != NULL) {
        if (lbl_804CB700 & 3) {
            fn_80081A90(p);
        } else {
            fn_80083B78(p);
        }
    }
}



u32 fn_8014D070(
#if TARGET_PC
const char* id
#else
u32 id
#endif
) {
    Banner* b;
    if (lbl_804CB878.w & 0x40) {
        return 0;
    }
    b = (Banner*)fn_80083B84(lbl_80386C80);
    if (b == NULL) {
        return 0;
    }
#if TARGET_PC
    return fn_80291188(id, (const char*)fe10_p32(b->id)) == 0;
#else
    return fn_80291188(id, b->id) == 0;
#endif
}

void fn_8014D0DC(Fade* f) {
    f->cur++;
    int v = fn_8017F68C(0, f->from, f->to, f->cur, f->len);
    u8* t = f->target;
    if (v > 0xFF) {
        v = 0xFF;
    }
    if (v < 0) {
        v = 0;
    }
    t[0x41] = v;
    if (f->cur == f->len) {
        fn_80083B78(f);
    }
}

#if !TARGET_PC
/* a brightness fade: the step every frame until it stops itself */
void* lbl_80386CBC[5] = {(void*)0x2003, (void*)"E_BriFader", (void*)0x201A, (void*)fn_8014D0DC, 0};
#endif

void fn_8014D1AC(u8* target, u32 to) {
    u8 from = target[0x41];
    if (from != to) {
        Fade* f = (Fade*)fn_80081050(lbl_80386CBC, target);
        f->target = target;
        f->cur = 0;
        f->len = 4;
        f->from = from;
        f->to = to;
    }
}


void fn_8014D220(u32* p) {
    u32 v = p[0];
    int on;
    Banner* b;
    if (v & 8) {
        return;
    }
    if (v & 0x2000) {
        return;
    }
    if (v & 0x30000) {
        return;
    }
    if (lbl_804CB700 & 4) {
        return;
    }
    if (!(lbl_804CB5B8->v48() & 0x800)) {
        return;
    }
    if (fn_80085708("E_FaceFader") != NULL) {
        return;
    }
    if (lbl_804CB700 & 3) {
        on = 0;
    } else {
        b = (Banner*)fn_80083B84(lbl_80386C80);
        if (b == NULL) {
            on = 0;
        } else if (b->alpha == 0 || b->alpha == 0xFF) {
            on = 0;
        } else {
            on = 1;
        }
    }
    if (on == 0 && *(u16*)(p + 1) >= 3) {
        p[0] |= 4;
    }
}

void fn_8014D310(u32* p) {
    u32 t = lbl_804CB878.w >> 1 & 1;
    p[0] = 0;
    if (t) {
        lbl_804CB878.w |= 2;
    }
    *(u16*)(p + 1) = 0;
    lbl_804CB700 &= ~0x8002;
}

void fn_8014D350(u32* p) { *p &= ~0x130; }
void fn_8014D364(u32* p) { *p = 0; }

}
