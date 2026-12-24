/* fn_800FC5AC and fn_800FC5D4 were one symbol of 0x2C bytes in symbols.txt ("a dead blr after the
 * tail call"). The blr is an empty function of its own: the script table in .data points to
 * 0x800FC5D4. Found by an anonymous donor. */
#pragma use_lmw_stmw off

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct MUProc {
    u8 pad0[0x18];
    u32 unk18;       /* 0x18 */
    u8 pad1C[0x14];
    void* unit;      /* 0x30 */
    s32 unk34;       /* 0x34 */
    s32 unk38;       /* 0x38 */
    u8 pad3C[4];
    u16 flags40;     /* 0x40 */
} MUProc;

extern void fn_80102928(void*, s32, s32, u16, u32);

void fn_800FC5AC(MUProc* q) {
    u32 k = q->unk18;
    if (k == 3) {
        k = 0;
    }
    fn_80102928(q->unit, q->unk34, q->unk38, q->flags40, k);
}

/* a script step that does nothing */
void fn_800FC5D4(MUProc* q) {
}
