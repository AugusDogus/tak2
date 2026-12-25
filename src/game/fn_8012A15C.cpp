#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(char*); };
extern "C" U32 kClass_Mover[];
extern "C" U32 kClass_Catapult[];
extern "C" int fn_8012A15C(char* p, char* o) { PORT_F(GP(char), p, 0x538) = o; if (o) { U32 t = PORT_F(U32, o, 0); if ((t & kClass_Mover[1]) == kClass_Mover[0]) { PORT_F(S32, p, 0x53c) = 1; PORT_F(S32, p, 0x540) = 0; } else if ((t & kClass_Catapult[1]) == kClass_Catapult[0]) { PORT_F(S32, p, 0x540) = 1; PORT_F(S32, p, 0x53c) = 0; } PORT_F(U32, PORT_F(GP(char), p, 0x538), 0x10c) |= 0x10000; } else { PORT_F(GP(char), p, 0x540) = o; PORT_F(GP(char), p, 0x53c) = o; } if (!PORT_F(GP(char), p, 0x538)) PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3d8)->F(p + 0x538); return 1; }
