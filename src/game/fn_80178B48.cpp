#include "port/types.h"
extern "C" F32 lbl_80365DE0[];
extern "C" void fn_80119D18(char*, F32*, F32*);
extern "C" float fn_80178B48(char* p, int w) { float r = lbl_80365DE0[0]; F32 a, b; fn_80119D18(p, &a, &b); switch (w) { case 0: r = a; break; case 1: r = b; break; case 2: default: break; } return r; }
