// Boot code of the SDK (__start.c), 0x800060E8-0x800063C8. From an anonymous donor.
// __init_hardware and __flush_cache, which follow, come from the ogws __ppc_eabi_init.c.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#pragma dont_inline on

typedef struct BSSInitInfo {
    void* addr; // at 0x0
    u32 size;   // at 0x4
} BSSInitInfo;

typedef struct ROMCopyInfo {
    void* rom;  // at 0x0, where the section sits in the DOL image
    void* addr; // at 0x4, where it has to run from
    u32 size;   // at 0x8
} ROMCopyInfo;

void OSResetSystem(s32 reset, u32 resetCode, s32 forceMenu);
void InitMetroTRK(void);
void InitMetroTRK_BBA(void);
void DBInit(void);
void OSInit(void);
void __init_user(void);
int main(int argc, char** argv);
void exit(int status);
static u8 Debug_BBA;
extern u8 _stack_addr[];
extern u8 _SDA2_BASE_[];
extern u8 _SDA_BASE_[];
extern ROMCopyInfo _rom_copy_info[];
extern BSSInitInfo _bss_init_info[];

__declspec(section ".init") static void __check_pad3(void);
__declspec(section ".init") static void __set_debug_bba(void);
__declspec(section ".init") static u8 __get_debug_bba(void);
__declspec(section ".init") static void __init_registers(void);
__declspec(section ".init") static void __init_data(void);
__declspec(section ".init") void* memcpy(void* dst, const void* src, u32 size);
__declspec(section ".init") void* memset(void* dst, int val, u32 size);
__declspec(section ".init") void __init_hardware(void);
__declspec(section ".init") void __flush_cache(void* base, u32 size);

// Wii system: resets the console when a special button combination was held at boot (every bit of the 0xEEF mask set
// in the boot-time pad word at 0x800030E4).
__declspec(section ".init") static void __check_pad3(void) {
    if ((*(u16*)0x800030E4 & 0xEEF) == 0xEEF) {
        OSResetSystem(0, 0, 0);
    }
}

// Remember that the debugger asked for the broadband-adapter TRK connection.
__declspec(section ".init") static void __set_debug_bba(void) {
    Debug_BBA = 1;
}

// Returns whether the debugger asked for the broadband-adapter TRK connection.
__declspec(section ".init") static u8 __get_debug_bba(void) {
    return Debug_BBA;
}

/* The entry point.  Bring the console up (registers, hardware, then the DOL's own sections),
   start MetroTRK if the apploader or the debugger's hand-off word asks for it, apply the
   relocation table the apploader left (which also yields argc and argv), initialise the
   debugger and the OS, and call main.  FE10's Wii build also stores the argument block's
   rounded address at 0x80003110.

   Assembly in the original as well: the first calls happen with no stack frame, the -1 sentinel frame is pushed by
   hand, InitMetroTRK is weak and reached through mtlr/blrl, argc and argv live in r14/r15
   across the whole body, and the tail is a bare branch to exit. */
