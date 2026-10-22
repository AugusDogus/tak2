#include "port/types.h"
extern "C" void fn_802D2124(char*, int);
extern "C" void fn_802D6D6C(char*, int);
extern "C" void fn_80181E00(char* p, int f) { fn_802D2124(p + 0x85c, 2); fn_802D2124(p + 0x6c0, 2); fn_802D2124(p + 0x524, 2); fn_802D2124(p + 0x388, 2); fn_802D6D6C(p + 0x19c, 2); fn_802D2124(p, f); }
