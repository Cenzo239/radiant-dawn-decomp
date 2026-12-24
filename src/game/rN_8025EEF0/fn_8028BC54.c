/* The HOME Menu TU's static initialiser (__sinit): the default constructors of the two effect parameter
   blocks of homemenu.h, nw4r's ReverbHiParam (lbl_80430D00) and ChorusParam (lbl_80430D2C). */
typedef float f32;
struct ReverbHiParam {
    f32 preDelayTime, fusedTime, coloration, damping, crossTalk, outGain;
    unsigned int earlyMode;
    f32 preDelayTimeMax;
    unsigned int fusedMode;
    f32 earlyGain, fusedGain;
};
struct ChorusParam { f32 delayTime, depth, rate, feedback, outGain; };
extern struct ReverbHiParam lbl_80430D00;
extern struct ChorusParam lbl_80430D2C;

void fn_8028BC54(void) {
    lbl_80430D00.preDelayTime = 0.02f;
    lbl_80430D00.fusedTime = 3.0f;
    lbl_80430D00.coloration = 0.6f;
    lbl_80430D00.damping = 0.4f;
    lbl_80430D00.crossTalk = 0.1f;
    lbl_80430D00.outGain = 1.0f;
    lbl_80430D00.earlyMode = 5;
    lbl_80430D00.preDelayTimeMax = 0.02f;
    lbl_80430D00.fusedMode = 0;
    lbl_80430D00.earlyGain = 0.0f;
    lbl_80430D00.fusedGain = 1.0f;
    lbl_80430D2C.delayTime = 10.0f;
    lbl_80430D2C.depth = 0.5f;
    lbl_80430D2C.rate = 1.0f;
    lbl_80430D2C.feedback = 0.0f;
    lbl_80430D2C.outGain = 1.0f;
}
