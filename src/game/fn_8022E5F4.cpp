#include "port/types.h"
#include "math/vec.h"
struct Bone { char pad[8]; Vec3f pos; Vec3f Pos() const { return pos; } };
struct Part { GP(Bone) bone; char pad[0x48]; };
struct Parts {
    char pad[0x18];
    S32 count;
    S32 cap;
    GP(Part) data;
    int Count() const { return count; }
    Part& At(int i) { return data[i]; }
};
struct Mesh {
    char pad[0xc];
    GP(Parts) parts;
    int Count() const { if (parts) return parts->Count(); return 0; }
    Part& At(int i) { return parts->At(i); }
};
struct Obj {
    char pad[0x20];
    U32 flags;
    char pad24[4];
    Mesh mesh;
    char pad38[0x80 - 0x38];
    Vec3f sum;
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Marks the object as summed and adds up the positions of all parts at +0x80.
extern "C" void fn_8022E5F4(Obj* o)
{
    o->flags |= 2;
    Zero(o->sum);
    int n = o->mesh.Count();
    for (int i = 0; i < n; i++) {
        o->sum += o->mesh.At(i).bone->Pos();
    }
}
