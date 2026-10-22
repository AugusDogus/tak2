#include "port/types.h"
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/0x92600000 PPC_POKE=0x92600080=0x92700000,0x927000f0=0x92710000,0x92600084=0x92720000,0x927000f4=0x92730000,0x927200f0=0x92740000,0x92730008=0x400,0x92740008=0x400,0x92710008=0x400
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/0x92600000 PPC_POKE=0x92600080=0x92700000,0x927000f0=0x92710000,0x92600084=0x92720000,0x927000f4=0x92730000,0x927200f0=0x92740000,0x92730008=0x400,0x92740008=0x400,0x92710008=0x404
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
Mtx33 fn_8020D210(Vec3f* dir, int, int, int);    // look-along matrix
void fn_8010F408(char*, Vec3f*, float);
void fn_8010F474(char*, Vec3f*, float);

extern const F32 lbl_8034727C[], lbl_80347280[], lbl_80347284[], lbl_80347288[], lbl_8034728C[];
}

// Script (thrower, target): jump the thrower to a point in front of the target (distance
// depends on the target model's kind 0x400), then land there.
extern "C" void fn_80026E24(char* a, void* b) {
    char* o = (char*)fn_802AB650(a, b);
    char* t = (char*)fn_802AB650(a, b);
    Vec3f v(lbl_8034727C[0], lbl_8034727C[0], lbl_8034727C[0]);
    Vec3f* pv = &v;
    if (F(short, F(char*, F(char*, t, 0x80), 0xf0), 0xa) == 0x400) v.x = lbl_80347280[0];
    else v.x = lbl_80347284[0];
    Vec3f* op = &F(Vec3f, o, 0x34);
    PORT_TEMP0(Vec3f, d);   // passed by address to fn_8020D210 (assigned inside the argument)
    Vec3f w;
    Mtx33 M = fn_8020D210(&(d = *op - F(Vec3f, t, 0x34)), 2, 1, 1);
    w = *pv * M;
    w = w + *op;
    float y = op->y;
    w.y = y;
    fn_8010F408(o, &w, y + lbl_80347288[0]);
    fn_8010F474(o, &w, lbl_8034728C[0]);
    if (F(int, o, 0x32c) == 0xb) F(int, o, 0x32c) = 0xc;
}
