// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-plain: off random inputs alias self, the point records and the inputs
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern const float lbl_8035B660[], lbl_8035B664[], lbl_8035B668[], lbl_8035B66C[], lbl_8035B678[], lbl_8035B67C[];
extern F32 lbl_80406F68;
extern char lbl_8035B64C[];
void* fn_801BB95C(int);
float fn_8018C24C(float, float);
int fn_80293088(const char*, char*, char*, int, int, int, int, int, int);
}

// Set up a straight rail from a to b for the object: store the endpoints (b defaults to a plus a fixed offset when b.x == 0), spread the
// n point records (+0xc, 0x34 bytes each) evenly between them with the end margin of the last record's extent (+0xd8->+0xac), collect the
// bounding box (+0x1c/+0x28) and a copy of the points (+0x7c), derive length (+0xa8) and heading (+0xac), and spawn the marker at +0xbc.
extern "C" void fn_800AEEE8(char* self, Vec3f* a, Vec3f* b) {
    F(Vec3f, self, 0x90) = *a;
    F(Vec3f, self, 0x9c) = *b;
    if (F(float, self, 0x9c) == lbl_8035B660[0]) {
        F(Vec3f, self, 0x9c) = F(Vec3f, self, 0x90);
        F(float, self, 0x9c) = F(float, self, 0x9c) + lbl_8035B664[0];
        F(float, self, 0xa0) = F(float, self, 0xa0) - lbl_8035B668[0];
    }
    int n = F(int, self, 8);
    char* recs = F(char*, self, 0xc);
    float f31 = F(float, F(char*, F(char*, recs + (n - 1) * 0x34, 0), 0xd8), 0xac);
    Vec3f A = F(Vec3f, self, 0x90), B = F(Vec3f, self, 0x9c);
    Vec3f raw(B.x - A.x, B.y - A.y, B.z - A.z);
    Vec3f dir = raw;
    PORT_TEMP0(Vec3f, sq);
    sq.x = dir.x * dir.x; sq.y = dir.y * dir.y; sq.z = dir.z * dir.z;
    float len = fn_8018CF54((sq.x + sq.y) + sq.z);
    if (!IsZero(len, lbl_8035B66C[0])) {
        float inv = lbl_8035B66C[0] / len;
        PORT_TEMP0(Vec3f, nv);
        nv.x = dir.x * inv; nv.z = dir.z * inv; nv.y = dir.y * inv;
        dir = nv;
    }
    PORT_TEMP0(Vec3f, pad);
    pad.x = dir.x * f31; pad.y = dir.y * f31; pad.z = dir.z * f31;
    PORT_TEMP0(Vec3f, E);
    E.x = raw.x - pad.x; E.y = raw.y - pad.y; E.z = raw.z - pad.z;
    float f8 = lbl_8035B66C[0] / (float)(n - 2);
    Vec3f step(E.x * f8, E.y * f8, E.z * f8);
    Vec3f P = A;
    for (int i = 0; i < F(int, self, 8) - 1; i++) {
        F(Vec3f, F(char*, self, 0xc) + i * 0x34, 0x28) = P;
        PORT_TEMP0(Vec3f, np);
        np.y = P.y + step.y; np.z = P.z + step.z; np.x = P.x + step.x;
        P = np;
    }
    recs = F(char*, self, 0xc);
    F(Vec3f, recs + (F(int, self, 8) - 1) * 0x34, 0x28) = F(Vec3f, self, 0x9c);
    recs = F(char*, self, 0xc);
    F(Vec3f, self, 0x1c) = F(Vec3f, recs, 0x28);
    recs = F(char*, self, 0xc);
    F(Vec3f, self, 0x28) = F(Vec3f, recs, 0x28);
    for (int i = 1; i < F(int, self, 8); i++) {
        char* r = F(char*, self, 0xc) + i * 0x34 + 0x28;
        float mx = F(float, self, 0x1c), my = F(float, self, 0x20), mz = F(float, self, 0x24);
        if (!OGe(F(float, r, 0), mx)) mx = F(float, r, 0);
        if (!OGe(F(float, r, 4), my)) my = F(float, r, 4);
        if (!OGe(F(float, r, 8), mz)) mz = F(float, r, 8);
        F(Vec3f, self, 0x1c) = Vec3f(mx, my, mz);
        float Mx = F(float, self, 0x28), My = F(float, self, 0x2c), Mz = F(float, self, 0x30);
        if (!OLe(F(float, r, 0), Mx)) Mx = F(float, r, 0);
        if (!OLe(F(float, r, 4), My)) My = F(float, r, 4);
        if (!OLe(F(float, r, 8), Mz)) Mz = F(float, r, 8);
        F(Vec3f, self, 0x28) = Vec3f(Mx, My, Mz);
    }
    int cnt = F(int, self, 8);
    Vec3f* arr = (Vec3f*)fn_801BB95C(cnt * 12);
    F(Vec3f*, self, 0x7c) = arr;
    for (int i = 0; i < F(int, self, 8); i++) F(Vec3f*, self, 0x7c)[i] = F(Vec3f, F(char*, self, 0xc) + i * 0x34, 0x28);
    Vec3f d3(F(float, self, 0x9c) - F(float, self, 0x90), F(float, self, 0xa0) - F(float, self, 0x94), F(float, self, 0xa4) - F(float, self, 0x98));
    PORT_TEMP0(Vec3f, s3);
    s3.x = d3.x * d3.x; s3.y = d3.y * d3.y; s3.z = d3.z * d3.z;
    F(float, self, 0xa8) = fn_8018CF54((s3.x + s3.y) + s3.z);
    float dz = F(float, self, 0xa4) - F(float, self, 0x98);
    float dx = F(float, self, 0x9c) - F(float, self, 0x90);
    float ang;
    if (dz == lbl_8035B678[0]) {
        if (dx == lbl_8035B678[0]) ang = lbl_8035B678[0];
        else if (!OLe(dx, lbl_8035B678[0])) ang = lbl_80406F68 * lbl_8035B67C[0];
        else ang = -lbl_80406F68 * lbl_8035B67C[0];
    } else ang = fn_8018C24C(dx, dz);
    F(float, self, 0xac) = ang;
    float v = F(float, self, 0xbc);
    if (OLt(v, lbl_8035B678[0]) || !OLe(v, lbl_8035B66C[0])) F(float, self, 0xbc) = lbl_8035B678[0];
    float t = F(float, self, 0xbc);
    if (t != lbl_8035B678[0]) {
        Vec3f A2 = F(Vec3f, self, 0x90), B2 = F(Vec3f, self, 0x9c);
        Vec3f d(B2.x - A2.x, B2.y - A2.y, B2.z - A2.z);
        Vec3f s(d.x * t, d.y * t, d.z * t);
        Vec3f Pm(A2.x + s.x, A2.y + s.y, A2.z + s.z);
        F(Vec3f, self, 0xc4) = Pm;
        F(int, self, 0xc0) = fn_80293088(lbl_8035B64C, self + 0xc4, 0, 0, 0, 0, 0, 0, -1);
    }
}
