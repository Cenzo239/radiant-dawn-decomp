/* Static initialiser of the choice/text box unit (fn_8006AA70.cpp), written by hand: two list items, four menus
   and two text boxes. The constructors are inlines that store the vtables directly. The .bss objects are in
   msgbox_bss.h. The .data objects are the item list and the unit's vtables, written out as function tables in
   address order and reached through the section base. The two item vtables are weak: the original reaches
   them by name (lbl_8037FA80, lbl_8037FAD8), never as pool offsets.
   Pools: "...data.0" is lbl_8037FA70, "...bss.0" is lbl_803CB7B8. */
#include "game/rO_80065D64/msgbox_bss.h"
#pragma use_lmw_stmw on

struct PV { void* p; void* vt; };          /* pointer, then vtable */
struct VP { void* vt; void* p; };          /* vtable, then pointer */

extern "C" {
void fn_8028BFD8(void*, void*, void*, u32, u32);   /* __construct_array */
void fn_8006C2D0(void*);
extern u8 lbl_80383F28[];
extern u8 lbl_8037FF08[];
extern u8 lbl_8037FF60[];
extern char lbl_804CA390[8];
extern char lbl_804CA398[8];
extern VP lbl_804CB570;
extern VP lbl_804CB578;

typedef void (*VFunc)(void);
void fn_80024DA0(void);
void fn_80024DA8(void);
void fn_80024DB0(void);
void fn_80024DB8(void);
void fn_80024DC0(void);
void fn_80024DC8(void);
void fn_80024DD0(void);
void fn_80024DD8(void);
void fn_80024DE0(void);
void fn_80024DF0(void);
void fn_80024DFC(void);
void fn_80024E18(void);
void fn_80024E20(void);
void fn_80024E40(void);
void fn_80024E4C(void);
void fn_80024E58(void);
void fn_80024E80(void);
void fn_80024E90(void);
void fn_80024E98(void);
void fn_80024EA0(void);
void fn_80024EA8(void);
void fn_80024EB4(void);
void fn_80024EBC(void);
void fn_80024EC4(void);
void fn_80051EC8(void);
void fn_80051ED0(void);
void fn_80051EDC(void);
void fn_80051EE8(void);
void fn_80051EF4(void);
void fn_80051EFC(void);
void fn_80051F04(void);
void fn_80051F0C(void);
void fn_80051F14(void);
void fn_80051F4C(void);
void fn_80051F84(void);
void fn_80051FBC(void);
void fn_80051FC4(void);
void fn_80068E0C(void);
void fn_80068EC4(void);
void fn_80069984(void);
void fn_80069B0C(void);
void fn_8006A7EC(void);
void fn_8006A834(void);
void fn_8006AA70(void);
void fn_8006ABFC(void);
void fn_8006AD0C(void);
void fn_8006AD14(void);
void fn_8006AD24(void);
void fn_8006AF20(void);
void fn_8006AF38(void);
void fn_8006B0D4(void);
void fn_8006B1C8(void);
void fn_8006B418(void);
void fn_8006B528(void);
void fn_8006B73C(void);
void fn_8006B870(void);
void fn_8006B9CC(void);
void fn_8006BA04(void);
void fn_8006BB84(void);
void fn_8006BB88(void);
void fn_8006BB90(void);
void fn_8006BC10(void);
void fn_8006BC34(void);
void fn_8006BC5C(void);
void fn_8006C17C(void);
void fn_8006C18C(void);
void fn_8006C304(void);
void fn_8006C30C(void);
void fn_8006C314(void);
void fn_8006C31C(void);
void fn_8006C324(void);
void fn_8006C32C(void);
void fn_8006C334(void);
void fn_8006C33C(void);
void fn_8006C344(void);
void fn_8006C34C(void);
void fn_8006C354(void);
void fn_8006C35C(void);
void fn_8006C380(void);
void fn_8006C3B8(void);
void fn_8006C3F0(void);
void fn_8006C3F8(void);
void fn_8006C400(void);
void fn_8006C408(void);
void fn_800D45A8(void);
void fn_800D4CF0(void);
void fn_800D4D68(void);
void fn_800D4DFC(void);
void fn_800D5684(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern VP* lbl_8037FA70[4];
extern VFunc lbl_8037FA80[22];
extern VFunc lbl_8037FAD8[22];
#define sVt118 ((VFunc*)((u8*)lbl_8037FA70 + 0x118))
#define sVt1AC ((VFunc*)((u8*)lbl_8037FA70 + 0x1AC))
#define sVt2DC ((VFunc*)((u8*)lbl_8037FA70 + 0x2DC))
#define sVt370 ((VFunc*)((u8*)lbl_8037FA70 + 0x370))
#define sVt404 ((VFunc*)((u8*)lbl_8037FA70 + 0x404))
#else
/* Pooled .data */
VP* lbl_8037FA70[4] = { &lbl_804CB570, &lbl_804CB578, 0, 0 };   /* item list, also used by fn_8006C2D0 */
__declspec(weak) VFunc lbl_8037FA80[22] = {   /* +0x010 */
    0, 0,
    fn_80024E18, fn_8006C334, fn_80024DF0, fn_80024E20, fn_80024DFC,
    fn_80024DE0, fn_80024DD8, fn_800D5684, fn_8006AF20, fn_8006AF38,
    fn_8006C17C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8,
    fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) VFunc lbl_8037FAD8[22] = {   /* +0x068 */
    0, 0,
    fn_80024E18, fn_8006C334, fn_80024DF0, fn_80024E20, fn_80024DFC,
    fn_80024DE0, fn_80024DD8, fn_800D5684, fn_8006AF20, fn_8006AF38,
    fn_8006C18C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8,
    fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
static VFunc sVt0C0[22] = {   /* +0x0C0 */
    0, 0,
    fn_80024E18, fn_8006C32C, fn_80024DF0, fn_80024E20, fn_80024DFC,
    fn_80024DE0, fn_80024DD8, fn_800D5684, fn_8006AF20, fn_8006BC5C,
    fn_8006BC10, fn_80024DD0, fn_8006BC34, fn_80024DC0, fn_80024DB8,
    fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
static VFunc sVt118[37] = {   /* +0x118 */
    0, 0,
    fn_80024EA8, fn_80024EA0, fn_8006BB90, fn_80068E0C, fn_8006A7EC,
    fn_8006B870, fn_8006BB88, fn_8006AD0C, fn_80024E98, fn_80024E90,
    fn_8006BA04, fn_8006BB84, fn_800D4CF0, fn_800D4D68, fn_800D4DFC,
    fn_80024E80, fn_8006C344, fn_8006C33C, fn_80051F04, fn_8006C324,
    fn_80024EC4, fn_80051EC8, fn_80051F4C, fn_8006C34C, fn_80024EBC,
    fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
static VFunc sVt1AC[37] = {   /* +0x1AC */
    0, 0,
    fn_80024EA8, fn_80024EA0, fn_8006B9CC, fn_80068E0C, fn_8006A7EC,
    fn_8006B870, fn_8006BB88, fn_8006AD0C, fn_80024E98, fn_80024E90,
    fn_8006BA04, fn_8006BB84, fn_800D4CF0, fn_800D4D68, fn_800D4DFC,
    fn_80024E80, fn_8006C344, fn_8006C33C, fn_80051F04, fn_80051EFC,
    fn_80024EC4, fn_80051EC8, fn_80051F4C, fn_80051F14, fn_80024EBC,
    fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
static VFunc sVt240[39] = {   /* +0x240 */
    0, 0,
    fn_80024EA8, fn_80024EA0, fn_8006AD24, fn_80068E0C, fn_8006A7EC,
    fn_8006A834, fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90,
    fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68, fn_800D4DFC,
    fn_80024E80, fn_80051F0C, fn_80051F84, fn_80051F04, fn_80051EFC,
    fn_80024EC4, fn_80051EC8, fn_80051F4C, fn_80051F14, fn_80024EBC,
    fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
    fn_8006C304, fn_80051FBC,
};
static VFunc sVt2DC[37] = {   /* +0x2DC */
    0, 0,
    fn_8006C30C, fn_80024EA0, fn_8006B528, fn_80068E0C, fn_8006A7EC,
    fn_8006B418, fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90,
    fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68, fn_800D4DFC,
    fn_80024E80, fn_8006C35C, fn_8006C3F0, fn_8006C31C, fn_8006C354,
    fn_80024EC4, fn_80051EC8, fn_8006C3B8, fn_8006C380, fn_8006C400,
    fn_8006C3F8, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_8006B73C,
};
static VFunc sVt370[37] = {   /* +0x370 */
    0, 0,
    fn_8006C30C, fn_80024EA0, fn_8006B528, fn_80068E0C, fn_8006A7EC,
    fn_8006B418, fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90,
    fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68, fn_800D4DFC,
    fn_80024E80, fn_8006C35C, fn_8006C408, fn_8006C31C, fn_8006C354,
    fn_80024EC4, fn_80051EC8, fn_8006C3B8, fn_8006C380, fn_80024EBC,
    fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
static VFunc sVt404[37] = {   /* +0x404 */
    0, 0,
    fn_8006C30C, fn_80024EA0, fn_8006B1C8, fn_80068E0C, fn_8006A7EC,
    fn_8006B0D4, fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90,
    fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68, fn_800D4DFC,
    fn_80024E80, fn_8006C314, fn_80051FC4, fn_80051F04, fn_80051EFC,
    fn_80024EC4, fn_80051EC8, fn_80051F4C, fn_80051F14, fn_80024EBC,
    fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
#endif

static inline void ItemBase(VP* t) {
    t->vt = lbl_8037FF08;
}
static inline void ItemCtor(VP* t, char* name, void* vt) {
    ItemBase(t);
    t->p = name;
    t->vt = vt;
}
static inline void MenuBaseCtor(PV* t) {
    t->vt = lbl_80383F28;
}
static inline void MenuCtor(PV* t, VP** list, void* vt) {
    MenuBaseCtor(t);
    t->p = list;
    t->vt = vt;
}
static inline void BoxCtor1(BoxDef* t, MsgLine** tab, s16 a, s16 b) {
    MenuBaseCtor((PV*)t);
    t->items = tab;
    t->vt = sVt1AC;
    t->xC = a;
    t->xE = b;
}
static inline void BoxCtor2(BoxDef* t, MsgLine** tab, s16 a, s16 b) {
    MenuBaseCtor((PV*)t);
    t->items = tab;
    t->xC = a;
    t->xE = b;
    t->vt = sVt118;
}

void fn_8006C19C(void) {
    ItemCtor(&lbl_804CB570, lbl_804CA398, lbl_8037FAD8);
    ItemCtor(&lbl_804CB578, lbl_804CA390, lbl_8037FA80);
    lbl_803CB7B8.vt = lbl_80383F28;
    lbl_803CB7B8.items = lbl_8037FA70;
    lbl_803CB7B8.vt = lbl_8037FF60;
    MenuCtor((PV*)&lbl_803CB7C8, lbl_8037FA70, sVt404);
    MenuCtor((PV*)&sMenu24, lbl_8037FA70, sVt370);
    MenuCtor((PV*)&lbl_803CB7F0, lbl_8037FA70, sVt2DC);
    fn_8028BFD8(sLines, fn_8006C2D0, 0, 8, 4);
    BoxCtor1(&sBox3, sLineTab, 0, 0x46);
    BoxCtor2(&sBox4, sLineTab, 0, 0x46);
}
}
