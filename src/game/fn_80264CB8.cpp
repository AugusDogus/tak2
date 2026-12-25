#include "port/types.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
extern "C" {
extern char lbl_80382318[];
extern char lbl_803822C8[];
extern char lbl_803822F0[];
int AmbientTrack__Reset(void* p);
}
struct Fn {
    F32 f0;
    F32 f4;
    GP(char) vt;
    Fn() { vt = lbl_80382318; f0 = 1.0f; }
};
struct FnA : Fn {
    S32 fc;
    F32 f10;
    FnA() { f4 = 0.0f; f10 = 1.0f; vt = lbl_803822C8; }
};
struct FnB : Fn {
    S32 fc;
    F32 f10;
    FnB() { f4 = 0.0f; f10 = 1.0f; vt = lbl_803822F0; }
};
struct Sub { char d[0x38]; Sub() { AmbientTrack__Reset(this); } };
struct Base {
    S32 f0, f4, f8, fc;
    FnA a;
    FnB b;
    Base() { f0 = 0; f8 = 0; f4 = 0; }
};
struct O : Base {
    Sub s38;
    Sub s70;
    S32 fa8;
    O() { fa8 = 0; fc = 0; }
};
extern "C" O* fn_80264CB8(void* o) { return new (o) O; }
