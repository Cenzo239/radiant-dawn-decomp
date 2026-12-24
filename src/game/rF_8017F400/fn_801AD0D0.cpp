/* The terrain window: set-up, moves and end of the process (its script is in fn_801ACD98.cpp), and the functions with
 * which the rest of the game starts it, ends it, shows it and hides it. */
#include "game/rF_8017F400/u_801ABC34.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D57C) */

extern "C" {

extern void fn_801C6EAC(const char* a, const char* b, char* out);
extern void* fn_8001D3B4(const char* path);
/* children of a process, which call cb with that process: the first once it has loaded a file, the other every frame */
#if TARGET_PC
extern FE10_PROTO void fn_8017DAD4(const char* path, ptr32<const void>, void* parent, int z);
extern FE10_PROTO void* fn_80177284(ptr32<const void>, void* parent);
#else
extern void fn_8017DAD4(const char* path, void* cb, void* parent, int z);
extern void* fn_80177284(void* cb, void* parent);
#endif
/* a function of the event scripts by its name (0: there is none), and the value that it returns */
#if TARGET_PC
extern FE10_PROTO void * fn_80076F54(const char* s);
#else
extern int fn_80076F54(const char* s);
#endif
extern s16 fn_8009A9A8(const char* s);
extern void fn_8001D424(void* p);
extern f32 fn_8001EF30(f32 a, f32 b, f32 c, f32 d);
extern f32 fn_8001EBC8(int m, f32 a, f32 b, f32 c, f32 d);
extern void fn_80083B78(void* p); /* ends the current command of the script */
extern void* fn_80081050(void* cls, void* parent);
extern void fn_800846BC(void* cls);
extern void* fn_80083B84(void* cls); /* the process of a class */
extern void fn_80083DC4(void* p, int r); /* jumps to a label of the script */

/* called when the pictures are loaded */
void fn_801AD0D0(TerWin* p) {
    char path[0x60];
    fn_801C6EAC("window/terrain/terrain", ".cms", path);
    p->arch = fn_8001D3B4(path);
}

void fn_801AD11C(TerWin* p) {
    char path[0x60];
    p->x = 0.0f;
    p->y = 0.0f;
    p->alpha = 0;
    p->maxAlpha = 0xC0;
    p->length = 10;
    p->time = 0;
    p->unk3C = 0;
    p->weapon[0] = 0;
    p->weaponName[0] = 0;
    p->weapon[1] = 0;
    p->weaponName[1] = 0;
    p->weapon[2] = 0;
    p->weaponName[2] = 0;
    p->weapon[3] = 0;
    p->weaponName[3] = 0;
    p->arch = NULL;
    fn_801C6EAC("window/terrain/terrain", ".cms", path);
    fn_8017DAD4(path, (void*)fn_801AD0D0, p, 0);
    fn_80177284((void*)fn_801ACD98, p);
    if (fn_80076F54("GetDieEnemyNumToComplete") != 0) {
        p->enemies = fn_8009A9A8("GetDieEnemyNumToComplete");
    } else {
        p->enemies = 0;
    }
}

void fn_801AD208(TerWin* p) {
    if (p->arch != NULL) {
        fn_8001D424(p->arch);
    }
}

/* comes in */
void fn_801AD21C(TerWin* p) {
    if (p->time < p->length) {
        p->time++;
    }
    p->alpha = fn_8001EF30(0.0f, p->maxAlpha, p->length, p->time);
    p->x = fn_8001EBC8(2, -200.0f, 0.0f, p->length, p->time);
    if (p->time == p->length) {
        fn_80083B78(p);
    }
}

/* goes out */
void fn_801AD304(TerWin* p) {
    if (p->time != 0) {
        p->time--;
    }
    p->alpha = fn_8001EF30(0.0f, p->maxAlpha, p->length, p->time);
    p->x = fn_8001EBC8(2, -200.0f, 0.0f, p->length, p->time);
    if (p->time == 0) {
        fn_80083B78(p);
    }
}

void fn_801AD3E4(TerWin* p) {
    p->time = p->length;
    p->x = 0.0f;
    p->alpha = p->maxAlpha;
}

void fn_801AD400(TerWin* p) {
    p->time = 0;
    p->x = -255.0f;
    p->alpha = 0;
}

void fn_801AD418(void* parent) {
    fn_80081050(lbl_803891A4, parent);
}

void fn_801AD428(void) {
    fn_800846BC(lbl_803891A4);
}

void fn_801AD434(void) {
    void* p = fn_80083B84(lbl_803891A4);
    if (p != NULL) {
        fn_80083DC4(p, 1);
    }
}

void fn_801AD46C(void) {
    void* p = fn_80083B84(lbl_803891A4);
    if (p != NULL) {
        fn_80083DC4(p, 2);
    }
}

void fn_801AD4A4(void) {
    void* p = fn_80083B84(lbl_803891A4);
    if (p != NULL) {
        fn_80083DC4(p, 3);
    }
}

void fn_801AD4DC(void) {
    void* p = fn_80083B84(lbl_803891A4);
    if (p != NULL) {
        fn_80083DC4(p, 4);
    }
}

}
