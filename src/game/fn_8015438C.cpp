#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS7(a) virtual void F(); };
extern "C" char* fn_802A5D44(S32);
extern "C" void fn_80153C80(V*, char*);
extern "C" void fn_8015436C(V*);
extern "C" void fn_8015438C(V* p, S32* d, int save) { if (save) { d[0] = 0; d[1] = 0; ((F32*)d)[2] = PORT_F(F32, p, 0x14); if (PORT_F(GP(char), p, 0xc)) d[0] = PORT_F(S32, PORT_F(GP(char), p, 0xc), 0x108); if (PORT_F(GP(char), p, 0x10)) d[1] = PORT_F(S32, PORT_F(GP(char), p, 0x10), 0x108); } else { PORT_F(F32, p, 0x14) = ((F32*)d)[2]; if (d[0]) PORT_F(GP(char), p, 0xc) = fn_802A5D44(d[0]); if (d[1]) PORT_F(GP(char), p, 0x10) = fn_802A5D44(d[1]); fn_80153C80(p, PORT_F(GP(char), p, 0xc)); p->F(); } fn_8015436C(p); }
