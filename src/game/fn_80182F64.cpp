#include "port/types.h"
extern "C" char lbl_80379690[];
extern "C" char CRigidBody__vtable[];
extern "C" void Collider__Destroy(char*, int);
extern "C" void CProtagonist__dtor(char*, int);
extern "C" void CWeapon__dtor(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_80379690; PORT_F(GP(char), p, 0x30) = CRigidBody__vtable; Collider__Destroy(p + 0x190, 0); CProtagonist__dtor(p, f); }
