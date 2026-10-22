#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_80364170[];
extern "C" Vec3f* fn_800AFD88(char*);
extern "C" void fn_800AE500(char*);
extern "C" int fn_80250C08(char*);
extern "C" void fn_80250BD4(char*, char*);
extern "C" void fn_80153B50(char* p) { if (!PORT_F(GP(char), p, 0xc)) return; char* g = PORT_F(GP(char), p, 0); *(Vec3f*)(g + 0x64) += *fn_800AFD88(PORT_F(GP(char), p, 0xc) + 0x410); fn_800AE500(PORT_F(GP(char), p, 0xc)); PORT_F(GP(char), p, 0x10) = PORT_F(GP(char), p, 0xc); PORT_F(F32, p, 0x14) = lbl_80364170[0]; if (fn_80250C08(PORT_F(GP(char), p, 0))) fn_80250BD4(PORT_F(GP(char), p, 0), 0); PORT_F(S32, p, 0xc) = 0; }
