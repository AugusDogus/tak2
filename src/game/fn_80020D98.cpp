#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x198];
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void Stop();
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void r0();
    virtual void r1();
    virtual void Reset();
};
extern "C" { extern GP(char) lbl_80404EDC; int fn_802AB650(void*, int); }
extern "C" void fn_80020D98(void* a, int pa4) {
    if (!fn_802AB650(a, pa4)) {
        if (F(V*, F(char*, lbl_80404EDC, 0xdc), 0x98)) {
            F(V*, F(char*, lbl_80404EDC, 0xdc), 0x98)->Reset();
            F(V*, F(char*, lbl_80404EDC, 0xdc), 0x98)->Stop();
        }
    } else {
        if (F(V*, F(char*, lbl_80404EDC, 0xdc), 0x9c)) {
            F(V*, F(char*, lbl_80404EDC, 0xdc), 0x9c)->Reset();
            F(V*, F(char*, lbl_80404EDC, 0xdc), 0x9c)->Stop();
        }
    }
}
