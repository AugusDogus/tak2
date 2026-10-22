// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" void fn_8020B34C(char*);
extern "C" void fn_801E4E8C(char*);
extern "C" void fn_8009AF00(char* p) { if (PORT_F(S32, p, 0x608) || PORT_F(S32, p, 0x618)) { if (!PORT_F(S32, p, 0x24c)) { PORT_F(S32, p, 0x250) = 1; fn_8020B34C(p); } } else fn_801E4E8C(p); }
