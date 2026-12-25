#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_803D5340[];
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_802AB73C(void*, void*, S32*);
void fn_801BB9E0(void*);
void fn_801BBA44(void*);

extern S32 lbl_80405F88;              // random seed
int fn_801CDEFC(S32*, int, int);      // random int in [lo, hi] (ppcdiff: returns a2..a3)
}
static inline float GX(Vec3f v) { return v.x; }
static inline float GY(Vec3f v) { return v.y; }
static inline float GZ(Vec3f v) { return v.z; }

// Script (p0, p1, p2, -, -, -, index): push one of the non-zero points p0..p2 (by index, or a
// random one), or the caller's position if all are zero.
extern "C" void fn_8001DC14(char* a, void* b) {
    Vec3f v[3];
    char* self = F(char*, a, 0xc8);
    int n = 0;
    Vec3f* p0 = PORT_PTR(Vec3f, fn_802AB650(a, b));
    Vec3f* p1 = PORT_PTR(Vec3f, fn_802AB650(a, b));
    Vec3f* p2 = PORT_PTR(Vec3f, fn_802AB650(a, b));
    fn_802AB6B8(a, b);
    fn_802AB6B8(a, b);
    fn_802AB6B8(a, b);
    int idx = fn_802AB650(a, b);
    if (p0->x + p0->y + p0->z != 0.0f) { v[0].Set(p0->x, p0->y, p0->z); n++; }
    if (p1->x + p1->y + p1->z != 0.0f) { v[1].Set(p1->x, p1->y, p1->z); n++; }
    if (p2->x + p2->y + p2->z != 0.0f) { v[2].Set(p2->x, p2->y, p2->z); n++; }
    Vec3f s;
    float x, y, z;
    if (n <= 0) {
        s = F(Vec3f, self, 0x34);
        x = s.x; y = s.y; z = s.z;
    } else if (idx > 0 && idx < n) {
        int i = idx % n;
        x = GX(v[i]);
        y = GY(v[i]);
        z = GZ(v[i]);
    } else {
        int i = fn_801CDEFC(&lbl_80405F88, 0, n - 1);
        x = GX(v[i]);
        y = GY(v[i]);
        z = GZ(v[i]);
    }
    fn_802AB5A4(a, b, x);
    fn_802AB5A4(a, b, y);
    fn_802AB5A4(a, b, z);
}
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x3f800000,0x92500038=0x40000000,0x9250003c=0x40400000,0x92600000=0x3f800000,0x92600004=0,0x92600008=0,0x92610000=0,0x92610004=0x40000000,0x92610008=0,0x92620000=0,0x92620004=0,0x92620008=0 PPC_RETSEQ=fn_802AB650=0x92600000/0x92610000/0x92620000/1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x3f800000,0x92500038=0x40000000,0x9250003c=0x40400000,0x92600000=0x3f800000,0x92600004=0,0x92600008=0,0x92610000=0,0x92610004=0x40000000,0x92610008=0,0x92620000=0,0x92620004=0,0x92620008=0 PPC_RETSEQ=fn_802AB650=0x92600000/0x92610000/0x92620000/0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x3f800000,0x92500038=0x40000000,0x9250003c=0x40400000,0x92600000=0x3f800000,0x92600004=0,0x92600008=0,0x92610000=0,0x92610004=0x40000000,0x92610008=0,0x92620000=0,0x92620004=0,0x92620008=0 PPC_RETSEQ=fn_802AB650=0x92600000/0x92610000/0x92620000/5
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x3f800000,0x92500038=0x40000000,0x9250003c=0x40400000,0x92600000=0x3f800000,0x92600004=0,0x92600008=0,0x92610000=0,0x92610004=0x40000000,0x92610008=0,0x92620000=0,0x92620004=0,0x92620008=0,0x92600000=0,0x92610004=0 PPC_RETSEQ=fn_802AB650=0x92600000/0x92610000/0x92620000/1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x3f800000,0x92500038=0x40000000,0x9250003c=0x40400000,0x92600000=0x3f800000,0x92600004=0,0x92600008=0,0x92610000=0,0x92610004=0x40000000,0x92610008=0,0x92620000=0,0x92620004=0,0x92620008=0,0x92620008=0x3f800000 PPC_RETSEQ=fn_802AB650=0x92600000/0x92610000/0x92620000/2
