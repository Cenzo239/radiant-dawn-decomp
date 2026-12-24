#ifndef RA_U_80018208_H
#define RA_U_80018208_H

/* The code strings of GShape.c (0x80018208-0x8001C8EC), which the compiler pools into one read-only object
 * (lbl_80360EEC, 0xD4 bytes): the name of the source and the messages of its asserts, partly Shift-JIS. The functions
 * write them as literals, so that the pool belongs to the source like in the original. */
#pragma pool_strings on
#pragma readonly_strings on

/* "...: the group to render is wrong"; GShapeListDraw is the original name of fn_80018888 */
#define STR_BAD_GROUP                                                                                              \
    "GShapeListDraw():\x83\x8C\x83\x93\x83\x5F\x83\x8A\x83\x93\x83\x4F\x82\xCC\x83\x4F\x83\x8B\x81\x5B\x83\x76\x8E" \
    "\x77\x92\xE8\x82\xAA\x88\xD9\x8F\xED\x82\xC5\x82\xB7"
/* "the format of the stitching is wrong" */
#define STR_STITCH_FORMAT "Stitching\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xAA\x95\x73\x90\xB3\x82\xC5\x82\xB7"
/* "the stitching uses more than 10 bones" */
#define STR_STITCH_USED                                                                                            \
    "Stitching\x8E\x67\x97\x70\x83\x7B\x81\x5B\x83\x93\x90\x94\x82\xAA" "10\x82\xF0\x92\xB4\x82\xA6\x82\xDC\x82\xB5" \
    "\x82\xBD"
/* "more than 256 bones for the stitching" */
#define STR_STITCH_BONES                                                                                           \
    "Stitching\x91\xCE\x89\x9E\x83\x7B\x81\x5B\x83\x93\x90\x94\x82\xAA" "256\x82\xF0\x92\xB4\x82\xA6\x82\xDC\x82\xB5" \
    "\x82\xBD"
/* "the laser has more vertices than the limit" */
#define STR_LASER_OVER                                                                                             \
    "\x83\x8C\x81\x5B\x83\x55\x81\x5B\x82\xCC\x92\xB8\x93\x5F\x90\x94\x82\xAA\x8C\xC0\x8A\x45\x82\xF0\x92\xB4\x82" \
    "\xA6\x82\xDC\x82\xB5\x82\xBD"

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void GShapeStrPool(const char** p)
{
    p[0] = "GShape.c";        /* 0x00 */
    p[1] = STR_BAD_GROUP;     /* 0x09 */
    p[2] = STR_STITCH_FORMAT; /* 0x3F */
    p[3] = STR_STITCH_USED;   /* 0x5F */
    p[4] = STR_STITCH_BONES;  /* 0x85 */
    p[5] = STR_LASER_OVER;    /* 0xAC */
}
#endif

#endif
