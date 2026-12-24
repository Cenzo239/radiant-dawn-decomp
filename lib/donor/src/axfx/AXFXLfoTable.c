// The chorus effect's sine table lookup. From an anonymous donor.
// The table itself (0x200 bytes) is still taken from the original.
extern const signed int lbl_80397700[128];

const signed int* __AXFXGetLfoSinTable(void) {
    return lbl_80397700;
}
