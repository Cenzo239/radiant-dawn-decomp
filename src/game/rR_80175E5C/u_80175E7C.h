/* Shared by the per-function files of the original file 0x80175E5C-0x8017F68C (C and C++): small processes, the weapon
 * trail, the scroll bar, the screen filters, the light and fog fades.
 *
 * The file owns .rodata 0x8036B408-0x8036B618, .data 0x803879E8-0x80387C98, .bss 0x80418640-0x80418680, .sdata
 * 0x804CA7C0-0x804CA7D0, .sbss 0x804CB8C8-0x804CB8D8 and .sdata2 0x804CE418-0x804CE538. MWCC lays the objects out in
 * the order of their definitions, so each one is defined in the per-function file of the first function that uses it,
 * right before that function. Only the class table and the message in fn_8017F400.c come after their users, as in the
 * original. The variables (.sbss) are defined here: in a C file they would go behind those of the C++ files.
 *
 * This header sets the string pragmas: a file that also gives functions to another link unit does not include it. */
#ifndef RR_U_80175E7C_H
#define RR_U_80175E7C_H

/* The strings of the functions are one pool (.rodata 0x8036B4C8, 0x149 bytes). The names of the process scripts are
 * objects of their own in front of it: the files switch pool_strings off around a script. */
#pragma pool_strings on
#pragma readonly_strings on

#define STR_SCROLLBAR "window/scrollbar.cms" /* 0x00 */
#define STR_EMPTY     ""                     /* 0x15 */
#define STR_NAME_NUM  "%s%d"                 /* 0x2A */
#define STR_ARROW1    "EID_ARROW1"           /* 0x2F */
#define STR_ARROW3    "EID_ARROW3"           /* 0x3A */
#define STR_WAVE      "wave"                 /* 0xC3 */
#define STR_WAVEB     "waveB"                /* 0xC8 */
#define STR_FRAMES    "%3d/%3d"              /* 0xCE */

#if !TARGET_PC
/* Not game code, dead-stripped at link time: makes the strings in their original order, so that each one has its
 * original offset in every file that includes this header. The functions that used the names of the screen filters (in
 * the order of the modes of fn_8017ABE4; Shift-JIS) and the messages of the C++ library did not survive the link. */
