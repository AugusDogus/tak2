#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Text {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void Draw();   // vtable +0x38
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void Reset();   // vtable +0x1b0
    virtual void Hide();   // vtable +0x1b8
};
extern "C" {
extern GP(Text) lbl_8039165C[];            // counter texts
extern GP(Text) lbl_803916AC[];            // message texts
extern F32 lbl_803916DC[];            // message timers
extern F32 lbl_803D5278[];            // frame time
extern GP(Text) lbl_80404EB4;
}

static inline bool TimerRunning(int i) { return lbl_803916DC[i] > 0.0f; }

// Draw the counter and message texts; hide messages whose timer ran out.
extern "C" void fn_8004F8BC(void) {
    float dt = lbl_803D5278[0];
    for (int i = 0; i < 4; i++) {
        if (lbl_8039165C[i]) lbl_8039165C[i]->Draw();
        if (lbl_803916AC[i]) {
            lbl_803916AC[i]->Draw();
            if (TimerRunning(i)) {
                lbl_803916DC[i] -= dt;
                if (!TimerRunning(i)) {
                    lbl_803916AC[i]->Hide();
                    if (i == 2) {
                        lbl_80404EB4->Reset();
                        lbl_80404EB4->Draw();
                        lbl_8039165C[2]->Hide();
                    }
                }
            }
        }
    }
}
