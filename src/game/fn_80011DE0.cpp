#include "port/types.h"
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void Simple__GetWeaponHitInfo(int id, void* rec, void* p2, void* p3, Vec3f* pos, Vec3f* v1, Vec3f* v2, void* p7);  // record lookup
}
struct Info { U32 kind; };
struct Rec { GP(Info) info; };

// Script (id): record id, its kind, its position and its second vector.
extern "C" void Simple__GetWeaponHitMessageInfo(char* a, void* b) {
    int id = ts_PopInt(a, b);
    Vec3f pos, v1, v2;
    Rec* rec;
    int p2, p3, p7;
    Simple__GetWeaponHitInfo(id, &rec, &p2, &p3, &pos, &v1, &v2, &p7);
    ts_PushInt(a, b, (int)rec);
    ts_PushInt(a, b, rec->info->kind);
    Vec3f* pp = &pos;
    ts_PushFloat(a, b, pp->x);
    ts_PushFloat(a, b, pp->y);
    ts_PushFloat(a, b, pp->z);
    ts_PushFloat(a, b, v1.x);
    ts_PushFloat(a, b, v1.y);
    ts_PushFloat(a, b, v1.z);
}
