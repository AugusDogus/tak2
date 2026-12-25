#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036A378[];
extern char CMissile__vtable[];
extern char lbl_80379690[];
extern char CRigidBody__vtable[];
extern char lbl_803D617C[];
extern GP(char) gShadows;
int fn_802E8364(char*, S32*);
int ParticleEmitter_Kill(char*);
void fn_80278990(char*, char*);
void fn_8007F834(char*);
void Collider__Destroy(char*, int);
void CProtagonist__dtor(char*, int);
}
// Destructor body: release the shadow, the effect and the registered sound, then the bases.
extern "C" void CMissile__dtor(char* o, int flag)
{
    F(char*, o, 0x190) = lbl_8036A378;
    F(char*, o, 0x30) = CMissile__vtable;
    if (F(int, o, 0x3b4)) fn_802E8364(gShadows, &F(int, o, 0x3b4));
    if (F(char*, o, 0x370)) {
        ParticleEmitter_Kill(F(char*, o, 0x370));
        F(char*, o, 0x370) = 0;
    }
    if (F(char*, o, 0x420)) {
        fn_80278990(lbl_803D617C, F(char*, o, 0x420));
        if (F(char*, o, 0x420)) delete F(char*, o, 0x420);
        F(char*, o, 0x420) = 0;
    }
    fn_8007F834(o);
    F(char*, o, 0x190) = lbl_80379690;
    F(char*, o, 0x30) = CRigidBody__vtable;
    Collider__Destroy(o + 0x190, 0);
    CProtagonist__dtor(o, flag);
}
