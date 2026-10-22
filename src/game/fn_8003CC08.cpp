#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Clock {
    S32 a;                          // +0x00
    S32 pad1[2];
    U32 ms;                    // +0x0c
    char pad2[0xc];
    F32 frame;                    // +0x1c
    char pad3[0x1c];
    S32 mode;                       // +0x3c
};
extern "C" {
extern Clock lbl_803D525C;
extern int lbl_80404EE4, lbl_80404EE8;
void fn_801BC2BC(int, float, float);
void fn_802D2A60(void*);
void fn_8003CD2C(void);
void fn_802C6948(float);
void fn_802D2420(void);
void fn_80299120(int);
void fn_80299188(void);
}

// Front-end frame: advance the menu clock, draw, and report whether the menu has finished.
extern "C" int fn_8003CC08(char* p) {
    Clock* k = &lbl_803D525C;
    float dt = k->frame;
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        fn_801BC2BC(k->mode == 0, (float)k->ms * 0.001f, dt);
        fn_802D2A60(p + 0xc);
        fn_8003CD2C();
        fn_802C6948(dt);
        fn_802D2420();
        fn_80299120(1);
        fn_80299188();
        fn_80299188();
        fn_80299120(0);
        return F(int, p, 0x469fc) == 0;
    }
    return 0;
}
// ppcdiff-run: PPC_POKE=0x80404EE4=0,0x80404EE8=0,a1+0x469fc=0
// ppcdiff-run: PPC_POKE=0x80404EE4=0,0x80404EE8=0,a1+0x469fc=5
// ppcdiff-run: PPC_POKE=0x80404EE4=1,0x80404EE8=0,a1+0x469fc=0
// ppcdiff-run: PPC_POKE=0x80404EE4=0,0x80404EE8=1,a1+0x469fc=0
