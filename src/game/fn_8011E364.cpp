#include "port/types.h"
#include "math/vec.h"
struct Row { F32 x, y, z, w; };
struct Mat { Row r[4]; Vec3f Pos() const { return Vec3f(r[3].x, r[3].y, r[3].z); } };
struct Node { char pad[0x10]; Mat m; };
struct Inst { char pad[0x30]; GP(Node) node; };
extern "C" Inst* fn_800863A8(char*, int);
extern "C" Vec3f* fn_8011E364(Vec3f* out, char* q)
{
    Inst* r = fn_800863A8(q + 0x50, 1);
    Vec3f t;
    if (r) t = r->node->m.Pos();
    *out = t;
    return out;
}
