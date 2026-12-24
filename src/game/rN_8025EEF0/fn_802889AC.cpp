extern "C" {

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80392D50[];
#else
void fn_8028893C(void);
void fn_8028871C(void* parent);
void fn_80288094(void);
void fn_8028831C(void);
int fn_800C7FA0(void);  /* is the screen faded out? */
int fn_801D3DEC(void);  /* does "BaseProc" run, the base between the chapters? */

/* The script of the result report: set up; unless the screen is dark, fade out; fade in, fn_8028831C every frame until it
   breaks, fade out; except in the base, fade in again. The commands: 0x2003 name, 0x1001 label (0x5491 is one
   that no goto uses), 0x2004 callback at the end, 0x200F call, 0x2010 go to a label if the call returns nonzero, 0x2102 fade
   in (2) or out (3) in the given time (ms), 0x1104 wait for the fade, 0x1110 wait for the file reads, 0x2005 callback of
   every frame (the drawing), 0x201A call every frame until fn_80083B78. */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_80392D50[29] = {
    (void*)0x2003, (void*)"E_ResultReport", (void*)0x54911001, (void*)0x2004, (void*)fn_8028893C,
    (void*)0x200F, (void*)fn_8028871C, (void*)0x2010, (void*)fn_800C7FA0, (void*)0x32102, (void*)0xF0, (void*)0x1104,
    (void*)0x1001, (void*)0x1110, (void*)0x2005, (void*)fn_80288094, (void*)0x22102, (void*)0xF0,
    (void*)0x201A, (void*)fn_8028831C, (void*)0x32102, (void*)0xF0, (void*)0x1104,
    (void*)0x12010, (void*)fn_801D3DEC, (void*)0x22102, (void*)0xF0, (void*)0x11001, 0,
};
#pragma pop
#endif

// Create the process with a normal call and return, as in the original.
#pragma push
#pragma optimize_tail_call off
void* fn_80081194(void*, void*);

void fn_802889AC(void* parent) {
    fn_80081194(lbl_80392D50, parent);
}
#pragma pop

}
