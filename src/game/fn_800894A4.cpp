// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0
// ppcdiff-run: PPC_RET=fn_801E1F28=0
#include "port/types.h"
#include "math/vec.h"
// Node matrix: rows of 4 floats, translation in the last row.
struct M4 {
    F32 m[16];
    void SetPos(const Vec3f& p) { m[12] = p.x; m[13] = p.y; m[14] = p.z; }
    Vec3f Xform(const Vec3f& v) const
    {
        float x = v.x, y = v.y, z = v.z;
        return Vec3f(x * m[0] + y * m[4] + z * m[8] + m[12],
                     x * m[1] + y * m[5] + z * m[9] + m[13],
                     x * m[2] + y * m[6] + z * m[10] + m[14]);
    }
};
struct Node { char pad[0x10]; M4 mtx; };
extern "C" {
extern char lbl_803D55F4[];              // level settings
extern char lbl_803D53E4[];              // scene node table
extern char lbl_803552A0[];              // default setting value
Node* fn_801CBA50(char*, char*, int, int);
float fn_801E1E30(char*, const char*, const char*);    // float setting
char* fn_801E1F28(char*);
int fn_8028A9C0(Vec3f*, Vec3f*, Vec3f*, int, float, float, float, float);   // in a1=3 a2=3 a3=3
extern char lbl_80355390[], lbl_80355334[], lbl_8035539C[], lbl_803553A4[], lbl_80355348[];   // setting names
}
// Level light/fog volume from a marker node (named by the level settings): its origin and two points along its
// forward axis at the two configured distances (measured with the node's translation zeroed, which is left that
// way) go to fn_8028A9C0 together with three more settings.
extern "C" void fn_800894A4(void)
{
    char* nm = fn_801E1F28(lbl_803D55F4);
    if (nm == 0) return;
    Node* node = fn_801CBA50(lbl_803D53E4, nm, 0, 0);
    if (node == 0) return;
    float d1 = fn_801E1E30(lbl_803D55F4, lbl_80355390, lbl_803552A0);
    float d2 = fn_801E1E30(lbl_803D55F4, lbl_80355334, lbl_803552A0);
    float a = fn_801E1E30(lbl_803D55F4, lbl_8035539C, lbl_803552A0);
    float b = fn_801E1E30(lbl_803D55F4, lbl_803553A4, lbl_803552A0);
    float c = fn_801E1E30(lbl_803D55F4, lbl_80355348, lbl_803552A0);
    Vec3f zero; Vec3f fwd(0.0f, 0.0f, 1.0f); zero.Set(0.0f, 0.0f, 0.0f);
    M4& m = node->mtx;
    Vec3f p0 = m.Xform(zero);
    m.SetPos(zero);
    Vec3f p1 = m.Xform(fwd * d1);
    Vec3f p2 = m.Xform(fwd * d2);
    fn_8028A9C0(&p0, &p1, &p2, 0, a, b, c, 0.0f);
}
