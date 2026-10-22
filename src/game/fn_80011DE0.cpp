#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_80207CA4(int id, void* rec, void* p2, void* p3, Vec3f* pos, Vec3f* v1, Vec3f* v2, void* p7);  // record lookup
}
struct Info { U32 kind; };
struct Rec { GP(Info) info; };

// Script (id): record id, its kind, its position and its second vector.
extern "C" void fn_80011DE0(char* a, void* b) {
    int id = fn_802AB650(a, b);
    Vec3f pos, v1, v2;
    Rec* rec;
    int p2, p3, p7;
    fn_80207CA4(id, &rec, &p2, &p3, &pos, &v1, &v2, &p7);
    fn_802AB564(a, b, (int)rec);
    fn_802AB564(a, b, rec->info->kind);
    Vec3f* pp = &pos;
    fn_802AB5A4(a, b, pp->x);
    fn_802AB5A4(a, b, pp->y);
    fn_802AB5A4(a, b, pp->z);
    fn_802AB5A4(a, b, v1.x);
    fn_802AB5A4(a, b, v1.y);
    fn_802AB5A4(a, b, v1.z);
}
