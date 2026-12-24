// MetroTRK's exception vector table (__exception.s), 0x80004188-0x800060BC. From an anonymous donor.
// Assembly because it is assembly in the original: code at fixed offsets of 0x100 that TRK copies to the
// exception vectors, each saving r2-r4 in the SPRGs and entering TRKInterruptHandler through rfi.
#pragma force_active on

void gTRKInterruptVectorTable(void);
void TRKInterruptHandler(void);
__declspec(section ".init") void __TRK_reset(void);
// gTRKInterruptVectorTable is a label without size in the original; the function around it has a made-up name,
// so that the table counts as one function (dtk adds the label itself).

// runs of zero bytes, in words
#define Z1 opword 0x00000000
#define Z4 Z1; Z1; Z1; Z1
#define Z16 Z4; Z4; Z4; Z4
#define Z64 Z16; Z16; Z16; Z16
#define Z256 Z64; Z64; Z64; Z64

__declspec(section ".init") asm void __TRK_exception_vectors(void) {
    nofralloc
    entry gTRKInterruptVectorTable
    /* "Metrowerks Target Resident Kernel for PowerPC" */
    opword 0x4D657472
    opword 0x6F776572
    opword 0x6B732054
    opword 0x61726765
    opword 0x74205265
    opword 0x73696465
    opword 0x6E74204B
    opword 0x65726E65
    opword 0x6C20666F
    opword 0x7220506F
    opword 0x77657250
    opword 0x43000000
    Z16; Z16; Z16; Z4  /* 0xD0 zero bytes */

    /* table + 0x0100 */
    b __TRK_reset
    Z16; Z16; Z16; Z4; Z4; Z4; Z1; Z1; Z1  /* 0xFC zero bytes */

    /* table + 0x0200 */
    mtsprg 1, r2
    mfsrr0 r2
    icbi r0, r2
    mfdar r2
    dcbi r0, r2
    mfsprg r2, 1
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x200
    rfi
    Z16; Z16; Z4; Z4; Z4; Z1  /* 0xB4 zero bytes */

    /* table + 0x0300 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x300
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0400 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x400
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0500 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x500
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0600 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x600
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0700 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x700
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0800 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x800
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0900 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x900
    rfi
    Z64; Z64; Z16; Z16; Z16; Z1; Z1; Z1  /* 0x2CC zero bytes */

    /* table + 0x0C00 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0xc00
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0D00 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0xd00
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0E00 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0xe00
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x0F00 */
    b L_800050DC
    Z4; Z1; Z1; Z1  /* 0x1C zero bytes */

    /* table + 0x0F20 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0xf20
    rfi
L_800050DC:
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0xf00
    rfi
    Z16; Z4; Z4; Z4; Z1; Z1  /* 0x78 zero bytes */

    /* table + 0x1000 */
    mtsprg 1, r2
    mfcr r2
    mtsprg 2, r2
    mfmsr r2
    andis. r2, r2, 0x2
    beq L_800051B8
    mfmsr r2
    xoris r2, r2, 0x2
    sync
    mtmsr r2
    sync
    mtsprg 1, r2
L_800051B8:
    mfsprg r2, 2
    mtcrf 255, r2
    mfsprg r2, 1
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1000
    rfi
    Z16; Z16; Z4  /* 0x90 zero bytes */

    /* table + 0x1100 */
    mtsprg 1, r2
    mfcr r2
    mtsprg 2, r2
    mfmsr r2
    andis. r2, r2, 0x2
    beq L_800052B8
    mfmsr r2
    xoris r2, r2, 0x2
    sync
    mtmsr r2
    sync
    mtsprg 1, r2
L_800052B8:
    mfsprg r2, 2
    mtcrf 255, r2
    mfsprg r2, 1
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1100
    rfi
    Z16; Z16; Z4  /* 0x90 zero bytes */

    /* table + 0x1200 */
    mtsprg 1, r2
    mfcr r2
    mtsprg 2, r2
    mfmsr r2
    andis. r2, r2, 0x2
    beq L_800053B8
    mfmsr r2
    xoris r2, r2, 0x2
    sync
    mtmsr r2
    sync
    mtsprg 1, r2
L_800053B8:
    mfsprg r2, 2
    mtcrf 255, r2
    mfsprg r2, 1
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1200
    rfi
    Z16; Z16; Z4  /* 0x90 zero bytes */

    /* table + 0x1300 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1300
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x1400 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1400
    rfi
    Z64; Z16; Z16; Z16; Z1; Z1; Z1  /* 0x1CC zero bytes */

    /* table + 0x1600 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1600
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x1700 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1700
    rfi
    Z256; Z16; Z16; Z16; Z1; Z1; Z1  /* 0x4CC zero bytes */

    /* table + 0x1C00 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1c00
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x1D00 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1d00
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x1E00 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1e00
    rfi
    Z16; Z16; Z16; Z1; Z1; Z1  /* 0xCC zero bytes */

    /* table + 0x1F00 */
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, 0x1f00
    rfi
}

#pragma force_active reset
