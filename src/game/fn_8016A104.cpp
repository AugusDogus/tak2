#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" F32 lbl_80365670[];
extern "C" F32 lbl_80365674[];
extern "C" void fn_8016A104(char* p) { char* q = PORT_F(GP(char), p, 0xf0); float s = PORT_F(F32, q, 0xc0); float k = lbl_80365670[0]; if (s > k) s = k; V3 d; float z = lbl_80365674[0]; d.x = z; d.y = z; d.z = -PORT_F(F32, PORT_F(GP(char), q, 0x34c), 0x9c) * s; V3* v = (V3*)(q + 0x118); V3 r; r.x = v->x + d.x; r.y = v->y; r.z = v->z + d.z; *v = r; }
