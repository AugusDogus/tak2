// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-plain: off random inputs alias self, the player and the sample arrays; the steered runs cover the paths
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/rayhit.h"
extern "C" {
extern float lbl_80365BBC[], lbl_80365BB8[], lbl_80365BC0[], lbl_80365BC4[], lbl_80365BC8[];
extern S32 lbl_80405BB0;
extern GP(char) lbl_8040513C;
extern char lbl_80365BB0[];
extern Vec3f lbl_803BF7AC;
Vec3f* fn_80171310(Vec3f* out, char*, int);   // out pointer like its definition (was declared returning by value; host ABI, 2026-10-07)
int fn_80171538(char*, Vec3f*, Vec3f*, HitRec*, F32*, int);   // in a2=3 a3=3 out a4=17 a5=1
char* fn_80149DAC(char*, int);
int fn_80190C20(const char*, const char*);
}

// Ground-contact fan for the player: from the facing frame (player matrix rows) cast seven short two-sided probes along the -forward
// direction, one per sample (+0xca0 distances, +0xbf8 normals, +0xc4c points); the normals of the hits beyond the 3rd sample whose
// distance is below the limit are averaged and normalised into +0xcbc.
extern "C" void fn_801742F0(char* self) {
    if (lbl_80405BB0 == 0) lbl_80405BB0 = 1;
    char* P = F(char*, self, 0);
    F32* M = (F32*)(P + 0x40);
    Vec3f a(M[0], M[1], M[2]);
    Vec3f b(M[3], M[4], M[5]);
    Vec3f c(M[6], M[7], M[8]);
    float f31 = lbl_80365BB8[0];
    lbl_803BF7AC.x = f31; lbl_803BF7AC.z = f31; lbl_803BF7AC.y = f31;
    int inactive = (F(int, self, 0x954) == 0);
    b = Vec3f(M[3], M[4], M[5]);
    Vec3f T;
    fn_80171310(&T, self, 0);
    (void)T;
    a = Vec3f(F(float, self, 0xbec), F(float, self, 0xbf0), f31);
    {
        char* PP = F(char*, self, 0);
        F32* MM = (F32*)(PP + 0x40);
        PORT_TEMP0(Vec3f, w);
        float t = a.y * MM[3];
        w.x = a.x * MM[0] + t;
        float u = a.y * MM[4];
        w.y = a.x * MM[1] + u;
        float v = a.y * MM[5];
        w.z = a.x * MM[2] + v;
        a = w;
    }
    if (inactive) a.y = f31;
    PORT_TEMP0(Vec3f, sq);
    sq.y = a.y * a.y; sq.z = a.z * a.z; sq.x = a.x * a.x;
    if ((sq.x + sq.y) + sq.z == f31) {
        F32* M2 = (F32*)(F(char*, self, 0) + 0x40);
        a = Vec3f(M2[0], M2[1], M2[2]);
    }
    a = Vec3f(-a.x, -a.y, -a.z);
    PORT_TEMP0(Vec3f, sq2);
    sq2.y = a.y * a.y; sq2.z = a.z * a.z; sq2.x = a.x * a.x;
    float len = fn_8018CF54((sq2.x + sq2.y) + sq2.z);
    float inv = lbl_80365BBC[0] / len;
    PORT_TEMP0(Vec3f, n);
    n.x = a.x * inv; n.z = a.z * inv; n.y = a.y * inv;
    a = n;
    F(Vec3f, self, 0xcd4) = a;
    F(Vec3f, self, 0xcc8) = b;
    F(int, self, 0x968) = 0;
    float k1 = lbl_80365BC0[0];
    PORT_TEMP0(Vec3f, a1);
    a1.x = a.x * k1; a1.y = a.y * k1; a1.z = a.z * k1;
    a = a1;
    float k2 = lbl_80365BC4[0];
    f31 = lbl_80365BC8[0];
    PORT_TEMP0(Vec3f, a2);
    a2.y = a.y * k2; a2.x = a.x * k2; a2.z = a.z * k2;
    char* PW = F(char*, self, 0);
    c = Vec3f(F(float, PW, 0x34) - a2.x, F(float, PW, 0x38) - a2.y, F(float, PW, 0x3c) - a2.z);
    HitRec rec;
    rec.sub = 0;
    for (int i = 0; i < 7; i++) {
        Vec3f A = c;
        Vec3f B = b;
        float outT;
        if (fn_80171538(self, &A, &B, &rec, &outT, 0)) {
            F(Vec3f, self, 0xbf8 + i * 0xc) = rec.nrm;
            F(float, self, 0xca0 + i * 4) = outT;
            F(Vec3f, self, 0xc4c + i * 0xc) = rec.pos;
            char* t = fn_80149DAC(lbl_8040513C, rec.surf);
            if (t != 0 && fn_80190C20(t, lbl_80365BB0) == 0) F(int, self, 0x968) = 1;
        } else {
            F(float, self, 0xca0 + i * 4) = f31;
        }
        PORT_TEMP0(Vec3f, cn);
        cn.y = c.y + a.y; cn.z = c.z + a.z; cn.x = c.x + a.x;
        c = cn;
    }
    lbl_803BF7AC.x = lbl_80365BB8[0]; lbl_803BF7AC.z = lbl_80365BB8[0]; lbl_803BF7AC.y = lbl_80365BB8[0];
    int cnt = 0;
    for (int i = 0; i < 7; i++) {
        if (i > 2 && !OGe(F(float, self, 0xca0 + i * 4), f31)) {
            cnt++;
            PORT_TEMP0(Vec3f, s);
            s.y = lbl_803BF7AC.y + F(float, self, 0xbf8 + i * 0xc + 4);
            s.z = lbl_803BF7AC.z + F(float, self, 0xbf8 + i * 0xc + 8);
            s.x = lbl_803BF7AC.x + F(float, self, 0xbf8 + i * 0xc);
            lbl_803BF7AC = s;
        }
    }
    if (cnt > 0) {
        float f31b = lbl_80365BBC[0];
        float k = f31b / (float)cnt;
        F(Vec3f, self, 0xcbc) = lbl_803BF7AC;
        PORT_TEMP0(Vec3f, m);
        m.x = F(float, self, 0xcbc) * k; m.y = F(float, self, 0xcc0) * k; m.z = F(float, self, 0xcc4) * k;
        F(Vec3f, self, 0xcbc) = m;
        PORT_TEMP0(Vec3f, sq3);
        sq3.x = F(float, self, 0xcbc) * F(float, self, 0xcbc);
        sq3.y = F(float, self, 0xcc0) * F(float, self, 0xcc0);
        sq3.z = F(float, self, 0xcc4) * F(float, self, 0xcc4);
        float inv3 = f31b / fn_8018CF54((sq3.x + sq3.y) + sq3.z);
        PORT_TEMP0(Vec3f, m2);
        m2.x = F(float, self, 0xcbc) * inv3; m2.z = F(float, self, 0xcc4) * inv3; m2.y = F(float, self, 0xcc0) * inv3;
        F(Vec3f, self, 0xcbc) = m2;
    }
}
