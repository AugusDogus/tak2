#include "port/types.h"
#include "game/vtab.h"
struct V3 { S32 x, y, z; };
struct V { char pad[4]; VS1(a) virtual void F(F32*); };
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_800939F8(char*, int);
extern "C" char* fn_8006687C(char*, V3*, char*);
extern "C" void fn_800E11E8(char*, float);
extern "C" void fn_800E144C(char* p) { struct { V3 v; S32 x; F32 h[2]; } f; fn_800939F8(p, 0); f.v = PORT_F(V3, p, 0x34); char* g = fn_8006687C(lbl_80404F64, &f.v, (char*)&f.x + 4); PORT_F(GP(V), g, 0x3f4)->F(&f.h[1]); fn_800E11E8(p, f.h[1] - PORT_F(F32, PORT_F(GP(char), p, 0x9a8), 0x28)); }
