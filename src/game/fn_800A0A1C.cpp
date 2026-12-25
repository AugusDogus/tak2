#include "port/types.h"
extern "C" char lbl_803692A8[];
extern "C" char CShatterPieces__vtable[];
extern "C" char lbl_80379690[];
extern "C" char CRigidBody__vtable[];
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void Collider__Destroy(char*, int);
extern "C" void CProtagonist__dtor(char*, int);
extern "C" void CShatterPieces__dtor(char* p, int f) { char* q = PORT_F(GP(char), p, 0x36c); PORT_F(GP(char), p, 0x190) = lbl_803692A8; PORT_F(GP(char), p, 0x30) = CShatterPieces__vtable; if (q) ParticleEmitter_Kill(q); PORT_F(GP(char), p, 0x190) = lbl_80379690; PORT_F(GP(char), p, 0x30) = CRigidBody__vtable; Collider__Destroy(p + 0x190, 0); CProtagonist__dtor(p, f); }
