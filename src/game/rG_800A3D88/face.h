/* Faces (portraits): the record of the face table, the face process, and the variables of the original translation unit
   0x800C3CF0-0x800C7850 in address order: its .sbss (0x804CB6C0-0x804CB6D0) and its .bss (0x803E50D0-0x803E7200).
   Include it only from the files that hold those functions. */
#ifndef RG_FACE_H
#define RG_FACE_H

#include "game/rG_800A3D88/types.h"

extern "C" {

/* One face of face/facedata.bin (0x30 bytes); fn_800C3D30 registers it under its names. */
struct FaceRec {
    const char* name;       /* 0x00 "FID_..." */
    const char* name2;      /* 0x04 a second name, if flags & 4 */
    const char* msg;        /* 0x08 message with the name of the character (fn_800C4058) */
    const char* file;       /* 0x0C image file under face/ (fn_800C3E70) */
    s16 m10, m12, m14, m16; /* 0x10 the two eyes: x, y of each */
    u16 m18, m1a;           /* 0x18 the mouth: x, y */
    u16 m1c, m1e;           /* 0x1C origin of those positions in the small image */
    u16 flags;              /* 0x20 1 it has eye images, 2 mouth images, 4 a second name */
    s16 m22;                /* 0x22 its 64x64 picture in its own file */
    u8 m24;                 /* 0x24 */
    u8 m25;                 /* 0x25 depth */
    u8 pad26[6];
    s16 m2c;                /* 0x2C its 64x64 picture in face/minipack.cms, negative if none */
    u8 pad2e[2];
};

/* The face table as fn_800C3D30 and fn_800C3DF0 find it in the file */
struct FaceTable {
    int n;
    u32 base; /* n records FaceRec */
};

struct FaceAnim;

/* The face process (scripts lbl_803827A8 and lbl_803827C0) */
struct Face {
    u8 proc[0x30];
    void* m30;              /* 0x30 its images, from the cache (fn_800C79A0) */
    FaceRec* m34;           /* 0x34 */
    f32 x, y;               /* 0x38 */
    u8 m40;                 /* 0x40 its slot in lbl_803E50D0 */
    u8 m41;                 /* 0x41 brightness */
    u8 m42;                 /* 0x42 alpha */
    s8 m43;                 /* 0x43 its place in lbl_803E50F0 (fn_800C4104), -1 none */
    u8 pad44[4];
    u32 flags;              /* 0x48 1 mirrored, 0x800 second set of mouths, 0x1000 large image ("FID_L_"), ... */
    FaceAnim* m4c;          /* 0x4C mouth process (lbl_803827F8) */
    FaceAnim* m50;          /* 0x50 eye process (lbl_80382814) */
};

/* One eye of the eye process (fn_800C6634) */
struct FaceEye {
    s16 a; /* image: 0 open, 1 half open, 2 closed */
    s16 b; /* step from open (0) to closed (5) */
};

/* The processes that animate the mouth and the eyes, children of the face */
struct FaceAnim {
    u8 proc[0x18];
    Face* m18;              /* 0x18 parent */
    u8 pad1c[0x30 - 0x1C];
    Face* m30;              /* 0x30 the face */
    s16 m34;                /* 0x34 mouth: image; eyes: how often they blink (1-5) */
    s16 m36;                /* 0x36 mouth: frames left; eyes: label of the script they are at */
    int m38;                /* 0x38 eyes: frames until the next blink */
    FaceEye e[2];           /* 0x3C */
};

/* A place for a talking face */
struct FacePos {
    s16 x, y;
    s16 flags; /* for Face::flags */
};

/* A picture that fn_800C43C4 draws later in the frame */
struct FaceQuad {
    int x, y, w, h;
    u32 color;
    f32 mtx[3][4]; /* 0x14 */
    void* res;  /* 0x44 image file */
    int idx;    /* 0x48 image in it */
    int prio;   /* 0x4C 1 or 2: the shade of fn_800C43C4 */
    u8 flip;    /* 0x50 */
    u8 pad51[3];
};

#if TARGET_PC /* the port takes the data objects from the dtk split */
#define FACE_VAR extern
#else
#define FACE_VAR
#endif

/* .sbss */
FACE_VAR FaceTable lbl_804CB6C0;     /* the face table (its users pass it to fn_800C3CF0, fn_800C3D30, fn_800C3DF0) */
FACE_VAR int lbl_804CB6C8;           /* next entry of lbl_803E5130 */

/* .bss */
FACE_VAR Face* lbl_803E50D0[8];      /* the faces on screen, by slot */
FACE_VAR FacePos lbl_803E50F0[10];   /* the places, set from a window layout (fn_800D3008) and by the talk script (fn_8014A6CC) */
FACE_VAR FaceQuad lbl_803E5130[100]; /* ring of pictures waiting to be drawn */

/* Process scripts, each defined before the first function of its process */
extern void* lbl_803827A8[6];  /* E_FaceNull: a face that draws nothing by itself */
extern void* lbl_803827C0[14]; /* E_Face */
extern void* lbl_803827F8[7];  /* E_FacePakCtrl: the mouth */
extern void* lbl_80382814[33]; /* E_FaceEyeCtrl: the eyes */
extern void* lbl_80382898[5];  /* E_FaceFader */
extern void* lbl_803828B0[8];  /* E_FaceFadeIn */
extern void* lbl_803828D0[10]; /* E_FaceFadeOutDelete */
extern void* lbl_803828F8[8];  /* E_FaceBriInOut */

} // extern "C"

#endif
