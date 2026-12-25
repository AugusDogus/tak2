// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-plain: off random inputs alias the world, the config and the body object
#include "port/types.h"
#include "math/vec.h"
struct Color { U8 r, g, b, a; };
struct Config {
    Vec3f pos;
    Vec3f rot;
    char path18[0x20], path38[0x20];
    S32 nx, nz;
    F32 w, h;
    S32 rgba68[4];
    S32 i78, i7c, i80, i84, i88, i8c;
    S32 rgba90[4];
    Vec3f up;
    S32 iac, ib0, ib4, ib8;
    F32 fbc, fc0;
    S32 ic4;
    F32 fc8, fcc;
    S32 id0;
    char padd4[0x748 - 0xd4];
    S32 count;
};
struct Box { Vec3f lo, hi; };
struct Body { char p0[0x60]; Box box; };
struct FieldBase { virtual ~FieldBase(); };
struct Field : FieldBase {
    char p4[0x44 - 4];
    S32 v44;
    char p48[0x8c - 0x48];
    GP(Body) body;
    char p90[0x3b8 - 0x90];
    Field();
    virtual ~Field();
};
struct FieldEx : Field {
    S32 i3b8, i3bc;
    FieldEx();
    virtual ~FieldEx();
};
struct M4;
extern "C" {
extern float lbl_80406F88;
void* fn_801BB8D8(unsigned);
Field* fn_802E0784(void*);
Field* fn_802E631C(void*);
int fn_802DDA8C(void*, Config*);
int fn_802DF2E0(void*, Field*, Config*);
Color fn_80307FE8(void*, S32*, ...);
int fn_802E0DF4(Field*, int, int, float, float, int, int, int, int, int, Color*);
int fn_802DF6A0(void*, Field*, Config*);
float fn_8018D424(float);
float fn_8018D25C(float);
int fn_8000FBA0(M4*, M4*);
void fn_802E1AA0(Field*, M4*);
int fn_802DF3BC(void*, Field*, Config*);
int fn_802DF448(void*, Field*, Config*);
int fn_802DF510(void*, Field*, Config*);
int fn_802DF544(void*, Field*, Config*);
int fn_802DF724(void*, Field*, Config*);
int fn_802E0290(void*, Field*, Config*);
}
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
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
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
        fn_8000FBA0(this, &t);
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // rotation by Euler angles: Z * (X * Y)
    void SetEuler(const Vec3f& a)
    {
        PORT_TEMP0(M4, tx);
        M4& x = tx;
        PORT_TEMP0(M4, y);
        PORT_TEMP0(M4, z);
        PORT_TEMP0(M4, t);
        x.SetRotX(a.x * lbl_80406F88);
        y.SetRotY(a.y * lbl_80406F88);
        z.SetRotZ(a.z * lbl_80406F88);
        t.Mul(x, y);
        Mul(z, t);
    }
    void SetTranslate(const Vec3f& p)
    {
        float x = p.x, y = p.y, z = p.z;
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
};
extern "C" Field* fn_802DDAD0(void* self, Config* c, int keep)
{
    int kind = fn_802DDA8C(self, c);
    if (!kind) return 0;
    Field* f;
    if (kind != 2) f = fn_802E0784(fn_801BB8D8(0x3b8));
    else f = fn_802E631C(fn_801BB8D8(0x3c0));
    if (!f) return 0;
    if (keep) f->v44 = c->count;
    if (!fn_802DF2E0(self, f, c)) {
        delete f;
        return 0;
    }
    if (!keep) f->v44 = c->count;
    Color col = fn_80307FE8(self, c->rgba90);
    if (!fn_802E0DF4(f, c->nx, c->nz, c->w, c->h, c->i78, c->i7c, c->i88, c->i80, c->i84, &col)) {
        delete f;
        return 0;
    }
    if (kind == 2) {
        if (!fn_802DF6A0(self, f, c)) {
            delete f;
            return 0;
        }
    } else {
        M4 m;
        m.SetEuler(c->rot);
        {
            M4 t;
            t.SetTranslate(c->pos);
            const M4& r = t;
            m.Mul(m, r);
        }
        fn_802E1AA0(f, &m);
    }
    Vec3f& lo = f->body->box.lo;
    Vec3f& hi = f->body->box.hi;
    if (!(__builtin_fabsf(hi.y - lo.y) >= 0.05f)) hi.y = lo.y + 0.05f;
    if (!fn_802DF3BC(self, f, c) || !fn_802DF448(self, f, c) || !fn_802DF510(self, f, c) || !fn_802DF544(self, f, c)) {
        delete f;
        return 0;
    }
    if (c->i8c && c->i88) fn_802DF724(self, f, c);
    if (c->id0 && c->ic4) fn_802E0290(self, f, c);
    return f;
}
