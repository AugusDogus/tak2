#include "port/types.h"
extern "C" char lbl_8036DD90[];
extern "C" char lbl_8036DD70[];
extern "C" char lbl_8036DCA0[];
extern "C" char CPickup__vtable[];
extern "C" char gEvents[];
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void CEventDispatcher_SendTo(char*, int, char*, char*, int);
extern "C" void CMover__dtor(char*, int);
extern "C" void CPickup__dtor(char* p, int f) { char* q = PORT_F(GP(char), p, 0x5ec); PORT_F(GP(char), p, 0x190) = lbl_8036DD90; PORT_F(GP(char), p, 0x1ac) = lbl_8036DD70; PORT_F(GP(char), p, 0x4ac) = lbl_8036DCA0; PORT_F(GP(char), p, 0x30) = CPickup__vtable; if (q) ParticleEmitter_Kill(q); int h = PORT_F(S32, p, 0x5cc); if (h) CEventDispatcher_SendTo(gEvents, 0x23, p, p, h); CMover__dtor(p, f); }
