#include "port/types.h"
#include "math/vec.h"
struct Mtx44 { F32 m[16]; void SetPos(const Vec3f& v) { m[12] = v.x; m[13] = v.y; m[14] = v.z; } };
extern "C" {
extern char gAttrReader[];
extern char gDataPath[];
extern char lbl_803552A0[], lbl_80355334[], lbl_80355340[], lbl_80355348[], lbl_80355354[], lbl_80355364[], lbl_80355370[], lbl_8035537C[];
char* fn_801E1F28(char*);
char* fn_801CBA50(char*, char*, int, int);
float Attr_ReadFloat(char*, char*, char*);
int fn_80288AD0(Vec3f*, int, int, int, float, float, float, float, float, float, float);
}
// Row vector times a 4x4 matrix (with translation row).
static inline Vec3f Xform(const Vec3f& v, const Mtx44& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
// Wave emitter: load its model (translation cleared), read the wave parameters and start it one
// "strength" along the model's z axis (owns its literals).
extern "C" void EnvLoad_GlobalWind(void)
{
    char* f = fn_801E1F28(gAttrReader);
    if (!f) return;
    char* c = fn_801CBA50(gDataPath, f, 0, 0);
    if (!c) return;
    float str = Attr_ReadFloat(gAttrReader, lbl_80355334, lbl_803552A0);
    float len = Attr_ReadFloat(gAttrReader, lbl_80355334, lbl_803552A0);
    float damp = Attr_ReadFloat(gAttrReader, lbl_80355340, lbl_803552A0);
    float life = Attr_ReadFloat(gAttrReader, lbl_80355348, lbl_803552A0);
    float a0 = Attr_ReadFloat(gAttrReader, lbl_80355354, lbl_803552A0);
    float ai = Attr_ReadFloat(gAttrReader, lbl_80355364, lbl_803552A0);
    float amin = Attr_ReadFloat(gAttrReader, lbl_80355370, lbl_803552A0);
    float amax = Attr_ReadFloat(gAttrReader, lbl_8035537C, lbl_803552A0);
    Vec3f zero, up; up.Set(0.0f, 0.0f, 1.0f); zero.Set(0.0f, 0.0f, 0.0f); Mtx44* M = (Mtx44*)(c + 0x10); M->SetPos(zero); Vec3f p = Xform(up * len, *M);
    fn_80288AD0(&p, 0, 0, 0, str, a0, ai, amin, amax, damp, life);
}
