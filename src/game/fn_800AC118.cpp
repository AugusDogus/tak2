#include "port/types.h"
extern "C" char lbl_803697B0[];
extern "C" char lbl_80369790[];
extern "C" char CVolTrigger__vtable[];
extern "C" void SfxLoop_Stop(char*);
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void SwooshGenerator__Remove(char*);
extern "C" void CSimple__dtor(char*, int);
extern "C" void CVolTrigger__dtor(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_803697B0; PORT_F(GP(char), p, 0x1ac) = lbl_80369790; PORT_F(GP(char), p, 0x30) = CVolTrigger__vtable; SfxLoop_Stop(p + 0x448); if (PORT_F(GP(char), p, 0x424)) ParticleEmitter_Kill(PORT_F(GP(char), p, 0x424)); if (PORT_F(GP(char), p, 0x420)) ParticleEmitter_Kill(PORT_F(GP(char), p, 0x420)); if (PORT_F(GP(char), p, 0x428)) SwooshGenerator__Remove(PORT_F(GP(char), p, 0x428)); CSimple__dtor(p, f); }
