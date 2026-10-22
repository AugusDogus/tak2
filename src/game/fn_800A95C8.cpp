#include "port/types.h"
struct V3 { F32 x, y, z; };
struct R { S32 on; V3 v; F32 a, b, c; };
extern "C" int fn_800A95C8(char* p, V3* v, F32* a, F32* b, F32* c) { R* r = PORT_F(GP(R), p, 0x410); if (r->on) { *v = r->v; *a = PORT_F(GP(R), p, 0x410)->a; *b = PORT_F(GP(R), p, 0x410)->b; *c = PORT_F(GP(R), p, 0x410)->c; } return PORT_F(GP(R), p, 0x410)->on; }
