#ifndef RA_800068A0_GMTAB_H
#define RA_800068A0_GMTAB_H
/* GMaterial.c: the GX resource ID tables the allocators hand out (lbl_80378780 .. lbl_80378858),
   file statics of the original TU in DOL order. Shared by fn_80011E28.cpp and fn_800125A8.cpp
   so the generated link unit defines them once (each file alone keeps its own copy). */
static u32 sTev[16] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};             /* lbl_80378780 GXTevStageID */
static u32 sTexMap[8] = {0,1,2,3,4,5,6,7};                                   /* lbl_803787C0 GXTexMapID */
static u32 sTexCoord[8] = {0,1,2,3,4,5,6,7};                                 /* lbl_803787E0 GXTexCoordID */
static u32 sTexMtx[10] = {0x1E,0x21,0x24,0x27,0x2A,0x2D,0x30,0x33,0x36,0x39}; /* lbl_80378800 texture matrix */
static u32 sInd[4] = {0,1,2,3};                                              /* lbl_80378828 */
static u32 sD[4] = {1,2,3,0};                                                /* lbl_80378838 */
static u32 sE[4] = {3,2,1,0};                                                /* lbl_80378848 */

/* The messages of the allocators' asserts, "there are more than ...", in Shift-JIS. With the name of the source and
   the name of an allocation ("", fn_800148C0) they are the string pool of the original file (lbl_80360D24, 0xBC bytes).
   A file that uses them needs pool_strings and readonly_strings; see also u_80011E28.h. */
/* 16 TEV stages */
#define STR_TEV_OVER "TEV\x83\x58\x83\x65\x81\x5B\x83\x57\x82\xAA" "16\x82\xF0\x89\x7A\x82\xA6\x82\xDC\x82\xB5\x82\xBD"
/* 8 texture maps */
#define STR_TEXMAP_OVER "TexMap\x90\x94\x82\xAA" "8\x82\xF0\x89\x7A\x82\xA6\x82\xDC\x82\xB5\x82\xBD"
/* 8 texture coordinates */
#define STR_TEXCOORD_OVER "TexCoord\x90\x94\x82\xAA" "8\x82\xF0\x89\x7A\x82\xA6\x82\xDC\x82\xB5\x82\xBD"
/* 10 texture matrices */
#define STR_TEXMTX_OVER "TexMtx\x90\x94\x82\xAA" "10\x82\xF0\x89\x7A\x82\xA6\x82\xDC\x82\xB5\x82\xBD"
/* 4 indirect stages */
#define STR_IND_OVER "ind\x90\x94\x82\xAA" "4\x82\xF0\x89\x7A\x82\xA6\x82\xDC\x82\xB5\x82\xBD"
/* 3 TEV registers */
#define STR_TEVREG_OVER "tevReg\x90\x94\x82\xAA" "3\x82\xF0\x89\x7A\x82\xA6\x82\xDC\x82\xB5\x82\xBD"
/* 4 TEV constant colours */
#define STR_KCOLOR_OVER "tevKColor\x90\x94\x82\xAA" "4\x82\xF0\x89\x7A\x82\xA6\x82\xDC\x82\xB5\x82\xBD"
#endif