__declspec(section ".init") __declspec(weak) asm void __start(void) {
    nofralloc
    bl      __init_registers
    bl      __init_hardware

    // the sentinel frame the debugger's stack walk stops at
    li      r0, -1
    stwu    r1, -8(r1)
    stw     r0, 4(r1)
    stw     r0, 0(r1)

    bl      __init_data

    li      r0, 0
    lis     r6, 0x8000
    addi    r6, r6, 0x44
    stw     r0, 0(r6)

    // OSBootInfo at 0x800000F4: its +0xc is the apploader's debugger word
    lis     r6, 0x8000
    addi    r6, r6, 0xF4
    lwz     r6, 0(r6)
    cmplwi  r6, 0
    beq     no_boot_info
    lwz     r7, 0xc(r6)
    b       have_debug_word

no_boot_info:
    lis     r5, 0x8000
    addi    r5, r5, 0x34
    lwz     r5, 0(r5)
    cmplwi  r5, 0
    beq     after_debugger
    // with no boot info, the hand-off word at 0x800030E8 says which debugger connection to open
    lis     r7, 0x8000
    addi    r7, r7, 0x30E8
    lwz     r7, 0(r7)

have_debug_word:
    li      r5, 0
    cmplwi  r7, 2
    beq     start_trk
    cmplwi  r7, 3
    li      r5, 1
    beq     start_trk
    cmplwi  r7, 4
    bne     after_debugger
    li      r5, 2
    bl      __set_debug_bba
    b       after_debugger

start_trk:
    // InitMetroTRK is weak, so it is called through the link register
    lis     r6, InitMetroTRK@ha
    addi    r6, r6, InitMetroTRK@l
    mtlr    r6
    blrl

after_debugger:
    // walk the apploader's relocation table: its first word is the count, the entries become argc/argv
    lis     r6, 0x8000
    addi    r6, r6, 0xF4
    lwz     r5, 0(r6)
    cmplwi  r5, 0
    beq+    no_arguments
    lwz     r6, 8(r5)
    cmplwi  r6, 0
    beq+    no_arguments
    add     r6, r5, r6
    lwz     r14, 0(r6)
    cmplwi  r14, 0
    beq     no_arguments
    addi    r15, r6, 4
    mtctr   r14
relocate_next:
    addi    r6, r6, 4
    lwz     r7, 0(r6)
    add     r7, r7, r5
    stw     r7, 0(r6)
    bdnz    relocate_next

    lis     r5, 0x8000
    addi    r5, r5, 0x34
    rlwinm  r7, r15, 0, 0, 26
    stw     r7, 0(r5)
    lis     r5, 0x8000
    addi    r5, r5, 0x3110
    rlwinm  r7, r15, 0, 0, 26
    stw     r7, 0(r5)
    b       have_arguments

no_arguments:
    li      r14, 0
    li      r15, 0

have_arguments:
    bl      DBInit
    bl      OSInit

    // the console type word decides whether the third pad port is checked
    lis     r4, 0x8000
    addi    r4, r4, 0x30E6
    lhz     r3, 0(r4)
    andi.   r5, r3, 0x8000
    beq     check_pad3
    andi.   r3, r3, 0x7FFF
    cmplwi  r3, 1
    bne     after_pad3
check_pad3:
    bl      __check_pad3
after_pad3:
    bl      __get_debug_bba
    cmplwi  r3, 1
    bne     init_user
    bl      InitMetroTRK_BBA

init_user:
    bl      __init_user
    mr      r3, r14
    mr      r4, r15
    bl      main
    b       exit
}

/* Clear every register, then point r1 at the stack and r2/r13 at the two small-data areas.
   Assembly in the original as well: C cannot set r1, r2 or r13. */
__declspec(section ".init") static asm void __init_registers(void) {
    nofralloc
    li      r0, 0
    li      r3, 0
    li      r4, 0
    li      r5, 0
    li      r6, 0
    li      r7, 0
    li      r8, 0
    li      r9, 0
    li      r10, 0
    li      r11, 0
    li      r12, 0
    li      r14, 0
    li      r15, 0
    li      r16, 0
    li      r17, 0
    li      r18, 0
    li      r19, 0
    li      r20, 0
    li      r21, 0
    li      r22, 0
    li      r23, 0
    li      r24, 0
    li      r25, 0
    li      r26, 0
    li      r27, 0
    li      r28, 0
    li      r29, 0
    li      r30, 0
    li      r31, 0
    lis     r1, _stack_addr@h
    ori     r1, r1, _stack_addr@l
    lis     r2, _SDA2_BASE_@h
    ori     r2, r2, _SDA2_BASE_@l
    lis     r13, _SDA_BASE_@h
    ori     r13, r13, _SDA_BASE_@l
    blr
}

// Copy a section from its ROM load address to its run address when they differ, and flush the caches over it.
inline static void __copy_rom_section(void* dst, const void* src, u32 size) {
    if (size && (dst != src)) {
        memcpy(dst, src, size);
        __flush_cache(dst, size);
    }
}

// Clear a .bss section to zero.
inline static void __init_bss_section(void* dst, u32 size) {
    if (size) {
        memset(dst, 0, size);
    }
}

/* Move every section the linker parked in the DOL image to where it runs from, then clear the
   BSS ranges.  Both tables end with a zero size. */
#pragma push
#pragma dont_inline off
__declspec(section ".init") static void __init_data(void) {
    ROMCopyInfo* dci;
    BSSInitInfo* bii;

    dci = _rom_copy_info;
    for (;;) {
        if (dci->size == 0) {
            break;
        }
        __copy_rom_section(dci->addr, dci->rom, dci->size);
        dci++;
    }

    bii = _bss_init_info;
    for (;;) {
        if (bii->size == 0) {
            break;
        }
        __init_bss_section(bii->addr, bii->size);
        bii++;
    }
}
#pragma pop
