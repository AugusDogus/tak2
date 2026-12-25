#include "port/types.h"
#include "math/vec.h"
struct Item {
    char p0[0x50];
    Vec3f center;
    F32 radius;
    Vec3f box[2];
};
extern "C" void fn_8026FF48(char*, Vec3f*, char*);
extern "C" Vec3f fn_8026FCB8(Vec3f*);
extern "C" void fn_80307B48(char* p, Item* o)
{
    fn_8026FF48(p + 0x14, o->box, (char*)o + 0x10);
    o->center = fn_8026FCB8(o->box);
    o->radius = (o->center - o->box[0]).Length();
}
