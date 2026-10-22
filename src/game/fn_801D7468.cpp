#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_80405F88[4];   // random number generator object
char* fn_802AB73C(void* o, int ch, S32* own);
float fn_801CDFCC(void* rng, float a, float b);
void fn_8028D774(char* name, Vec3f* pos, Vec3f* dir, int a, int b, int c, float f1, float f2, float f3, float f4, int e, int f, int g, int h);
void fn_801BBA44(void* p);   // operator delete[]
}
// Spawns the effect named by the channel argument at a random point inside the owner's bounding box (+0x80 block: min at +0x60, max at +0x6c).
extern "C" void fn_801D7468(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* blk = PORT_F(char*, o, 0xc8);
    Vec3f hi = PORT_F(Vec3f, PORT_F(char*, blk, 0x80), 0x6c);
    Vec3f lo = PORT_F(Vec3f, PORT_F(char*, blk, 0x80), 0x60);
    Vec3f sum = hi + lo;
    Vec3f c = sum * 0.5f;
    Vec3f hi2 = PORT_F(Vec3f, PORT_F(char*, blk, 0x80), 0x6c);
    Vec3f lo2 = PORT_F(Vec3f, PORT_F(char*, blk, 0x80), 0x60);
    Vec3f diff = hi2 - lo2;
    Vec3f h = diff * 0.25f;
    float rx = fn_801CDFCC(lbl_80405F88, -h.x, h.x);
    float ry = fn_801CDFCC(lbl_80405F88, -h.y, h.y);
    float rz = fn_801CDFCC(lbl_80405F88, -h.z, h.z);
    Vec3f r(rx, ry, rz);
    Vec3f pos = c + r;
    c = pos;
    fn_8028D774(name, &c, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    if (own && name) fn_801BBA44(name);
}
