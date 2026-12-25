#include "port/types.h"
struct M { S32 v, m; };
extern "C" M kClass_Simple[];
extern "C" M kClass_Catapult[];
extern "C" char* fn_8011F46C(char* p) { char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x538); if (o) { int t = PORT_F(S32, o, 0); if ((t & kClass_Simple[0].m) == kClass_Simple[0].v) return o + 0x190; if ((t & kClass_Catapult[0].m) == kClass_Catapult[0].v) return PORT_F(GP(char), o, 0x98); } return 0; }
