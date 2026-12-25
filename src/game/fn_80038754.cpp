#include "port/types.h"
struct M4;
extern "C" float fn_8018D424(float x);   // sinf
extern "C" float fn_8018D25C(float x);   // cosf
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct Vec3 {
    F32 x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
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
        fn_8000FBA0(this, &t);
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};

struct Command {
    char pad0[0x74];
    Vec3 angles;        // 0x74
    char pad80[0xb0];
    U32 flags;          // 0x130
};
extern "C" void fn_8020FA64(Vec3* angles, M4* out);   // angles -> matrix, generic
extern "C" M4 lbl_803BF0F8;       // guest copy of the function-level static
extern "C" S32 lbl_80405B68;      // and its guard

// Rotation matrix from the Euler angles; the composition order depends on the flags
// (0: x,y,z; 4: x,z,y; 0x4000000: z,x,y; 8: generic). The result is a shared matrix.
extern "C" M4* fn_80038754(Command* p) {
    // function-level static; callers keep the returned pointer, so the host build uses the guest copy
#ifndef TAK2_HOST
    static M4 m;
#else
    M4& m = lbl_803BF0F8;
    if (!lbl_80405B68) lbl_80405B68 = 1;
#endif
    switch (p->flags & 0x400000c) {
    case 0: {
        Vec3& a = p->angles;
        m.SetRotX(a.x);
        {
            PORT_TEMP0(M4, t);
            t.SetRotY(a.y);
            m.Mul(m, t);
        }
        {
            PORT_TEMP0(M4, t);
            t.SetRotZ(a.z);
            m.Mul(m, t);
        }
        break;
    }
    case 4: {
        Vec3& a = p->angles;
        m.SetRotX(a.x);
        {
            PORT_TEMP0(M4, t);
            t.SetRotZ(a.z);
            m.Mul(m, t);
        }
        {
            PORT_TEMP0(M4, t);
            t.SetRotY(a.y);
            m.Mul(m, t);
        }
        break;
    }
    case 0x4000000: {
        Vec3& a = p->angles;
        m.SetRotZ(a.z);
        {
            PORT_TEMP0(M4, t);
            t.SetRotX(a.x);
            m.Mul(m, t);
        }
        {
            PORT_TEMP0(M4, t);
            t.SetRotY(a.y);
            m.Mul(m, t);
        }
        break;
    }
    case 8:
        fn_8020FA64(&p->angles, &m);
        break;
    }
    return &m;
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x0,0x80405B68=0x0,a1+0x74=0xbf874be3,a1+0x78=0xc00612ec,a1+0x7c=0x3f67d5da
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x0,0x80405B68=0x1,a1+0x74=0xc0242f39,a1+0x78=0x3e5c7583,a1+0x7c=0xbf4e4d44
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4,0x80405B68=0x0,a1+0x74=0xc029ba79,a1+0x78=0x3d36bd97,a1+0x7c=0xc0319a07
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4,0x80405B68=0x1,a1+0x74=0xbecbd728,a1+0x78=0xc0252cef,a1+0x7c=0xc01d2a8c
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x8,0x80405B68=0x0,a1+0x74=0xbee7e086,a1+0x78=0x3ffb05be,a1+0x7c=0xc01075c6
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x8,0x80405B68=0x1,a1+0x74=0xbfd48d6f,a1+0x78=0x3f43bcc8,a1+0x7c=0x402beb94
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4000000,0x80405B68=0x0,a1+0x74=0x3eecdc3a,a1+0x78=0xbf1eb2e4,a1+0x7c=0x4036e1c8
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4000000,0x80405B68=0x1,a1+0x74=0xc02e1cbc,a1+0x78=0x4009a6e2,a1+0x7c=0xbfa1947f
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0xc,0x80405B68=0x0,a1+0x74=0xc0089b26,a1+0x78=0xc012c48d,a1+0x7c=0xbf931601
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0xc,0x80405B68=0x1,a1+0x74=0x3ff2c8f9,a1+0x78=0xbff533bf,a1+0x7c=0x3efaacfb
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4000004,0x80405B68=0x0,a1+0x74=0x3f555f00,a1+0x78=0xbf43ff54,a1+0x7c=0x3e92abc7
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4000004,0x80405B68=0x1,a1+0x74=0xc027e398,a1+0x78=0xc0291cf7,a1+0x7c=0xbfe1d2df
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x400000c,0x80405B68=0x0,a1+0x74=0x3f8a8c14,a1+0x78=0xbede6fba,a1+0x7c=0xbf8ebc27
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x400000c,0x80405B68=0x1,a1+0x74=0x3f036c4b,a1+0x78=0xbe8fd14e,a1+0x7c=0xbf99c769
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0xfffffff3,0x80405B68=0x0,a1+0x74=0x3fe2155c,a1+0x78=0x3f98d3e6,a1+0x7c=0xbfc488ac
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0xfffffff3,0x80405B68=0x1,a1+0x74=0x3ee4a130,a1+0x78=0x3e1aceac,a1+0x7c=0x40100d84
