#ifndef RP_U_80107AE0_H
#define RP_U_80107AE0_H

/* The string pool of the item list file (0x80107AE0-0x80108830), for all its per-function files that use a string. C and
   C++ files share this header. */

/* The strings of the file, which the compiler pools into one object (lbl_80367F40). "#E" is a control code of the texts. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Not game code (dead-stripped at link time): the strings in their original order, so that each one has its original offset
   in every file that includes this header. */
#pragma push
#pragma force_active off
#ifdef __cplusplus
extern "C"
#endif
void fe10_pool_order_80107AE0(const char** p) {
    *p++ = "#E%s";                       /* fn_80107AE0, fn_801080CC: a name */
    *p++ = "#E%2d/";                     /* fn_80107AE0: the uses an item has left */
    *p++ = "#E%2d";                      /* and those of a new one; fn_801080CC: the cost of a skill */
    *p++ = "#E%d";                       /* fn_80107DC4, fn_80107F24: a price */
    *p++ = "#E\x81\x7C\x81\x7C\x81\x7C"; /* fn_80107F24: three wide minus signs, for an item without a price */
    *p++ = "cc0";                        /* fn_80108618: the material that fn_8010830C draws */
}
#pragma pop
#endif

#endif
