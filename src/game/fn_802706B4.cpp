#include "port/types.h"
struct Vec3f {
    F32 x, y, z;
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void MirrorX(const Vec3f& o) { Set(-o.x, 0.0f, o.z); }
    void MirrorY(const Vec3f& o) { Set(0.0f, -o.y, o.z); }
};
struct Plane {
    Vec3f n;
    F32 d;
};
struct Quad {
    Vec3f v[4];
    // Rectangle at depth z, half size (x, y)
    void Set(float x, float y, float z)
    {
        v[0].Set(x, y, z);
        v[1].Set(-v[0].x, v[0].y, v[0].z);
        v[2].Set(-v[0].x, -v[0].y, v[0].z);
        v[3].Set(v[0].x, -v[0].y, v[0].z);
    }
};
struct Frustum {
    Plane p[8];
    char pad80[0x100 - 0x80];
    Quad nearQ, farQ, skyQ;
    char pad190[0x1c0 - 0x190];
    S32 fogNear, fogFar;
};
extern "C" {
extern const F32 lbl_80406F88;   // pi / 180
extern const F32 lbl_80406F70;   // pi / 2
float fn_8018D424(float);  // sinf
float fn_8018D25C(float);  // cosf
float fn_8018D500(float);  // tanf
float fn_8018D04C(float);  // atanf
void fn_802709EC(Frustum*, int, float, float);
}
// Sets up the view volume from the clip distances, the vertical field of view (degrees) and the aspect ratio.
extern "C" void fn_802706B4(Frustum* o, float zNear, float zFar, int fog, float fogA, float fogB, float fov, float aspect)
{
    float a = fov * 0.5f;
    float q = lbl_80406F70;
    a *= lbl_80406F88;
    float b = q - a;
    o->p[0].n.Set(0.0f, 0.0f, 1.0f);
    o->p[0].d = zNear;
    o->p[1].n.Set(0.0f, 0.0f, -1.0f);
    o->p[1].d = -zFar;
    o->p[2].n.Set(0.0f, fn_8018D424(b), fn_8018D25C(b));
    o->p[2].d = 0.0f;
    o->p[3].n.MirrorY(o->p[2].n);
    o->p[3].d = 0.0f;
    float h = fn_8018D04C(fn_8018D500(a) * aspect);
    q -= h;
    o->p[4].n.Set(fn_8018D424(q), 0.0f, fn_8018D25C(q));
    o->p[4].d = 0.0f;
    o->p[5].n.MirrorX(o->p[4].n);
    o->p[5].d = 0.0f;
    fn_802709EC(o, fog, fogA, fogB);
    float ty = fn_8018D500(a);
    float tx = fn_8018D500(h);
    float z = -zNear;
    o->nearQ.Set(tx * z, ty * z, z);
    int i = 1;
    if (o->fogNear) i = 6;
    float d = o->p[i].d;
    o->farQ.Set(tx * d, ty * d, d);
    o->skyQ.Set(tx * -10000.0f, ty * -10000.0f, -10000.0f);
}
