#include "port/types.h"
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct M4 {
    F32 m[4][4];
    // world point into the frame of an orthonormal matrix
    Vec3f ToLocal(const Vec3f& p) const {
        float x = p.x - m[3][0];
        float y = p.y - m[3][1];
        float z = p.z - m[3][2];
        return Vec3f(x * m[0][0] + y * m[0][1] + z * m[0][2],
                     x * m[1][0] + y * m[1][1] + z * m[1][2],
                     x * m[2][0] + y * m[2][1] + z * m[2][2]);
    }
};
struct Box {
    M4 frame;             // 0x00
    char p40[0xa0 - 0x40];
    Vec3f center;         // 0xa0
    char pac[0xc9 - 0xac];
    U8 id;                // 0xc9
    char pca[0xce - 0xca];
    U8 parent;            // 0xce
    char pcf[0xf0 - 0xcf];
};
struct BoxList { U16 count; char p2[2]; GP(Box) boxes; };
struct Shape { char p0[0x2c]; GP(BoxList) list; };
extern "C" int BoneChain__ClampJointAngles(void*, Box*, Vec3f*);
extern "C" void fn_80241530(void* self, Shape* shape, Box* box, int children, Vec3f* out)
{
    *out = box->frame.ToLocal(box->center);
    if (!(out->x >= 0.0f)) out->x = -out->x;
    if (!(out->y >= 0.0f)) out->y = -out->y;
    if (!(out->z >= 0.0f)) out->z = -out->z;
    BoneChain__ClampJointAngles(self, box, out);
    if (children) {
        Box* b = shape->list->boxes;
        for (int i = 0; i < shape->list->count; i++, b++) {
            if (b->parent == box->id) BoneChain__ClampJointAngles(self, b, out);
        }
    }
    if (!(out->x >= 0.005f)) out->x = 0.005f;
    if (!(out->y >= 0.005f)) out->y = 0.005f;
    if (!(out->z >= 0.005f)) out->z = 0.005f;
}
