/* The eyes of a face: one step of the opening or closing of an eye, and its drawing.
   (fn_800C6210 is in fn_800C3CF0.cpp, with the other users of the string pool of the unit.) */
#include "game/rG_800A3D88/face.h"

extern "C" {

void fn_800C5A34(f32, Face*, int, int, int, int, int, int);

void fn_800C6634(FaceAnim* f, int w, int k) {
    FaceEye* e = w == 0 ? &f->e[0] : &f->e[1];
    switch (k) {
    case 0: e->b--; break;
    case 1:
        if (e->b < 2) e->b++;
        else if (e->b > 2) e->b--;
        break;
    case 2: e->b++; break;
    }
    if (e->b < 0) e->b = 0;
    if (e->b > 5) e->b = 5;
    switch (e->b) {
    case 0: e->a = 0; break;
    case 1: case 2: e->a = 1; break;
    case 3: case 4: case 5: e->a = 2; break;
    }
    Face* c = f->m30;
    u32 fl = c->flags;
    f32 v = (f32)c->m34->m25 / 255.0f;
    if (fl & 0x80) v += (f32)c->m40;
    if (fl & 0x20000) v -= 1.0f;
    if (fl & 0x40000) v += 1.0f;
    FaceEye* e2 = w == 0 ? &f->e[0] : &f->e[1];
    fn_800C5A34(v, c, (int)c->x, (int)c->y, c->m42, w, e2->a, 1);
}

} // extern "C"
