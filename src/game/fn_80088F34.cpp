#include "port/types.h"
#include "math/vec.h"
// Node matrix: rows of 4 floats, translation in the last row.
struct M4 {
    F32 m[16];
    Vec3f Fwd() const { return Vec3f(m[8], m[9], m[10]); }
    Vec3f Xform(const Vec3f& v) const
    {
        float x = v.x, y = v.y, z = v.z;
        return Vec3f(x * m[0] + y * m[4] + z * m[8] + m[12],
                     x * m[1] + y * m[5] + z * m[9] + m[13],
                     x * m[2] + y * m[6] + z * m[10] + m[14]);
    }
};
struct Node { char pad[0x10]; M4 mtx; };
struct Globals {
    char pad[0x54];
    Vec3f startPos[2];
    F32 startYaw[2];
};
extern "C" {
extern char gAttrReader[];              // level settings
extern char gDataPath[];              // scene node table
extern char lbl_80355318[];              // setting name
extern char lbl_803552A0[];              // its default
extern GP(Globals) gWorld;         // game globals
float acosf(float);                // acos
Node* fn_801CBA50(char*, char*, int, int);
int Attr_ReadInt(char*, const char*, const char*);
char* fn_801E1F28(char*);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float Acos(float c)
{
    if (!(c >= -1.0f)) c = -1.0f;
    if (!(c <= 1.0f)) c = 1.0f;
    return acosf(c);
}
// Reads a start marker: the scene node named by the level settings gives a position (its origin) and a heading (the
// angle of its flattened forward axis from +z, negative when it points to -x), stored in the game globals' start
// slot 0 or 1 chosen by a setting.
extern "C" void EnvLoad_StartPos(void)
{
    char* nm = fn_801E1F28(gAttrReader);
    if (nm == 0) return;
    Node* node = fn_801CBA50(gDataPath, nm, 0, 0);
    if (node == 0) return;
    Vec3f zero(0.0f, 0.0f, 0.0f);
    Vec3f dir;
    Vec3f fwd(0.0f, 0.0f, 1.0f);
    M4& m = node->mtx;
    Vec3f pos = m.Xform(zero);
    dir = m.Fwd();
    SetY(dir, 0.0f);
    if (!(LenSq(dir) >= 0.00001f)) dir.Set(0.0f, 0.0f, 1.0f);
    NormFast(dir);
    int i = Attr_ReadInt(gAttrReader, lbl_80355318, lbl_803552A0);
    if (i > 1) i = 0;
    Globals* g = gWorld;
    g->startPos[i] = pos;
    g->startYaw[i] = Acos(Dot(dir, fwd));
    if (!(dir.x >= 0.0f)) gWorld->startYaw[i] = -gWorld->startYaw[i];
}
