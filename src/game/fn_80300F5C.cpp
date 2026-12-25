#include "port/types.h"
#include "math/vec.h"
// Homogeneous vector: scaled vectors carry w = 1.
struct V4 {
    F32 x, y, z, w;
    V4() {}
    V4(float ax, float ay, float az, float aw = 1.0f) { x = ax; y = ay; z = az; w = aw; }
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    float W() const { return w; }
    V4 operator*(float s) const { return V4(X() * s, Y() * s, Z() * s); }
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    const V4& Ref() const { return *this; }
    void Assign(const V4& o) { Set(o.X(), o.Y(), o.Z(), o.W()); }
    V4 operator*=(float s) { Assign((*this * s).Ref()); return *this; }
};
struct M4 {
    F32 m[4][4];
};
static inline V4 Project(const Vec3f& v, const M4& M)
{
    V4 r;
    r.x = v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0];
    r.y = v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1];
    r.z = v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2];
    r.w = v.x * M.m[0][3] + v.y * M.m[1][3] + v.z * M.m[2][3] + M.m[3][3];
    return r;
}
static inline V4 operator*(const V4& v, const M4& M)
{
    return V4(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + v.w * M.m[3][0],
              v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + v.w * M.m[3][1],
              v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + v.w * M.m[3][2],
              v.x * M.m[0][3] + v.y * M.m[1][3] + v.z * M.m[2][3] + v.w * M.m[3][3]);
}
// Diagonal 3x3 matrix.
struct Scale33 : Mtx33 {
    Scale33(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
static inline float Clamp(float v, float lo, float hi)
{
    float r;
    if (!(v >= lo)) r = lo;
    else if (!(v <= hi)) r = hi;
    else r = v;
    return r;
}
static inline void Normalize(Vec3f& v)
{
    float l = v.Length();
    v *= 1.0f / l;
}
struct UV {
    F32 u, v;
    void Set(float a, float b) { u = a; v = b; }
};
// Vertex buffer of one water layer.
struct Mesh {
    char pad[0x24];
    S32 stride;         // +0x24
    char pad28[0x2c - 0x28];
    GP(char) verts;     // +0x2c
    char pad30[0x38 - 0x30];
    S32 colorOffset;    // +0x38
    char pad3c[0x44 - 0x3c];
    S32 uvOffset;       // +0x44
    void SetPos(int i, const Vec3f& p) { *(Vec3f*)(verts + i * stride) = p; }
    void SetColor(int i, unsigned c) { *(U32*)(verts + (i * stride + colorOffset)) = c; }
    U32& Color(int i) { return *(U32*)(verts + (i * stride + colorOffset)); }
    UV& Uv(int i) { return *(UV*)(verts + (i * stride + uvOffset)); }
};
struct MeshRef {
    GP(Mesh) p;
    Mesh* operator->() const { return p; }
};
struct Light {
    char pad[0x40];
    U32 color;          // +0x40
};
// Growable array read with an index that wraps around.
struct Ring {
    GP(GP(Light)) data;
    S32 count;
    GP(Light)& operator[](int k) { return data[k]; }
    int Wrap(int k) const
    {
        int n = count;
        while (k < 0) k += n;
        while (k >= n) k -= n;
        return k;
    }
    GP(Light)& At(int k)
    {
        k = Wrap(k);
        return (*this)[k];
    }
};
struct Scene {
    char pad[0x10];
    GP(Ring) lights;    // +0x10
};
struct Layer {
    U32 flags;          // +0x00 alpha source: 2 height map, 4 inverted height map, 6 scaled height
    char pad4[0x14 - 4];
    U32 type;           // +0x14
    char pad18[0x28 - 0x18];
    Vec3f uvScale;      // +0x28
    Vec3f normalScale;  // +0x34
    char pad40[0x5c - 0x40];
    F32 alpha;          // +0x5c
};
struct Water {
    char pad0[0x40];
    GP(Scene) scene;    // +0x40
    char pad44[0x11c - 0x44];
    F32 uvX, uvZ;       // +0x11c
    F32 scaleX, invX;   // +0x124
    F32 scaleZ, invZ;   // +0x12c
    char pad134[0x1d8 - 0x134];
    GP(Layer) layers;   // +0x1d8
    S32 layerCount;     // +0x1dc
    Vec3f eye;          // +0x1e0
    char pad1ec[0x1f0 - 0x1ec];
    MeshRef meshes[(0x3ac - 0x1f0) / 4];        // +0x1f0
    MeshRef lightMeshes[(0x404 - 0x3ac) / 4];   // +0x3ac
    char height[0x438 - 0x404];                  // +0x404
    GP(Mesh) caustics;  // +0x438
    S16 hasCaustics;    // +0x43c
};
extern "C" {
extern M4 lbl_803E74EC;                  // view matrix
M4* fn_802BA2CC(int);                    // projection matrix
int fn_80003D10(char*, float, float);    // height-map shade at (x, z)
void fn_80300CCC(Water*, int, int, Vec3f*, Vec3f*, Vec3f*);
void fn_80300EA8(Water*, int, int, Vec3f*, Vec3f*);
}
// Water surface: write vertex vi (position `pos`, normal `nrm`) into every layer's vertex buffer, the light buffers and the
// optional caustics buffer. Per layer the texture coordinates come from the layer type: 0/4 planar (scaled position plus the
// scaled normal), 3 projected through the view and projection matrices, 1/2 through helpers; the alpha from the layer flags.
extern "C" void fn_80300F5C(Water* w, int vi, Vec3f* pos, Vec3f* nrm)
{
    int lights = w->scene->lights->count;
    int i;
    for (i = 0; i < w->layerCount; i++)
        w->meshes[i]->SetPos(vi, *pos);
    for (i = 0; i < lights; i++) {
        w->lightMeshes[i]->SetPos(vi, *pos);
        w->lightMeshes[i]->Uv(vi).Set(pos->x + w->uvX, pos->z + w->uvZ);
        w->lightMeshes[i]->Color(vi) = w->scene->lights->At(i)->color;
    }
    Vec3f N = *nrm;
    Vec3f& n = N;
    n.x *= w->invX;
    n.z *= w->invZ;
    Normalize(N);
    Vec3f P = *pos;
    P.x *= w->scaleX;
    P.z *= w->scaleZ;
    PORT_TEMP(Vec3f, D)(w->eye - P);
    Normalize(D);
    if (w->hasCaustics) {
        w->caustics->SetPos(vi, *pos);
        w->caustics->SetColor(vi, 0xffffffff);
        w->caustics->Uv(vi).Set(pos->z, pos->x);
    }
    for (int i = 0; i < w->layerCount; i++) {
        PORT_TEMP0(Vec3f, E);
        PORT_TEMP0(Vec3f, V);   // scratch vector shared by the layer types; the "6" alpha mode reads its y whatever the layer type left there
        E = N * Scale33(w->layers[i].normalScale);
        Normalize(E);
        switch (w->layers[i].type) {
        case 3: {
            const M4& view = lbl_803E74EC;
            const M4& proj = *fn_802BA2CC(0);
            V = *pos;
            V.x += E.x;
            V.z += E.z;
            V4 c;
            c = Project(V, view);
            c = c * proj;
            c.w = 1.0f / c.w;
            c *= c.w;
            c.x = c.x * 0.5f + 0.5f;
            c.y = c.y * 0.5f + 0.5f;
            c.x = Clamp(c.x, 0.0f, 1.0f);
            c.y = Clamp(c.y, 0.0f, 1.0f);
            w->meshes[i]->Uv(vi).Set(c.x, c.y);
            break;
        }
        case 0:
            V = *pos * Scale33(w->layers[i].uvScale);
            w->meshes[i]->Uv(vi).Set(V.x + E.x, V.z + E.z);
            break;
        case 2:
            fn_80300CCC(w, i, vi, &V, &E, &D);
            break;
        case 1:
            fn_80300EA8(w, i, vi, &E, &D);
            break;
        case 4:
            V = *pos * Scale33(w->layers[i].uvScale);
            w->meshes[i]->Uv(vi).Set(V.z + E.z, V.x + E.x);
            break;
        }
        unsigned flags = w->layers[i].flags;
        float a = 255.0f;
        if ((flags & 6) == 6)
            a *= V.y;
        else if (flags & 2)
            a = (unsigned)fn_80003D10(w->height, pos->x, pos->z);
        else if (flags & 4)
            a -= fn_80003D10(w->height, pos->x, pos->z);
        a *= w->layers[i].alpha;
        a = Clamp(a, 0.0f, 255.0f);
        w->meshes[i]->SetColor(vi, ((int)a << 24) | 0xffffff);
    }
}
