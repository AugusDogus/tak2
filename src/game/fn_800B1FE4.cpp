#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801E4564=0
struct V3 { S32 x, y, z; };
extern "C" int fn_801E4564(char*);
extern "C" int fn_800B1FE4(char* p) { if (!fn_801E4564(p)) return 0; PORT_F(V3, p, 0x5ec) = PORT_F(V3, p, 0x34); PORT_F(V3, p, 0x5f8) = PORT_F(V3, p, 0x5ec); PORT_F(S32, p, 0x604) = 0; PORT_F(S32, p, 0x608) = 0; PORT_F(S32, p, 0x60c) = 1; return 1; }
