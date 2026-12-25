#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
extern char gEvents[];
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopString(void*, void*, S32*);
void Heap_Delete(void*);
void Heap_DeleteArray(void*);

extern S32 lbl_80405F88;              // random seed
int Rand__RangeInt(S32*, int, int);      // random int in [lo, hi] (ppcdiff: returns a2..a3)
}
static inline float GX(Vec3f v) { return v.x; }
static inline float GY(Vec3f v) { return v.y; }
static inline float GZ(Vec3f v) { return v.z; }

// Script (p0, p1, p2, -, -, -, index): push one of the non-zero points p0..p2 (by index, or a
// random one), or the caller's position if all are zero.
extern "C" void SpawnGenerator__GetSpawnPoint(char* a, void* b) {
    Vec3f v[3];
    char* self = F(char*, a, 0xc8);
    int n = 0;
    Vec3f* p0 = PORT_PTR(Vec3f, ts_PopInt(a, b));
    Vec3f* p1 = PORT_PTR(Vec3f, ts_PopInt(a, b));
    Vec3f* p2 = PORT_PTR(Vec3f, ts_PopInt(a, b));
    ts_PopFloat(a, b);
    ts_PopFloat(a, b);
    ts_PopFloat(a, b);
    int idx = ts_PopInt(a, b);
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
        int i = Rand__RangeInt(&lbl_80405F88, 0, n - 1);
        x = GX(v[i]);
        y = GY(v[i]);
        z = GZ(v[i]);
    }
    ts_PushFloat(a, b, x);
    ts_PushFloat(a, b, y);
    ts_PushFloat(a, b, z);
}
