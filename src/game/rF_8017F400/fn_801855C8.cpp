/* The bonus experience of a chapter: end of its process, its script and its start. Then five functions that pass a call
 * on to four other subsystems: the windows over the map. */
#include "game/rF_8017F400/u_801846D0.h"

#pragma auto_inline off
#pragma readonly_strings on /* the name of the process is .rodata (lbl_8036BBF0) */

extern "C" {

extern void fn_80006A2C(void* handle); /* release resource handle */
extern void* fn_80081194(void* cls, void* parent); /* create process with parent */

void fn_801855C8(ArchieveProc* p)
{
    if (p->arch != NULL) {
        fn_80006A2C(&p->arch);
    }
}

typedef struct Flags80060728 {
    u32 pad : 23;
    u32 flag : 1; /* the option MCFG_ACHIEVE is off */
    u32 rest : 8;
} Flags80060728;

extern u8 lbl_803CAB38[];
extern Flags80060728* fn_80060728(void* p);
extern BonusTally* fn_8008D750(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80388010[];
#else
extern void fn_8018508C(ArchieveProc* p);
extern void fn_8018524C(ArchieveProc* p);
extern void fn_801854B4(ArchieveProc* p);

/* Script of the process. The lower half of a command word is its opcode, the upper half its argument:
 *   0x2003 name of the process          0x2004 callback at its end
 *   0x2005 call every frame, after the script
 *   0x200F call                         0x201A call every frame, until fn_80083B78
 *   0x1001 label                        0x100A wait n frames
 *   0x2102 screen fade (kind: 1 dark at once, 2 in, 3 out; milliseconds)
 *   0x1104 wait for its end             0x1108 the same for the other fade (fn_800C9020)
 *   0      end */
void* lbl_80388010[] = {
    (void*)0x2003, (void*)"E_ArchieveDisp",
    (void*)0x54911001,                 /* a label that no goto uses, like the last one */
    (void*)0x2004, (void*)fn_801855C8, /* frees the pictures */
    (void*)0x200F, (void*)fn_801854B4, /* sets it up */
    (void*)0x2005, (void*)fn_8018508C, /* draws it */
    (void*)0x1108,
    (void*)0x1104,
    (void*)0x00012102, (void*)0,
    (void*)0x0001100A,
    (void*)0x00022102, (void*)300,
    (void*)0x1104,
    (void*)0x201A, (void*)fn_8018524C, /* counts the amounts up and waits for a key */
    (void*)0x00032102, (void*)300,
    (void*)0x1104,
    (void*)0x00631001,
    0,
};
#endif

void fn_801855E0(void* parent)
{
    if (fn_80060728(lbl_803CAB38)->flag != 1 && fn_8008D750()->seen != 0 && fn_8008D750()->count != 0) {
        if (fn_80081194(lbl_80388010, parent) == NULL) {
            return;
        }
    }
}

extern void fn_801AD418(void* p);
extern void fn_801B5D14(void* p);
extern void fn_80192F78(void* p);
extern void fn_80280DF8(void* p);
extern void fn_801AD428(void);
extern void fn_801B5D24(void);
extern void fn_80192FC8(void);
extern void fn_80280E5C(void);
extern void fn_801AD434(void);
extern void fn_801B5D30(void);
extern void fn_80192FD4(void);
extern void fn_80280E68(void);
extern void fn_801AD46C(void);
extern void fn_801B5D68(void);
extern void fn_80193014(void);
extern void fn_80280EA4(void);
extern void fn_801AD4DC(void);
extern void fn_801B5DA0(void);
extern void fn_801930DC(void);
extern void fn_80280EE0(void);

/* subsystem fan-out: init / ... for four subsystems */
void fn_80185658(void* p)
{
    fn_801AD418(p);
    fn_801B5D14(p);
    fn_80192F78(p);
    fn_80280DF8(p);
}

void fn_8018569C(void)
{
    fn_801AD428();
    fn_801B5D24();
    fn_80192FC8();
    fn_80280E5C();
}

void fn_801856C8(void)
{
    fn_801AD434();
    fn_801B5D30();
    fn_80192FD4();
    fn_80280E68();
}

void fn_801856F4(void)
{
    fn_801AD46C();
    fn_801B5D68();
    fn_80193014();
    fn_80280EA4();
}

void fn_80185720(void)
{
    fn_801AD4DC();
    fn_801B5DA0();
    fn_801930DC();
    fn_80280EE0();
}

}
