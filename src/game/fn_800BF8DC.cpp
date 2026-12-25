#include "port/types.h"
#include "math/vec.h"
extern "C" void CEnemy_SetState(char*, int);
// The retail frame has room for a 12 to 16 byte local that no code uses; its real type is not known.
extern "C" void fn_800BF8DC(char* p) { Vec3f unused;  if (PORT_F(S32, PORT_F(GP(char), p, 0x94c), 0x928) == 5) { PORT_F(S32, p, 0x944) = 3; CEnemy_SetState(p, 0xc); } else { PORT_F(S32, p, 0x944) = 0; CEnemy_SetState(p, 0xc); } }
