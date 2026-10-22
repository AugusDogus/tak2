#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404EDC;
extern F32 lbl_80406F88;   // pi / 180
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
float fn_8018D424(float);    // sinf
float fn_8018D25C(float);    // cosf
int fn_802AF10C(void* model, GP(char)* node, const char* name);
void fn_802AD2A8(char* node);
}

struct Mtx44 { F32 m[4][4]; };
extern "C" void fn_8000FBA0(Mtx44* dst, Mtx44* src);   // in a2=16f

static inline void RotY(Mtx33& M, float a) {
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    M.m[0] = c; M.m[1] = 0.0f; M.m[2] = -s;
    M.m[3] = 0.0f; M.m[4] = 1.0f; M.m[5] = 0.0f;
    M.m[6] = s; M.m[7] = 0.0f; M.m[8] = c;
}

static inline void Identity(Mtx44& M) {
    M.m[0][0] = 1.0f; M.m[0][1] = 0.0f; M.m[0][2] = 0.0f; M.m[0][3] = 0.0f;
    M.m[1][0] = 0.0f; M.m[1][1] = 1.0f; M.m[1][2] = 0.0f; M.m[1][3] = 0.0f;
    M.m[2][0] = 0.0f; M.m[2][1] = 0.0f; M.m[2][2] = 1.0f; M.m[2][3] = 0.0f;
    M.m[3][0] = 0.0f; M.m[3][1] = 0.0f; M.m[3][2] = 0.0f; M.m[3][3] = 1.0f;
}

static inline void RotX(Mtx44& M, float a) {
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    M.m[0][0] = 1.0f; M.m[0][1] = 0.0f; M.m[0][2] = 0.0f; M.m[0][3] = 0.0f;
    M.m[1][0] = 0.0f; M.m[1][1] = c; M.m[1][2] = s; M.m[1][3] = 0.0f;
    M.m[2][0] = 0.0f; M.m[2][1] = -s; M.m[2][2] = c; M.m[2][3] = 0.0f;
    M.m[3][0] = 0.0f; M.m[3][1] = 0.0f; M.m[3][2] = 0.0f; M.m[3][3] = 1.0f;
}

static inline void RotZ(Mtx44& M, float a) {
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    M.m[0][0] = c; M.m[0][1] = s; M.m[0][2] = 0.0f; M.m[0][3] = 0.0f;
    M.m[1][0] = -s; M.m[1][1] = c; M.m[1][2] = 0.0f; M.m[1][3] = 0.0f;
    M.m[2][0] = 0.0f; M.m[2][1] = 0.0f; M.m[2][2] = 1.0f; M.m[2][3] = 0.0f;
    M.m[3][0] = 0.0f; M.m[3][1] = 0.0f; M.m[3][2] = 0.0f; M.m[3][3] = 1.0f;
}

// Affine product (last column fixed to 0,0,0,1).
static inline void MulAffine(Mtx44& r, const Mtx44& a, const Mtx44& b) {
    { float a0 = a.m[0][0], a1 = a.m[0][1], a2 = a.m[0][2];
      r.m[0][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0];
      r.m[0][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1];
      r.m[0][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2];
      r.m[0][3] = 0.0f; }
    { float a0 = a.m[1][0], a1 = a.m[1][1], a2 = a.m[1][2];
      r.m[1][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0];
      r.m[1][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1];
      r.m[1][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2];
      r.m[1][3] = 0.0f; }
    { float a0 = a.m[2][0], a1 = a.m[2][1], a2 = a.m[2][2];
      r.m[2][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0];
      r.m[2][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1];
      r.m[2][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2];
      r.m[2][3] = 0.0f; }
    { float a0 = a.m[3][0], a1 = a.m[3][1], a2 = a.m[3][2];
      r.m[3][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0] + b.m[3][0];
      r.m[3][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1] + b.m[3][1];
      r.m[3][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2] + b.m[3][2];
      r.m[3][3] = 1.0f; }
}

