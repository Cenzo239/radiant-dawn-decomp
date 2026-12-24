#ifndef RA_U_8000F48C_H
#define RA_U_8000F48C_H

/* The code strings of GCamera.c (0x8000F48C-0x80011E28), which the compiler pools into one read-only object
 * (lbl_80360BEC, 0x12C bytes): the name of the source, the messages of its asserts (partly Shift-JIS) and the names of
 * the fog types. The functions write them as literals, so that the pool belongs to the source like in the original. */
#pragma pool_strings on
#pragma readonly_strings on

/* "...: the number of registered display objects went over the limit" */
#define STR_DISP_OVER                                                                                              \
    "GCameraDispAlloc():\x83\x66\x83\x42\x83\x58\x83\x76\x83\x8C\x83\x43\x83\x49\x83\x75\x83\x57\x83\x46\x83\x4E" \
    "\x83\x67\x82\xCC\x93\x6F\x98\x5E\x90\x94\x82\xAA\x8C\xC0\x8A\x45\x82\xF0\x92\xB4\x82\xA6\x82\xDC\x82\xB5\x82\xBD"
/* "too many light channels" */
#define STR_LIGHT_OVER \
    "\x83\x89\x83\x43\x83\x67\x83\x60\x83\x83\x83\x93\x83\x6C\x83\x8B\x83\x49\x81\x5B\x83\x6F\x81\x5B"
/* "...: the number of callback objects registered for the end of drawing went over the limit" */
#define STR_DONE_OVER                                                                                              \
    "GDoneRenderEntry():\x95\x60\x89\xE6\x8A\xAE\x97\xB9\x8C\xE3\x82\xCC\x83\x52\x81\x5B\x83\x8B\x83\x6F\x83\x62" \
    "\x83\x4E\x83\x49\x83\x75\x83\x57\x83\x46\x83\x4E\x83\x67\x82\xCC\x93\x6F\x98\x5E\x90\x94\x82\xAA\x8C\xC0"     \
    "\x8A\x45\x82\xF0\x92\xB4\x82\xA6\x82\xDC\x82\xB5\x82\xBD"

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset. The link dropped the function that returned the names of the fog types (nothing calls it); it
 * stood between fn_80010788 and fn_80010BB0. */
#ifdef __cplusplus
extern "C"
#endif
void GCameraStrPool(const char** p)
{
    p[0] = "";                      /* 0x00: name of the allocations */
    p[1] = "GCamera.c";             /* 0x01 */
    p[2] = STR_DISP_OVER;           /* 0x0B */
    p[3] = "GX_FOG_NONE";           /* 0x51 */
    p[4] = "GX_FOG_PERSP_LIN";      /* 0x5D */
    p[5] = "GX_FOG_PERSP_EXP";      /* 0x6E */
    p[6] = "GX_FOG_PERSP_EXP2";     /* 0x7F */
    p[7] = "GX_FOG_PERSP_REVEXP";   /* 0x91 */
    p[8] = "GX_FOG_PERSP_REVEXP2";  /* 0xA5 */
    p[9] = "error";                 /* 0xBA */
    p[10] = STR_LIGHT_OVER;         /* 0xC0 */
    p[11] = STR_DONE_OVER;          /* 0xD9 */
}
#endif

#endif
