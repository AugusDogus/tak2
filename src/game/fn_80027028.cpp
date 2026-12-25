#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
Mtx33* fn_8020D210(Mtx33*, Vec3f* dir, int, int, int);    // look-along matrix constructor, returns this
void fn_8010F408(char*, Vec3f*, float);
void fn_8010F474(char*, Vec3f*, float);

extern const F32 lbl_80347290[], lbl_80347294[], lbl_80347298[], lbl_8034729C[];
}

// Script (thrower, target): jump the thrower to a point in front of the target, then land.
extern "C" void fn_80027028(char* a, void* b) {
    char* o = (char*)fn_802AB650(a, b);
    Vec3f v;
    Vec3f* pv = &v;
    char* t = (char*)fn_802AB650(a, b);
    Vec3f* op = &F(Vec3f, o, 0x34);
    pv->Set(lbl_80347290[0], lbl_80347290[0], lbl_80347294[0]);
    PORT_TEMP0(Vec3f, d);   // passed by address to fn_8020D210 (assigned inside the argument)
    Vec3f w;
    PORT_TEMP0(Mtx33, M);
    fn_8020D210(&M, &(d = *op - F(Vec3f, t, 0x34)), 2, 1, 1);
    w = *pv * M;
    w = w + *op;
    float y = op->y;
    w.y = y;
    fn_8010F408(o, &w, y + lbl_80347298[0]);
    fn_8010F474(o, &w, lbl_8034729C[0]);
    if (F(int, o, 0x32c) == 0xb) F(int, o, 0x32c) = 0xc;
}
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92600000/0x92700000 PPC_POKE=0x9260032c=0xb
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92600000/0x92700000 PPC_POKE=0x9260032c=0xc PPC_SEEDSTUB=1
