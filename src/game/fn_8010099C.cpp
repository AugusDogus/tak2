#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Fr { U8 idx[8]; V3 o; F32 pad; V3 r; };
extern "C" const char lbl_80350008[];
extern "C" F32 lbl_8035F174[];
extern "C" F32 lbl_8035F178[];
extern "C" void fn_8023B958(char*, const char*, U8*);
extern "C" void fn_8023BEE0(V3*, char*, int, V3*);
extern "C" V3* fn_8010099C(V3* out, char* q) { Fr f; fn_8023B958(PORT_F(GP(char), q, 0x34), lbl_80350008, f.idx); f.o.x = lbl_8035F174[0]; f.o.y = lbl_8035F178[0]; f.o.z = lbl_8035F174[0]; fn_8023BEE0(&f.r, PORT_F(GP(char), q, 0x34), f.idx[0], &f.o); *out = f.r; return out; }
