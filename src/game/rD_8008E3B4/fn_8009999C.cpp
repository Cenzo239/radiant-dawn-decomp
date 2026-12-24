/* fn_8009999C (0xF4): exact. Script command: allocates the temporary save buffer and writes to it through a
 * memory stream (fn_8024C2B4).
 * The memory stream is a class pair of the original (MemStream, MemWriter : MemStream; both virtual, see
 * rF_8017F400/fn_801959A0.cpp). Their vtables lbl_80380940 and lbl_80380928 are data of another TU, so the
 * constructors store them by label: a class with virtual functions defined here would refer to vtables under
 * names of its own, which the link does not have. The registers of the original need both constructors (the
 * stores of the base one are dead); the destructor is written out as Close(). */
#include "game/rD_8008E3B4/script.h"

extern "C" {

struct MemStream;

extern u8 lbl_80380928[];  /* MemWriter vtable */
extern u8 lbl_80380940[];  /* MemStream vtable */
extern u8* lbl_804CB618;   /* save buffer */
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CAB38[];
extern u8 lbl_803CB770[];

void* fn_80079958(u32 size, int align);
void fn_80078E24(void* p);
void fn_8024C2B4(MemStream* s);
void fn_8012D78C(void);
void fn_8002697C(void* battle);
void fn_8012CBF0(void);
void fn_80114D00(void* map);
void fn_80063C30(void* p);
void fn_800660C4(void* p);
int fn_80060754(void* p);
void* fn_801059B0(void);
void fn_80105704(void* p);

}

struct MemStream {
    u8* base;     /* 0x00 */
    u8* cur;      /* 0x04 */
    u32 size;     /* 0x08 */
    u8 owned;     /* 0x0C: base is freed with the stream */
    void* vtbl;   /* 0x10 */

    MemStream() { vtbl = lbl_80380940; owned = 0; }
    void Close()
    {
        vtbl = lbl_80380940;
        if (owned) {
            fn_80078E24(base);
            base = NULL;
            owned = 0;
        }
    }
};

struct MemWriter : public MemStream {
    MemWriter(u8* buf, u32 n) { vtbl = lbl_80380928; owned = 0; base = buf; cur = buf; size = n; }
};

extern "C" {

int fn_8009999C(void)
{
    u8* buf = (u8*)fn_80079958(0x18000, 0x40);
    lbl_804CB618 = buf;
    MemWriter s(buf, 0x18000);
    fn_8024C2B4(&s);
    fn_8012D78C();
    fn_8002697C(lbl_803C8E80);
    fn_8012CBF0();
    fn_80114D00(lbl_803EC898);
    fn_80063C30(lbl_803CAB38 + 0x144);
    fn_800660C4(lbl_803CB770);
    if (fn_80060754(lbl_803CAB38) != 0) {
        fn_80105704(fn_801059B0());
    }
    fn_80114D00(lbl_803EC898);
    s.Close();
    return 1;
}

}
