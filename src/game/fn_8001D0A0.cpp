#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gGame;
extern F32 lbl_80406F88;   // pi / 180
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
float sinf(float);    // sinf
float cosf(float);    // cosf
int Skeleton__FindBoneByName(void* model, GP(char)* node, const char* name);
void Bone__MarkTransformDirty(char* node);
}

struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotX(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        Mtx44_Copy(this, &t);
    }
};

static inline void RotY(Mtx33& M, float a) {
    float s = sinf(a);
    float c = cosf(a);
    M.m[0] = c; M.m[1] = 0.0f; M.m[2] = -s;
    M.m[3] = 0.0f; M.m[4] = 1.0f; M.m[5] = 0.0f;
    M.m[6] = s; M.m[7] = 0.0f; M.m[8] = c;
}

// Script (object, t): turn the player-form root bone ("Tak", "TakCat", ...) of the object
// toward the caller's aim (+0x2a0 angles), and return the steering pair (x, z) needed to reach
// the object within time t (scaled by the caller's XZ speed). t == 0 resets the bone.
extern "C" void Tippy__CalcTiltAngle(char* a, void* b) {
    float t = ts_PopFloat(a, b);
    char* o = ts_PopActor(a, b, 0);
    char* node;
    int found;
    switch (F(int, gGame, 0x54b8)) {
    case 0:
    default: found = Skeleton__FindBoneByName(F(void*, F(char*, o, 0x80), 0xc), &node, "Tak"); break;
    case 1: found = Skeleton__FindBoneByName(F(void*, F(char*, o, 0x80), 0xc), &node, "TakCat"); break;
    case 8: found = Skeleton__FindBoneByName(F(void*, F(char*, o, 0x80), 0xc), &node, "TakEagle"); break;
    case 2: found = Skeleton__FindBoneByName(F(void*, F(char*, o, 0x80), 0xc), &node, "TakDragon"); break;
    case 4: found = Skeleton__FindBoneByName(F(void*, F(char*, o, 0x80), 0xc), &node, "TakPiranha"); break;
    }
    if (!found) {
        node = 0;
        t = 0.0f;
    }
    if (t == 0.0f) {
        if (node) {
            F(M4, node, 0x40).SetIdentity();
            Bone__MarkTransformDirty(node);
        }
        ts_PushFloat(a, b, 0.0f);
        ts_PushFloat(a, b, 0.0f);
        return;
    }
    char* self = F(char*, a, 0xc8);
    Vec3f& ang = F(Vec3f, self, 0x2a0);
    Mtx33 M;
    RotY(M, ang.y - F(float, o, 0x36c));
    Vec3f v = ang * M;
    F(M4, node, 0x40).SetRotX(v.x);
    {
        float az = v.z;
        M4& d = F(M4, node, 0x40);
        PORT_TEMP0(M4, Z);
        M4* r = &Z;              // the pointer matters for codegen
        r->SetRotZ(az);
        d.Mul(d, *r);
    }
    Bone__MarkTransformDirty(node);

    float speed = sqrtf(F(float, self, 0x148) * F(float, self, 0x148) +
                              F(float, self, 0x150) * F(float, self, 0x150));
    Vec3f d = F(Vec3f, o, 0x34) - F(Vec3f, self, 0x34);
    float dist = sqrtf(d.x * d.x + d.z * d.z);
    float k = dist / (speed * 0.5f) * t;
    if (k > t) k = t;
    RotY(M, -ang.y);
    d = d * M;
    float x = 0.0f, z = 0.0f;
    if (dist != 0.0f) {
        x = k * d.z / dist * lbl_80406F88;
        z = k * -d.x / dist * lbl_80406F88;
    }
    ts_PushFloat(a, b, x);
    ts_PushFloat(a, b, z);
}