#ifdef __cplusplus
extern "C"
#endif
void ScreenFxStringPool(const char** p) {
    p[0] = STR_SCROLLBAR;
    p[1] = STR_EMPTY;
    p[2] = "vector length error";
    p[3] = STR_NAME_NUM;
    p[4] = STR_ARROW1;
    p[5] = STR_ARROW3;
    p[6] = "\x83u\x83\x89\x81[";                                /* 0x45 mode 0: blur */
    p[7] = "\x82\xDA\x82\xA9\x82\xB5";                          /* 0x4C 1: soft focus */
    p[8] = "\x83N\x83\x8D\x83X\x83t\x83" "F\x81[\x83h";         /* 0x53 2: cross-fade */
    p[9] = "\x83O\x83\x8D\x81[";                                /* 0x62 3: glow */
    p[10] = "\x83O\x83\x8C\x81[";                               /* 0x69 4: grey */
    p[11] = "\x83Y\x81[\x83\x80\x83" "C\x83\x93";               /* 0x70 5: zoom in */
    p[12] = "\x83Y\x81[\x83\x80\x83" "A\x83" "E\x83g";          /* 0x7B 6: zoom out */
    p[13] = "\x94\xED\x8E\xCA\x8A" "E\x90[\x93x(\x89\x93)";     /* 0x88 7: depth of field (far) */
    p[14] = "\x94\xED\x8E\xCA\x8A" "E\x90[\x93x(\x8B\xDF)";     /* 0x97 8: depth of field (near) */
    p[15] = "\x90[\x93x\x95`\x89\xE6";                          /* 0xA6 9: draw the depth */
    p[16] = "\x94\xBD\x93]";                                    /* 0xAF 10: invert */
    p[17] = "\x94g";                                            /* 0xB4 11: wave */
    p[18] = "\x83Z\x83s\x83" "A";                               /* 0xB7 12: sepia */
    p[19] = "\x95s\x96\xBE";                                    /* 0xBE unknown */
    p[20] = STR_WAVE;
    p[21] = STR_WAVEB;
    p[22] = STR_FRAMES;
    p[23] = "tree::insert length error";
    p[24] = "basic_string::reserve length_error";
    p[25] = "basic_string: out_of_range";
    p[26] = "basic_string: length_error";
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Process scripts. A command word holds the opcode in bits 0-11, the length in words in bits 12-15 and an argument in
 * the upper half (format: rJ_800799AC/NOTES.md). Used here:
 *   0x2003 name                      0x1001 label (its number)
 *   0x2004 callback at the end       0x100A sleep until the next frame
 *   0x2005 callback of every frame   0x100B stay here until a jump (fn_80083DC4)
 *   0x200F call                      0x100C go to a label
 *   0x201A call every frame until fn_80083B78 stops it      0 end */
extern void* lbl_803879E8[4];  /* E_Child: empty, holds other processes (fn_80177260) */
extern void* lbl_803879F8[6];  /* AutoProc: calls +0x30(parent, self) every frame (fn_80177284) */
extern void* lbl_80387A10[11]; /* DelayProc: calls +0x30(+0x34, self) after +0x38 frames (fn_801772EC) */
extern void* lbl_80387A40[6];  /* E_LeafProc: child of a process that a tree waits for (fn_80177418) */
extern void* lbl_80387A58[7];  /* E_TreeProc: lives until its last leaf ends, +0x30 counts them (fn_801773BC) */
extern void* lbl_80387A78[8];  /* E_FrameWaitAnyKey: +0x32 frames or a button (fn_801774DC) */
extern void* lbl_80387AC8[14]; /* E_TraceProc: weapon trail (fn_80179040, fn_801790F4) */
extern void* lbl_80387B68[8];  /* E_PostEffect: screen filter (fn_8017C218) */
extern void* lbl_80387B88[10]; /* E_WaveShader: "waveB" ripples on a model (fn_8017D9B4) */
extern void* lbl_80387BB0[8];  /* E_PreLoad: loads a file, then calls +0x78(parent) (fn_8017DAD4) */
extern void* lbl_80387BD0[6];  /* E_FocusProc: camera to a tile, then +0x30(parent) (fn_8017DB90) */
extern void* lbl_80387BE8[10]; /* E_PointLight: a light of a light set, faded (fn_8017E3B4) */
extern void* lbl_80387C10[10]; /* E_LightChange: fades the colours of a light set (fn_8017EA78) */
extern void* lbl_80387C38[10]; /* E_FogChange: fades the colour of the fog (fn_8017F194) */

/* Class table of the scroll bar (pointer to it at +0x28 of the object, constructor fn_80179660; class Bar of
 * fn_80179A84.cpp). Two zero words (no RTTI), then the virtual functions; slots without a known use have the name of
 * their offset. */
typedef struct ScrollBarVt {
    void* rtti;
    int offset;
    int (*capTile)(void);  /* picture of the ends of the thumb */
    int (*bodyTile)(void); /* picture of its middle */
    int (*v10)(void);
    unsigned char* (*destroy)(unsigned char* bar, int del);
} ScrollBarVt;
extern ScrollBarVt lbl_80387C60[1];

extern unsigned short lbl_804CB8C8;     /* next number for a screen filter, without its top bit (fn_80175E5C) */
extern signed char lbl_804CB8CA;        /* "wave" screen filter: number of models that use it */
extern unsigned char* lbl_804CB8CC;     /* its displacement texture, 32x32 */
extern unsigned long long lbl_804CB8D0; /* debug flags, part of the saved game; their test fn_8017DA30 returns 0 */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
unsigned short lbl_804CB8C8;
signed char lbl_804CB8CA;
unsigned char* lbl_804CB8CC;
unsigned long long lbl_804CB8D0;
#endif

#ifdef __cplusplus
}
#endif

#endif
