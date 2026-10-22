#include "port/types.h"
extern "C" void fn_800C9988(char*);
extern "C" void fn_800C9B68(char*);
extern "C" void fn_800C9D8C(char*);
extern "C" void fn_800C9F78(char*);
extern "C" void fn_800CA19C(char*);
extern "C" void fn_800CA3D8(char*);
extern "C" void fn_800CA598(char*);
extern "C" void fn_800C98EC(char* p) { switch (PORT_F(S32, p, 0x824)) { case 2: fn_800C9988(p); break; case 0: fn_800C9B68(p); break; case 5: fn_800C9D8C(p); break; case 3: fn_800C9F78(p); break; case 9: fn_800CA19C(p); break; case 4: fn_800CA3D8(p); break; case 10: fn_800CA598(p); break; } }
