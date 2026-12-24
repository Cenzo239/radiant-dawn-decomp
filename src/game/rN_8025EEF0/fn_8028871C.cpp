/* Result report: creation, one row per chapter */
#include "game/rN_8025EEF0/result_report.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

extern char lbl_804CA798[8];
extern u8 lbl_803CAB38[];
void* memset(void* p, int v, unsigned n);
int fn_8006041C(void* l);
void fn_8006054C(void* l, int i, void* a, void* b, void* c, void* d, void* e);
void* fn_80179660(void* p);
void fn_80179854(void* w, f32 v);
void fn_80179A58(void* w, C4* c);
void fn_801798A8(void* w, int a);
C4* fn_800CD204(int i);
void fn_801C6EAC(const char* a, const char* b, char* out);

void fn_8028871C(void* parent) {
    char name[0x60];
    int a24, a20, a1C, a18;
    C4 col;
    s16 a10, aE, aC, aA;
    u8 k9, k8;
    lbl_804CC0D0 = (ResultReportProc*)parent;
    lbl_804CC0D0->m30 = (ResultReport*)fn_80078CCC(sizeof(ResultReport), "", 0);
    memset(lbl_804CC0D0->m30, 0, sizeof(ResultReport));
    lbl_804CC0D4 = lbl_804CC0D0->m30;
    lbl_804CC0D4->n = 0;
    {
        int i;
        void* l = lbl_803CAB38 + 0x554;
        for (i = fn_8006041C(l) - 1; i >= 0; i--) {
            ReportRow* r = &lbl_804CC0D4->rows[lbl_804CC0D4->n];
            if (i == fn_8006041C(l) - 1) {
                fn_8006054C(l, i, &r->chapter, &a10, &a24, &r->person, &r->value);
                lbl_804CC0D4->n++;
            } else {
                fn_8006054C(l, i, &k9, &a10, &a24, &aC, &a1C);
                fn_8006054C(l, i + 1, &k8, &aE, &a20, &aA, &a18);
                if (k9 != k8) {
                    fn_8006054C(l, i, &r->chapter, &a10, &a24, &r->person, &r->value);
                    lbl_804CC0D4->n++;
                }
            }
        }
    }
    {
        void* w = fn_80078CCC(0x2C, lbl_804CA798, 0);
        if (w != 0) {
            w = fn_80179660(w);
        }
        lbl_804CC0D4->bar = w;
    }
    {
        void* w = lbl_804CC0D4->bar;
        fn_80179854(w, 95.0f);
        col = *fn_800CD204(4);
        fn_80179A58(w, &col);
        fn_801798A8(w, 1);
    }
    fn_801C6EAC("window/resultreport/resultreport", ".cms", name);
    fn_8023F1A0(name, 0);
}

}
