#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" void fn_8010779C(char*, float);
extern "C" void fn_80107734(char*);
extern "C" void fn_80106E6C(char*, int, float);
extern "C" void fn_8021428C(char*, char*, char*, int);
extern "C" void fn_801073D0(char* p, int a) { float dt = lbl_803D5278[0]; fn_8010779C(p, dt); if (PORT_F(S32, p, 0x7c)) fn_80107734(p); fn_80106E6C(p, 0, dt); fn_8021428C(p + 0x40, p + 0x34, p + 0x4c, a); }
