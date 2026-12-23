#include "game/rA_800068A0/types.h"

typedef struct W3 { u32 a, b, c; } W3;
typedef struct Uv { u16 v[12]; } Uv;
typedef struct Part {
    W3 p;                       /* 0x00 */
    W3 v;                       /* 0x0C */
    f32 f18, f1C, f20, f24, f28;
    u8 c0, c1, c2, c3;          /* 0x2C */
    Uv uv;                      /* 0x30 */
    u8 b48, b49;
    s16 s4A;
} Part; /* 0x4C */
typedef struct Buf { u8 pad[0xC]; Part* parts; u8 pad10[4]; } Buf;
typedef struct Seg { u8 pad[0x1E]; u16 count; u8 pad20[0x14]; } Seg;
typedef struct Info { u8 pad[6]; u16 n; Seg segs[1]; } Info;
typedef struct State { u8 pad[0x30]; Info* info; Buf* buf; } State;
typedef struct Actor { u8 pad[0x54]; State* st; } Actor;

static inline void copyPart(Part* r, Part* q) {
    r->p = q->p;
    r->v = q->v;
    r->f18 = q->f18;
    r->f1C = q->f1C;
    r->f20 = q->f20;
    r->f24 = q->f24;
    r->f28 = q->f28;
    r->c0 = q->c0;
    r->c1 = q->c1;
    r->c2 = q->c2;
    r->c3 = q->c3;
    r->uv = q->uv;
    r->b48 = q->b48;
    r->b49 = q->b49;
    r->s4A = q->s4A;
}

/* copyParticles: copies every particle of a's segments to b's buffers. */
void fn_800161E0(Actor* a, Actor* b) {
    State* s = a->st;
    State* d = b->st;
    Info* info;
    Seg* seg;
    int i, j;
    if (s == 0 || d == 0) {
        return;
    }
    info = s->info;
    seg = info->segs;
    for (i = 0; i < info->n; i++, seg++) {
        for (j = 0; j < seg->count; j++) {
            copyPart(&d->buf[i].parts[j], &s->buf[i].parts[j]);
        }
    }
}
