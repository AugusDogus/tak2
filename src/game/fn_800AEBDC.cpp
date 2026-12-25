#include "port/types.h"
extern "C" char lbl_803686E0[];
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void fn_800AEC48(void);
extern "C" void BoneChain__DestroyBase(char*, int);
extern "C" void fn_800AEBDC(char* p, int f) { char* q = PORT_F(GP(char), p, 0x7c); PORT_F(GP(char), p, 0x34) = lbl_803686E0; if (q) delete[] q; char* r = PORT_F(GP(char), p, 0xc0); if (r) ParticleEmitter_Kill(r); fn_800AEC48(); BoneChain__DestroyBase(p, f); }
