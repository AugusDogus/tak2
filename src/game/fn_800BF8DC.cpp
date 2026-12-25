// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x94c=0x92600000,0x92600928=5,0x9260092c=7,a1+0x950=0x92700000,0x92700928=6
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x94c=0x92600000,0x92600928=4,0x9260092c=5,a1+0x950=0x92700000,0x92700928=5
#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_800B65C8(char*, int);
// The retail frame has room for a 12 to 16 byte local that no code uses; its real type is not known.
extern "C" void fn_800BF8DC(char* p) { Vec3f unused;  if (PORT_F(S32, PORT_F(GP(char), p, 0x94c), 0x928) == 5) { PORT_F(S32, p, 0x944) = 3; fn_800B65C8(p, 0xc); } else { PORT_F(S32, p, 0x944) = 0; fn_800B65C8(p, 0xc); } }
