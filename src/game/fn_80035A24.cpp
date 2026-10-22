#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8034BAE4[];     // 0.0
extern char lbl_803E0370[];
void fn_802F3AA4(void*, int, F32*);
int fn_80038530(char*);
}

// Command type 9: clear the scale x and register it, then finish.
extern "C" int fn_80035A24(char* p) {
    F(float, p, 0x84) = lbl_8034BAE4[0];
    fn_802F3AA4(lbl_803E0370, 1, &F(float, p, 0x84));
    return fn_80038530(p);
}