// Script (object, t): turn the player-form root bone ("Tak", "TakCat", ...) of the object
// toward the caller's aim (+0x2a0 angles), and return the steering pair (x, z) needed to reach
// the object within time t (scaled by the caller's XZ speed). t == 0 resets the bone.
extern "C" void fn_8001D0A0(char* a, void* b) {
    float t = fn_802AB6B8(a, b);
    char* o = fn_801D5FBC(a, b, 0);
    char* node;
    int found;
    switch (F(int, lbl_80404EDC, 0x54b8)) {
    case 0:
    default: found = fn_802AF10C(F(void*, F(char*, o, 0x80), 0xc), &node, "Tak"); break;
    case 1: found = fn_802AF10C(F(void*, F(char*, o, 0x80), 0xc), &node, "TakCat"); break;
    case 8: found = fn_802AF10C(F(void*, F(char*, o, 0x80), 0xc), &node, "TakEagle"); break;
    case 2: found = fn_802AF10C(F(void*, F(char*, o, 0x80), 0xc), &node, "TakDragon"); break;
    case 4: found = fn_802AF10C(F(void*, F(char*, o, 0x80), 0xc), &node, "TakPiranha"); break;
    }
    if (!found) {
        node = 0;
        t = 0.0f;
    }
    if (t == 0.0f) {
        if (node) {
            Identity(F(Mtx44, node, 0x40));
            fn_802AD2A8(node);
        }
        fn_802AB5A4(a, b, 0.0f);
        fn_802AB5A4(a, b, 0.0f);
        return;
    }
    char* self = F(char*, a, 0xc8);
    Vec3f& ang = F(Vec3f, self, 0x2a0);
    Mtx33 M;
    RotY(M, ang.y - F(float, o, 0x36c));
    Vec3f v = ang * M;
    {
        RotX(F(Mtx44, node, 0x40), v.x);
        Mtx44 Z;
        RotZ(Z, v.z);
        Mtx44 R;
        MulAffine(R, F(Mtx44, node, 0x40), Z);
        fn_8000FBA0(&F(Mtx44, node, 0x40), &R);
        fn_802AD2A8(node);
    }

    float speed = fn_8018CF54(F(float, self, 0x148) * F(float, self, 0x148) +
                              F(float, self, 0x150) * F(float, self, 0x150));
    Vec3f d = F(Vec3f, o, 0x34) - F(Vec3f, self, 0x34);
    float dist = fn_8018CF54(d.x * d.x + d.z * d.z);
    float k = dist / (speed * 0.5f) * t;
    if (k > t) k = t;
    RotY(M, -ang.y);
    d = d * M;
    float x = 0.0f, z = 0.0f;
    if (dist != 0.0f) {
        z = k * -d.x / dist * lbl_80406F88;
        x = k * d.z / dist * lbl_80406F88;
    }
    fn_802AB5A4(a, b, x);
    fn_802AB5A4(a, b, z);
}
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_POKE=0x80404EDC=0x92300000,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x923054b8=0 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_POKE=0x80404EDC=0x92300000,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x923054b8=1 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_POKE=0x80404EDC=0x92300000,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x923054b8=8 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_POKE=0x80404EDC=0x92300000,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x923054b8=2 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_POKE=0x80404EDC=0x92300000,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x923054b8=4 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_POKE=0x80404EDC=0x92300000,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x923054b8=7 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_POKE=0x80404EDC=0x92300000,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x923054b8=0 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=0.0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=0 PPC_POKE=0x80404EDC=0x92300000,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x923054b8=1 PPC_RETF=fn_802AB6B8=2.0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_POKE=0x80404EDC=0x92300000,0x923054b8=0,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0,0x92500148=0x3f800000,0x92500150=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_POKE=0x80404EDC=0x92300000,0x923054b8=0,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x42c80000,0x92500148=0x3f800000,0x92500150=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_POKE=0x80404EDC=0x92300000,0x923054b8=0,0x92600080=0x92610000,0x9261000c=0x92620000,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x925002a8=0,0x9260036c=0x3e000000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x3dcccccd,0x92500148=0x41200000,0x92500150=0
