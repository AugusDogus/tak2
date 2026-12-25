#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_803466B4[];        // 1.0f
#define VEC_ONE lbl_803466B4[0]
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;                // random seed
extern const F32 lbl_803466B8[];            // 5.0f
extern F32 lbl_803466BC[];            // -1.0f
extern F32 lbl_803466C0[];            // 10.0f
int ts_PopInt(void*, void*);
float RandRange(S32* seed, float lo, float hi);    // random float in [lo, hi]
void Simple__GetWeaponHitInfo(int id, void* rec, void* p2, void* p3, Vec3f* pos, Vec3f* v1, Vec3f* v2, void* p7);  // record lookup
void fn_8009BF00(Vec3f* start, Vec3f* vel, int, int, float);
}

// Script (id): launch the caller's +0x408 effect from record id's position, one unit towards
// the record's object, with velocity (rand(-1, 1), 5, rand(-1, 1)).
extern "C" void Pickup__SpawnFeatherFromWeaponHit(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    int id = ts_PopInt(a, b);
    Vec3f d, start, pos, v1, v2;
    int r0, r1, r7;
    char* obj;
    Simple__GetWeaponHitInfo(id, &r0, &r1, &obj, &pos, &v1, &v2, &r7);
    d = F(Vec3f, obj, 0x34) - pos;
    d.Normalize();
    Vec3f* pd = &d;
    start = pos + *pd;
    *pd = *pd + *pd;
    pd->y = lbl_803466B8[0];
    d.x = RandRange(&lbl_80405F88, lbl_803466BC[0], lbl_803466B4[0]);
    pd->z = RandRange(&lbl_80405F88, lbl_803466BC[0], lbl_803466B4[0]);
    fn_8009BF00(&start, pd, F(int, self, 0x408), -1, lbl_803466C0[0]);
}
