/* HOME Menu: load the files of the console's language and create the menu (HBMCreate, HBMCreateSound) */
#include "game/rN_8025EEF0/calls.h"
#include "game/rN_8025EEF0/homemenu.h"

extern "C" {

extern void* lbl_804CC0E8;
extern void* lbl_804CC0EC;
extern void* lbl_804CC0F4;
extern void* lbl_804CC0F8;
extern void* lbl_804CC0FC;
int fn_80325918(void);
void* fn_80079940(int size, int align);
void* fn_8030E294(void* p, int size, int a);
void fn_8030E4C0(void* h, int a);
#if TARGET_PC
FE10_PROTO void* fn_8030E344(ptr32<const void>, int size, int align);
#else
void* fn_8030E344(void* h, int size, int align);
#endif
void* fn_8023F1A4(const char* s, int a);
#if TARGET_PC
FE10_PROTO int fn_8023FB24(ptr32<const void>);
#else
int fn_8023FB24(void* res);
#endif
void fn_8032DAD8(void* res);
void fn_80348A48(HBMDataInfo* s);
void fn_80348D9C(void);
void fn_80348DAC(void* a, void* b, int c);
extern char lbl_803932CC[], lbl_803932A8[], lbl_80393284[], lbl_80393260[], lbl_8039323C[], lbl_80393218[], lbl_803931F4[], lbl_803931D4[];
extern char lbl_803931B8[], lbl_80393198[], lbl_80393178[], lbl_80393150[], lbl_8039312C[];

void fn_8028B84C(void) {
/*P*/
    int z;
    HBMDataInfo* st;
    void* a;
    int k;
/*E*/
    lbl_80432E90.region = (u8)fn_80325918();
    k = 0x9D1A8;
    lbl_804CC0E8 = fn_80079940(k, 0x40);
    lbl_804CC0EC = fn_8030E294(lbl_804CC0E8, k, 0);
    switch (lbl_80432E90.region) {
    case 0: lbl_80432E90.layoutBuf = fn_8023F1A4(lbl_803932CC, 0x880); break;
    case 1: lbl_80432E90.layoutBuf = fn_8023F1A4(lbl_803932A8, 0x880); break;
    case 2: lbl_80432E90.layoutBuf = fn_8023F1A4(lbl_80393284, 0x880); break;
    case 3: lbl_80432E90.layoutBuf = fn_8023F1A4(lbl_80393260, 0x880); break;
    case 4: lbl_80432E90.layoutBuf = fn_8023F1A4(lbl_8039323C, 0x880); break;
    case 5: lbl_80432E90.layoutBuf = fn_8023F1A4(lbl_80393218, 0x880); break;
    case 6: lbl_80432E90.layoutBuf = fn_8023F1A4(lbl_803931F4, 0x880); break;
    default:
        lbl_80432E90.region = 0;
        lbl_80432E90.layoutBuf = fn_8023F1A4(lbl_803931D4, 0x880);
        break;
    }
    lbl_80432E90.msgBuf = fn_8023F1A4(lbl_803931B8, 0x880);
    {
        st = &lbl_80432E90;
        a = fn_8023F1A4(lbl_80393198, 0x880);
        if (&st->configBufSize != 0) {
            st->configBufSize = fn_8023FB24(a);
        }
        lbl_80432E90.configBuf = a;
    }
    lbl_80432E90.spkSeBuf = fn_8023F1A4(lbl_80393178, 0x880);
    z = 0;
    lbl_80432E90.sound_callback = z;
    lbl_80432E90.backFlag = z;
    lbl_80432E90.cursor = z;
    lbl_80432E90.adjustX = 1.3092105f;
    lbl_80432E90.adjustY = 1.0f;
    lbl_80432E90.frameDelta = 1.0f;
    lbl_80432E90.messageFlag = z;
    lbl_804CC0FC = fn_8023F1A4(lbl_80393150, 0x880);
    fn_8032DAD8(lbl_804CC0FC);
    fn_8030E4C0(lbl_804CC0EC, 0x20);
    lbl_80432E90.mem = fn_8030E344(lbl_804CC0EC, 0x80000, 0x20);
    lbl_80432E90.memSize = 0x80000;
    lbl_80432E90.pAllocator = z;
    fn_80348A48(&lbl_80432E90);
    fn_801D09F0();
    fn_80348D9C();
    lbl_804CC0F4 = fn_8023F1A4(lbl_8039312C, 0x880);
    fn_8030E4C0(lbl_804CC0EC, 0x20);
    lbl_804CC0F8 = fn_8030E344(lbl_804CC0EC, 0x1D128, 0x20);
    fn_80348DAC(lbl_804CC0F4, lbl_804CC0F8, 0x1D128);
}

}
