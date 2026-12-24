/* FE10 port: written for this repository, after the declarations in DSPCode.h. The DSP program
   itself (axDspSlave) is not reproduced: it stays in the original's data. */
#include <revolution/AX/DSPCode.h>

/* start and resume address of the program in the DSP's instruction memory */
u16 axDspInitVector = 0x10;
u16 axDspResumeVector = 0x37;

/* size of axDspSlave in bytes */
u16 axDspSlaveLength = 0x2000;
