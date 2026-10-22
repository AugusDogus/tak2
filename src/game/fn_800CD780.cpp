#include "port/types.h"
extern "C" void fn_800CDC4C(char*);
extern "C" void fn_800CDA28(char*);
extern "C" void fn_800CD7D8(char*);
extern "C" void fn_800CD780(char* p) { switch (PORT_F(S32, p, 0x824)) { case 5: fn_800CDC4C(p); break; case 3: fn_800CDA28(p); break; case 9: fn_800CD7D8(p); break; } }
