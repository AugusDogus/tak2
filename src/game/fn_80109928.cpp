// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f000000 PPC_VZERO=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f000000 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0xbf000000 PPC_VZERO=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0xbf000000 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f733333 PPC_VZERO=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f733333 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f000000 PPC_VZERO=1 PPC_ARGS=a2=0x91010100 PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0,a1+0x174=0x91010100
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f000000 PPC_VZERO=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
extern S32 lbl_803C5E5C[], lbl_803C5D3C[];   // {value, mask} pairs: pad state tests
extern char lbl_8035F4DC[];
extern F32 lbl_80406F68;
int fn_802C1648(char*, Vec3f*, Vec3f*);   // out a2=3 a3=3
float fn_8018CF54(float);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_80130734(char*);
void fn_80130B38(char*);
void fn_80146D00(char*, int);
void fn_8011512C(char*, const char*, float, int);
void fn_801187FC(char*, int, int, int, int, int);
void fn_80137EC0(char*, char*, char*);
}
struct Probe { char pad[0x4]; VS1(p) virtual void Test(S32* out); };   // vptr +4, entry 1 (delta at +0x10)

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Wall-contact reaction of a creature (p+0 body, +0xf0 sub-object, +0x15c contact point, +0x174 owner): when the
// contact normal B (from the ray test of a3) is steep enough, orients the body to face away from the wall, moves it
// off the wall by 0.01 and plays the effect; the end always notifies fn_80137EC0.
extern "C" void fn_80109928(char* p, char* a2, char* a3) {
    if ((F(S32, a2, 0) & lbl_803C5E5C[1]) == lbl_803C5E5C[0]) goto done;
    if ((F(S32, a2, 0) & lbl_803C5D3C[1]) == lbl_803C5D3C[0]) goto done;
    {
        PORT_TEMP0(Vec3f, A);
        PORT_TEMP0(Vec3f, B);
        int hit = 0;
        if (fn_802C1648(a3, &A, &B)) hit = B.y > -0.9f;
        if (!hit) goto done;
        if (!(B.y >= 0.9f)) {
            char* body = F(char*, p, 0);
            Vec3f d = F(Vec3f, p, 0x15c) - F(Vec3f, body, 0x374);
            d.y = 0.0f;
            float len = fn_8018CF54(d.x * d.x + 0.0f * 0.0f + d.z * d.z);
            int ok = !IsZero(len, 1.0f);
            if (ok) {
                float k = 1.0f / len;
                d = Vec3f(d.x * k, d.y * k, d.z * k);
            }
            if (ok) {
                Vec3f n(B.x, 0.0f, B.z);
                float l2 = fn_8018CF54(n.x * n.x + n.y * n.y + n.z * n.z);
                float k2 = 1.0f / l2;
                n = Vec3f(n.x * k2, n.y * k2, n.z * k2);
                float dot = d.x * n.x + d.y * n.y + d.z * n.z;
                hit = dot < -0.5f;
            }
        }
        if (!hit) goto done;
        {
            char* sub = F(char*, F(char*, p, 0), 0x3e0);
            S32 out;
            ((Probe*)sub)->Test(&out);
            if (out != 0) {
                fn_80130734(F(char*, p, 0xf0));
                goto done;
            }
        }
        if (F(char*, p, 0x174) == a2) {
            char* body = F(char*, p, 0);
            fn_80146D00(body + 0x115c, 0x13);
            Vec3f v = F(Vec3f, body, 0x64);
            float l = fn_8018CF54(v.x * v.x + v.y * v.y + v.z * v.z);
            float k = 1.0f / l;
            v = Vec3f(v.x * k, v.y * k, v.z * k);
            F(Vec3f, body, 0x64) = v;
            Vec3f w = F(Vec3f, F(char*, p, 0), 0x64);
            F(Vec3f, F(char*, p, 0), 0x64) = Vec3f(-w.x, -w.y, -w.z);
            F(float, F(char*, p, 0), 0x68) = 2.0f;
            goto done;
        }
        fn_80130B38(F(char*, p, 0xf0));
        if (F(S32, F(char*, p, 0xf0), 0x2824) != 0) goto done;
        if (B.y >= 0.9f) goto done;
        {
            char* body = F(char*, p, 0);
            Vec3f w = Vec3f(A.x - F(float, body, 0x34), A.y - F(float, body, 0x38), A.z - F(float, body, 0x3c));
            F32* m = (F32*)(body + 0x40);
            Vec3f q(w.x * m[0] + w.y * m[1] + w.z * m[2], w.x * m[3] + w.y * m[4] + w.z * m[5],
                    w.x * m[6] + w.y * m[7] + w.z * m[8]);
            float yaw = Atan2(-B.x, -B.z);
            F(float, body, 0x36c) = yaw;
            float s = fn_8018D424(yaw);
            float c = fn_8018D25C(yaw);
            m[0] = c; m[2] = -s; m[1] = 0.0f; m[3] = 0.0f; m[8] = c; m[4] = 1.0f; m[7] = 0.0f; m[5] = 0.0f; m[6] = s;
            Vec3f u(q.x * m[0] + q.y * m[3] + q.z * m[6], q.x * m[1] + q.y * m[4] + q.z * m[7],
                    q.x * m[2] + q.y * m[5] + q.z * m[8]);
            F(Vec3f, body, 0x34) = Vec3f(A.x - u.x, A.y - u.y, A.z - u.z);
            F(Vec3f, body, 0x34) = F(Vec3f, body, 0x34) + Vec3f(B.x * 0.01f, B.y * 0.01f, B.z * 0.01f);
            fn_8011512C(body, lbl_8035F4DC, fabsf(B.y), 0);
            fn_801187FC(body, 0x1c00, 1, 0, 0, 1);
        }
    }
done:
    fn_80137EC0(F(char*, p, 0xf0), a2, a3);
}
