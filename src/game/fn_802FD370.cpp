#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" {
int fn_8000FBA0(M4*, M4*);                 // copy (out, in)
float fn_8018D424(float);                  // sinf
float fn_8018D25C(float);                  // cosf
}
struct M33 {
    F32 m[9];
    M33() {}
    inline void Set(const M4& a);
    M33& operator=(const M33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct M4 {
    F32 m[4][4];
    M4() {}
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
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
    M4& Ref() { return *this; }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void PostScale(float x, float y, float z)
    {
        PORT_TEMP0(M4, s);
        s.SetScale(x, y, z);
        Mul(*this, s);
    }
    Vec3f Rotate(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2]);
    }
    void SetRotY(float s, float c)
    {
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        SetRotY(s, c);
    }
    // *this = *this * rotation about Y
    void RotateY(float a)
    {
        PORT_TEMP0(M4, r);
        r.Ref().SetRotY(a);
        Mul(*this, r);
    }
};
inline void M33::Set(const M4& a)
{
    m[0] = a.m[0][0]; m[1] = a.m[0][1]; m[2] = a.m[0][2];
    m[3] = a.m[1][0]; m[4] = a.m[1][1]; m[5] = a.m[1][2];
    m[6] = a.m[2][0]; m[7] = a.m[2][1]; m[8] = a.m[2][2];
}
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Layer {
    S32 textureIndex;
    U8 pointsample;
    char method[0x20], blend[0x20], mapType[0x20];
    F32 uWrap, vWrap, uFlowRate, vFlowRate;
    S32 fadeEdges, fadeCenter, fadeHeight;
    F32 opacityOverTime, opacity;
    Vec3f vertexAdj, normalAdj, light;
};
struct Cell { U8 inUse, receiveShadows, runPhysics, collides, clampN, clampS, clampE, clampW, scaleWaveOnDepth, slowWavesOnDepth; };
struct WaterDef {
    S32 disableVisRegion;
    F32 cellSizeX, cellSizeZ;
    U8 subDivNodes, maxSubDivDepth, minSubDivDepth, dampenSubDivisions, shadowSubDivisions, physicsSubDivisions;
    F32 physicsWaveSpeed, physicsElasticity, physicsForce, physicsTrailAffector;
    S32 useAniHF, usePhysics, isVisible;
    F32 spriteFlowX, spriteFlowZ;
    char textureFile[0x64];
    Layer layers[5];          // +0x9c
    U8 cellsX, cellsZ;        // +0x40c
    Vec3f position;
    F32 angle;
    Cell cells[10][10];       // +0x420
    S32 wakePointCount;       // +0x808
    F32 wakeRadius, wakeHeight, wakeLifetime, wakeForwardContribution, wakePerpendicularContribution, f820;
    F32 wakeTrailAffector, wakeDelay;
    F32 ringAttack, ringSustain, ringRelease, ringGrowRate, ringWaveLength, ringWaveStartPosition, ringWaveHeight, ringWavePhaseShift;
    F32 f84c;
    Vec3f noiseScale;         // +0x850
    F32 noiseFrequency;
};
struct MinMax { Vec3f lo, hi; };
struct Rect { F32 x0, z0, x1, z1; };
struct Box {
    S32 type;
    Vec3f lo, hi;
    F32 radius;
    void Set(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; radius = hi.Length(); }
    void Copy(const Box& o) { lo = o.lo; hi = o.hi; radius = o.radius; }
};
struct Frame {
    Box box;
    GP(M33) prot;
    GP(Vec3f) ppos;
    M33 rot;
    Vec3f pos;
};
struct Hit { F32 x, z, t; };
struct Wave { F32 x, z, f8, fc, life, amp; };
struct Water {
    char p0[0x18];
    Frame cur, prev;        // +0x18, +0x70
    char pc8[0xf0 - 0xc8];
    Hit hits[3];            // +0xf0
    F32 ringAttack, ringSustain, ringRelease, ringGrowRate, ringWaveLength, ringWaveStartPosition, ringWaveHeight, f130, ringWavePhaseShift;
    char p138[0x14c - 0x138];
    F32 flowX, flowZ;       // +0x14c
    char p154[0x15c - 0x154];
    F32 sizeX, sizeZ, invSizeX, invSizeZ;
    Vec3f pos;              // +0x16c
    F32 angle;
    M4 invFrame, frame, invWorld, world;    // +0x17c, world has the unit square scaled to the size
    Vec3f noiseScale;       // +0x27c
    F32 noiseFrequency;
    F32 force, trailAffector;
    GP(Wave) ripples;       // +0x294
    char p298[0x29c - 0x298];
    S32 rippleCount;        // +0x29c
    char p2a0[0x2cc - 0x2a0];
    GP(char) name;
};
extern "C" {
int fn_8020E6CC(M4*, M4*);                 // inverse (in, out)
int fn_802FD2C8(Water*, int, const WaterDef*, const char*, int, int);
unsigned fn_80190E70(const char*);         // strlen
char* fn_80190DEC(char*, const char*);     // strcpy
}
// Sets a water surface up from its description: bounds, frames, ring waves, cells and name.
extern "C" int fn_802FD370(Water* o, const WaterDef* d, const char* name)
{
    int ok = 1;
    int i, j;
    o->sizeX = d->cellSizeX;
    o->sizeZ = d->cellSizeZ;
    o->invSizeX = 1.0f / o->sizeX;
    o->invSizeZ = 1.0f / o->sizeZ;
    o->pos = d->position;
    o->angle = d->angle;
    float hx = o->sizeX * 0.5f;
    float hz = o->sizeZ * 0.5f;
    o->flowX = -d->spriteFlowX * o->sizeX;
    o->flowZ = -d->spriteFlowZ * o->sizeZ;
    o->force = d->physicsForce;
    o->trailAffector = d->physicsTrailAffector;
    int nx = d->cellsX, nz = d->cellsZ;
    MinMax b;
    Vec3f& h = b.hi;
    b.hi.x = (float)nx * hx;
    h.y = 0.1f;
    b.hi.z = (float)nz * hz;
    b.lo = -b.hi;
    M4 r;
    r.SetRotY(o->angle);
    M33* rot = &o->cur.rot;
    rot->Set(r);

    {
        Vec3f ofs = r.Rotate(b.hi);
        Vec3f* p = &o->cur.pos;
        Vec3f* q = &o->pos;
        p->Set(q->x + ofs.x, q->y, q->z + ofs.z);
    }
    o->cur.box.Set(b.lo, h);
    o->prev.box.Copy(o->cur.box);
    o->prev.rot = o->cur.rot;
    o->prev.pos = o->cur.pos;
    o->rippleCount = 0;
    for (i = 0; i < o->rippleCount; i++)     // never runs: retail has a loop here that the compiler removed (body inferred)
        o->ripples[i].life = 0.0f;
    o->ringAttack = d->ringAttack;
    o->ringSustain = d->ringSustain;
    o->ringRelease = d->ringRelease;
    o->ringGrowRate = d->ringGrowRate;
    o->ringWaveLength = d->ringWaveLength;
    o->ringWaveStartPosition = d->ringWaveStartPosition;
    o->ringWaveHeight = d->ringWaveHeight;
    o->f130 = d->f84c;
    o->ringWavePhaseShift = d->ringWavePhaseShift;
    for (i = 0; i < 3; i++)
        o->hits[i].t = -(o->ringAttack + o->ringSustain + o->ringRelease + 1.0f);
    M4* w = &o->world;
    w->SetIdentity();
    w->PostScale(o->sizeX, 1.0f, o->sizeZ);
    w->RotateY(o->angle);
    w->SetPos(o->pos);
    M4* f = &o->frame;
    f->SetIdentity();
    f->RotateY(o->angle);
    f->SetPos(o->pos);
    fn_8020E6CC(w, &o->invWorld);
    fn_8020E6CC(f, &o->invFrame);
    for (i = 0; i < d->cellsX; i++) {
        for (j = 0; j < d->cellsZ; j++) {
            if (d->cells[i][j].inUse)
                ok = ok && fn_802FD2C8(o, 1, d, name, i, j);
        }
    }
    o->noiseScale = d->noiseScale;
    o->noiseFrequency = d->noiseFrequency;
    o->name = new char[fn_80190E70(name) + 1];
    fn_80190DEC(o->name, name);
    return 1;
}
