#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000 PPC_RETFSEQ=fn_802AB6B8=1.0/2.0/3.0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x80=0x92000000 PPC_RETFSEQ=fn_802AB6B8=0.5/-1.0/2.0
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);          // pop a float argument of the script call
}
// Equivalent (61%): the original reloads the += result for its returned copy and orders the matrix product differently.
// Script "target offset" on the player: pops a vector (x, y, z) into +0x1d0, rotates it into the player's frame
// (+0x40) and adds the position (+0x34).
extern "C" void fn_801156F4(char* o, void* args)
{
    Vec3f* t = &F(Vec3f, o, 0x1d0);
    t->z = fn_802AB6B8(F(GP(char), o, 0x80), args);
    t->y = fn_802AB6B8(F(GP(char), o, 0x80), args);
    t->x = fn_802AB6B8(F(GP(char), o, 0x80), args);
    *t = *t * F(Mtx33, o, 0x40);
    *t += F(Vec3f, o, 0x34);
}
