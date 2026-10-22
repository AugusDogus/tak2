#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };
extern "C" F32 lbl_8036016C[];
extern "C" void fn_8009B680(char*);
extern "C" void fn_8020B34C(char*);
extern "C" void fn_8011C064(char*, int, int, int);
extern "C" void fn_8023AF58(char*, float);
extern "C" void fn_8011C600(char* p) { fn_8009B680(PORT_F(GP(char), PORT_F(GP(char), p, 0x21c), 0x64d8)); char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0x21c), 0x64d8); PORT_F(S32, o, 0x5e0) = 1; fn_8020B34C(o); o = PORT_F(GP(char), PORT_F(GP(char), p, 0x21c), 0x64d8); fn_8011C064(p, PORT_F(S32, PORT_F(GP(char), o, 0x5dc), 0x1c), PORT_F(S32, o, 0x600), 0); char* g = PORT_F(GP(char), p, 0x21c); char* m = PORT_F(GP(char), g, 0x5bf8); char* e = (char*)(PORT_F(S32, m, 0x1b0) * 0xd0); e += (int)PORT_F(GP(char), m, 0x1a4); if (!(PORT_F(U32, e, 0) & 4)) { fn_8023AF58(PORT_F(GP(char), g, 0x64d8), lbl_8036016C[0]); PORT_F(S32, PORT_F(GP(char), p, 0x21c), 0x64d8) = 0; } else PORT_F(GP(V), g, 0x64d8)->F(1); }
