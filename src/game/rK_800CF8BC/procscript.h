#ifndef RK_PROCSCRIPT_H
#define RK_PROCSCRIPT_H

/* Commands of the process scripts (the tables that start with a name, run by fn_80085F0C). A command word holds
 *   bits 0-7   index of the command function in its table
 *   bits 8-10  command table: 0 lbl_80380FB0 (fn_80085FC4 ..), 1 lbl_80381058 (fn_800894B0 ..), 2 lbl_8037DD18
 *   bits 12-15 length of the command in words
 *   bits 16-31 argument
 * and its operands follow. The names are guesses from what each command function does. */
#define PS_CMD(op, arg) ((void*)(((arg) << 16) | (op)))

#define PS_END PS_CMD(0, 0)                                     /* ends the process */
#define PS_LABEL(n) PS_CMD(0x1001, n)                           /* target of the gotos */
#define PS_NAME(s) PS_CMD(0x2003, 0), (void*)(s)                /* name of the process */
#define PS_ON_END(f) PS_CMD(0x2004, 0), (void*)(f)              /* called when the process ends */
#define PS_ON_IDLE(f) PS_CMD(0x2005, 0), (void*)(f)             /* called every frame, after the script */
#define PS_YIELD PS_CMD(0x100A, 0)                              /* waits one frame, or for the blocking children */
#define PS_SLEEP(n) PS_CMD(0x100A, n)                           /* waits n frames */
#define PS_GOTO(n) PS_CMD(0x100C, n)
#define PS_CALL(f) PS_CMD(0x200F, 0), (void*)(f)
#define PS_GOTO_IF(n, f) PS_CMD(0x2010, n), (void*)(f)          /* goto n if f returns nonzero */
#define PS_GOTO_IFNOT(n, f) PS_CMD(0x2011, n), (void*)(f)       /* goto n if f returns zero */
#define PS_RUN(script) PS_CMD(0x201D, 0), (void*)(script)       /* creates a child process and waits for its end */
#define PS_FADE(mode, ms) PS_CMD(0x2102, mode), (void*)(ms)     /* screen fade (fn_800C835C) */
#define PS_HEAP(name, size) PS_CMD(0x3105, 0), (void*)(name), (void*)(size) /* opens a heap; size -1: all that is free */
#define PS_HEAP_CLOSE PS_CMD(0x1106, 0)                         /* closes the last heap */
#define PS_GOTO_NO_EVENT(n, id) PS_CMD(0x210A, n), (void*)(id)  /* goto n if the event script does not exist */
#define PS_EVENT(id) PS_CMD(0x210B, 0), (void*)(id)             /* runs an event script and waits for its end */
#define PS_TIME_START(s) PS_CMD(0x210D, 0), (void*)(s)          /* start mark of a timing (fn_800CDF54) */
#define PS_TIME_END(s) PS_CMD(0x210E, 0), (void*)(s)            /* end mark (fn_800CDF7C) */
#define PS_WAIT_RENDER PS_CMD(0x110F, 0)                        /* waits for the callbacks that run after drawing */
#define PS_PHASE(n) PS_CMD(0x1111, n)                           /* stores n in lbl_803CAB38 + 0x9C */
#define PS_WAIT_SOUND PS_CMD(0x1112, 0)                         /* waits while fn_80257740 returns zero */
#define PS_GOTO_RESULT9(n) PS_CMD(0x1201, n)                    /* goto n if the last menu result lbl_804CB728 is 9 */

#endif
