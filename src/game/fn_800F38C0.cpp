#include "port/types.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, int, char*, int);
extern "C" void fn_802523D0(char*);
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void fn_800F4164(char*);
extern "C" void fn_800F38C0(char* p) { int z = 0; PORT_F(S32, p, 0x62c) = z; PORT_F(S32, p, 0x654) = z; PORT_F(S32, p, 0x67c) = 1; CEventDispatcher_Send(gEvents, 0x20013, 0, p, 0); fn_802523D0(p); char* q = PORT_F(GP(char), p, 0x704); if (q) { ParticleEmitter_Kill(q); PORT_F(S32, p, 0x704) = z; } fn_800F4164(p); }
