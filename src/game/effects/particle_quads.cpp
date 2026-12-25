// Drawing of particles as quads: the corners of a sprite, the vertex buffers of a batch, and its texture.
#define OWNS_80294C84
#include "game/functions.h"
#include "game/gfx.h"
#include "game/particle.h"

enum {
    kMaxQuads = 200,                                            // in one set of buffers
    kQuadPosSize = kMaxQuads * 4 * sizeof(Vec3f),
    kQuadColorSize = kMaxQuads * sizeof(U32),
    kFrameBlockSize = 0x8000
};
// ParticleDef::flags, how the quad is turned
enum {
    kQuadModeMask = 0xC00000,                                   // 0 or both: faces the camera
    kQuadFree = 0x400000,                                       // lies in the plane of its own rotation
    kQuadFlat = 0x800000                                        // lies on the ground, turns about the y axis only
};
enum { kParticleAlongVel = 0x4, kParticleYaw = 0x200000 };      // Particle::flags

extern "C" {
extern Mtx44 lbl_803D5FF8;                                      // camera to world
extern Vec3f lbl_803D6148;                                      // up
extern S32 lbl_80406024;                                        // guard of lbl_803D578C
extern Vec2f lbl_803D578C[4];                                   // texture coordinates of the corners
extern U16 lbl_80405828;                                        // texture bound last
void DCFlushRangeNoSync(void* p, unsigned size);
void Particle__ComputeQuad(Particle* p, Vec3f* centre, Vec3f* quad, Vec3f* normal, int options);
}

struct BoxFace { Vec3f normal, point; };
struct BoxFaces { BoxFace x0, x1, y0, y1, z0, z1; };

// Is the point inside the box with the given centre? `axes` are the vectors from the centre to three of its faces.
extern "C" int Box__ContainsPoint(Vec3f* axes, Vec3f* centre, Vec3f* point)
{
    BoxFaces box;
    Vec3f v;
    v = Vec3f(axes[0].x, axes[0].y, axes[0].z);
    box.x0.point = *centre + v;
    box.x0.normal = -v;
    box.x1.point = *centre - v;
    box.x1.normal = v;
    v = Vec3f(axes[1].x, axes[1].y, axes[1].z);
    box.y0.point = *centre + v;
    box.y0.normal = -v;
    box.y1.point = *centre - v;
    box.y1.normal = v;
    v = Vec3f(axes[2].x, axes[2].y, axes[2].z);
    box.z0.point = *centre + v;
    box.z0.normal = -v;
    box.z1.point = *centre - v;
    box.z1.normal = v;
    v = *point - box.x0.point;
    if (Dot(box.x0.normal, v) < 0.0f) return 0;
    v = *point - box.x1.point;
    if (Dot(box.x1.normal, v) < 0.0f) return 0;
    v = *point - box.y0.point;
    if (Dot(box.y0.normal, v) < 0.0f) return 0;
    v = *point - box.y1.point;
    if (Dot(box.y1.normal, v) < 0.0f) return 0;
    v = *point - box.z0.point;
    if (Dot(box.z0.normal, v) < 0.0f) return 0;
    v = *point - box.z1.point;
    return Dot(box.z1.normal, v) >= 0.0f;
}

// Adds the quad of a particle to the buffers at vertex *next. Returns 0 if it is hidden or beyond the end of the fog.
extern "C" int Particle__AddQuad(Particle* p, int options, S32* next, int hidden)
{
    if (hidden) return 0;
    int first = *next;
    Vec3f* quad = &gParticleSystem.quadPos[first];
    U32* color = &gParticleSystem.quadColor[first >> 2];
    Vec3f centre, normal;
    Particle__ComputeQuad(p, &centre, quad, &normal, options);
    *color = *(U32*)p->color;
    if (gParticleSystem.fog) {
        Vec3f mid = (quad[0] + quad[2]) * 0.5f;
        const Mtx44& view = lbl_803D5FB8;
        float depth = -(view.m[0][2] * mid.x + view.m[1][2] * mid.y + view.m[2][2] * mid.z + view.m[3][2]);
        if (depth > gParticleSystem.nearZ) {
            if (depth >= gParticleSystem.farZ) return 0;
            float fade = (depth - gParticleSystem.nearZ) * gParticleSystem.invDepth;
            fade = 1.0f - fade * fade;
            U8* alpha = (U8*)color + 3;
            *alpha = (int)((float)*alpha * fade);
        }
    }
    *next += 4;
    return 1;
}

// Sets d to v turned by the matrix. The second copy of the result, which is not used, is in the original.
static inline Vec3f SetRotated(Vec3f& d, const Vec3f& v, const Mtx44& mtx)
{
    d.Set(v.x * mtx.m[0][0] + v.y * mtx.m[1][0] + v.z * mtx.m[2][0],
          v.x * mtx.m[0][1] + v.y * mtx.m[1][1] + v.z * mtx.m[2][1],
          v.x * mtx.m[0][2] + v.y * mtx.m[1][2] + v.z * mtx.m[2][2]);
    return d;
}
// Mtx44::SetEulerZXY with the products inline, as this function has them.
static inline void SetEuler(Mtx44& m, const Vec3f& angles)
{
    Mtx44 tx;
    Mtx44& x = tx;
    Mtx44 y, z, t;
    x.SetRotX(angles.x);
    y.SetRotY(angles.y);
    z.SetRotZ(angles.z);
    t.Mul(x, y);
    m.Mul(z, t);
}
static inline void AddTo(Vec3f& a, const Vec3f& b) { a.x += b.x; a.y += b.y; a.z += b.z; }
static inline void SubFrom(Vec3f& a, const Vec3f& b) { a.x -= b.x; a.y -= b.y; a.z -= b.z; }
static inline float X(const Vec2f& v) { return v.x; }
static inline float Y(const Vec2f& v) { return v.y; }
static inline float LengthXZ(const Vec3f& v) { return sqrtf(X(v) * X(v) + Z(v) * Z(v)); }
// Turns about the y axis and then the z axis that lay the x axis along v.
static inline float HeadingX(const Vec3f& v) { return Atan2N(-Z(v), X(v)); }
static inline float PitchX(const Vec3f& v) { return Atan2N(Y(v), LengthXZ(v)); }

// The centre and the four corners of the quad of a particle. With 0x800 in `options` also the normal of a quad that does
// not face the camera.
extern "C" void Particle__ComputeQuad(Particle* p, Vec3f* centre, Vec3f* quad, Vec3f* normal, int options)
{
    Vec3f src[2];
    ParticleDef* def = p->def;
    Vec3f corner[2];
    switch (def->flags & kQuadModeMask) {
    case 0:
    case kQuadModeMask: {
        src[0].Set(-X(p->size), Y(p->size), 0.0f);
        src[1].Set(X(p->size), Y(p->size), 0.0f);
        if (p->flags & kParticleAlongVel) {
            Mtx44 m(lbl_803D5FF8);
            Vec3f dir;
            SetRotated(dir, p->vel, lbl_803D5FB8);
            float a = Atan2N(dir.y, dir.x);
            if (a != 0.0f) {
                Mtx44 t;
                Mtx44& turn = t;
                turn.SetRotZ(a);
                m.Mul(turn, m);
            }
            Matrix__RotateVectors(&m.m[0][0], src, corner, 2);
        } else if (p->flags & kParticleSpins) {
            Mtx44 m(lbl_803D5FF8);
            float a = Z(p->rot);
            Mtx44 t;
            Mtx44& turn = t;
            turn.SetRotZ(a);
            m.Mul(turn, m);
            Matrix__RotateVectors(&m.m[0][0], src, corner, 2);
        } else {
            Matrix__RotateVectors(&lbl_803D5FF8.m[0][0], src, corner, 2);
        }
        break;
    }
    case kQuadFree: {
        Mtx44 m;
        src[0].Set(-X(p->size), 0.0f, -Y(p->size));
        src[1].Set(X(p->size), 0.0f, -Y(p->size));
        if (p->flags & kParticleAlongVel) {
            if (X(p->vel) == 0.0f && Y(p->vel) == 0.0f && Z(p->vel) == 0.0f) {
                m.SetIdentity();
            } else {
                m.SetRotY(HeadingX(p->vel));
                {
                    float a = PitchX(p->vel);
                    Mtx44 t;
                    Mtx44& turn = t;
                    turn.SetRotZ(a);
                    m.Mul(turn, m);
                }
                Vec3f dir;
                SetRotated(dir, p->vel, lbl_803D5FB8);
                if (dir.z < 0.0f) dir.z = -dir.z;
                float a = Atan2N(dir.x, dir.z);
                Mtx44 t;
                Mtx44& turn = t;
                turn.SetRotX(a);
                m.Mul(turn, m);
            }
        } else if (p->flags & kParticleHasDir) {
            Matrix__FromUnitDirection(&m, &p->dir, 1, 2, -1);
            if (p->flags & kParticleSpins) {
                Mtx44 turn;
                SetEuler(turn, p->rot);
                m = turn * m;
            }
        } else if (p->flags & kParticleSpins) {
            SetEuler(m, p->rot);
        } else {
            m.SetIdentity();
        }
        Matrix__RotateVectors(&m.m[0][0], src, corner, 2);
        if (options & 0x800) *normal = m.Transform(lbl_803D6148);
        break;
    }
    case kQuadFlat: {
        Mtx44 m;
        src[0].Set(-X(p->size), 0.0f, -Y(p->size));
        src[1].Set(X(p->size), 0.0f, -Y(p->size));
        if (p->flags & kParticleAlongVel) {
            if (X(p->vel) == 0.0f && Y(p->vel) == 0.0f && Z(p->vel) == 0.0f) {
                m.SetRotY(p->rot.y);
            } else {
                p->rot.y = HeadingX(p->vel);
                m.SetRotY(p->rot.y);
                float a = PitchX(p->vel);
                Mtx44 t;
                Mtx44& turn = t;
                turn.SetRotZ(a);
                m.Mul(turn, m);
            }
        } else if (p->flags & (kParticleYaw | kParticleSpins)) {
            m.SetRotY(p->rot.y);
        } else {
            m.SetIdentity();
        }
        Matrix__RotateVectors(&m.m[0][0], src, corner, 2);
        if (options & 0x800) *normal = m.Transform(lbl_803D6148);
        break;
    }
    }
    Vec3f* pos;
    if (p->orbitRadius == 0.0f) pos = &p->pos;
    else pos = Particle__GetOrbitPosition(p);
    *centre = *pos;
    quad[0] = *pos;
    quad[1] = *pos;
    quad[2] = *pos;
    quad[3] = *pos;
    AddTo(quad[0], corner[0]);
    AddTo(quad[1], corner[1]);
    SubFrom(quad[2], corner[0]);
    SubFrom(quad[3], corner[1]);
}

// Writes the vertices of the current buffers from the data cache to memory, where the GPU reads them.
extern "C" int ParticleMgr__FlushVertexBuffers()
{
    if (gParticleSystem.quadPos) {
        DCFlushRangeNoSync((void*)((U32)gParticleSystem.quadPos & ~31), kQuadPosSize + 32);
        DCFlushRangeNoSync((void*)((U32)gParticleSystem.quadColor & ~31), kQuadColorSize + 32);
    }
}

// Memory that lives until the GPU has drawn the frame.
struct NewFrameBlock : FrameBlock {
    NewFrameBlock(unsigned n)
    {
        data = (char*)MemAlloc(n, 0x20);
        MemDebugStub(data);
        size = n;
        used = 0;
    }
};
static inline char* AllocFrom(FrameBlock* b, unsigned n)
{
    if (b->size - b->used >= n) {
        char* p = b->data + b->used;
        b->used += n;
        return p;
    }
    return 0;
}
static inline char* FrameAlloc(FrameMemory* memory, unsigned n)
{
    FrameBlock* b = memory->blocks.head;
    char* p = 0;
    while (b && !p) {
        p = AllocFrom(b, n);
        if (!p) b = b->next;
    }
    if (!p) {
        b = new NewFrameBlock(kFrameBlockSize);
        MemDebugStub(b);
        p = AllocFrom(b, n);
        memory->blocks.AddHead(b);
    }
    return p;
}

// Starts new vertex buffers for up to 200 quads: positions, one colour for each quad, and the shared texture coordinates.
extern "C" int ParticleMgr__BeginVertexBuffers(S32* next)
{
    if (lbl_80406024 == 0) {
        Vec2f* corner = lbl_803D578C;
        lbl_80406024 = 1;
        corner->Set(0.0f, 0.0f); corner++;
        corner->Set(1.0f, 0.0f); corner++;
        corner->Set(1.0f, 1.0f); corner++;
        corner->Set(0.0f, 1.0f);
    }
    ParticleMgr__FlushVertexBuffers();
    gParticleSystem.quadPos = (Vec3f*)FrameAlloc(lbl_8040586C, kQuadPosSize);
    gParticleSystem.quadTexCoord = lbl_803D578C;
    gParticleSystem.quadColor = (U32*)FrameAlloc(lbl_8040586C, kQuadColorSize);
    VertexStream__SetPositionArray(3, 1, 0, gParticleSystem.quadPos);
    VertexStream__Enable(kVertexStream_Position);
    VertexStream__SetTexCoordArray(2, 1, 0, gParticleSystem.quadTexCoord);
    VertexStream__Enable(kVertexStream_TexCoord);
    VertexStream__SetNormalArray(4, 0, 0, gParticleSystem.quadColor);
    VertexStream__Enable(kVertexStream_Color);
    *next = 0;
}

union GxFifo {
    U8 u8;
    U16 u16;
};
// The write-gather pipe of the GPU. A pointer constant would be loaded in another way than a symbol.
extern "C" volatile GxFifo GXWGFifo[];
__asm__(".set GXWGFifo,0xCC008000");
static inline void PositionIndex(U16 i) { GXWGFifo[0].u16 = i; }
static inline void ColorIndex(U16 i) { GXWGFifo[0].u16 = i; }
static inline void TexCoordIndex(U8 i) { GXWGFifo[0].u8 = i; }

extern "C" void ParticleMgr__DrawIndexedQuads(int first, int count)
{
    GXBegin(0x80, 0, (U16)count);   // GX_QUADS
    int i = first;
    int end = count + i;
    for (; i < end; i++) {
        PositionIndex(i);
        ColorIndex(i >> 2);
        TexCoordIndex(i & 3);
    }
    GXFlush();
}

// Room for the six stages a material can have.
struct FullMaterial : Material {
    MaterialStage more[5];
};

// Binds a texture for particles, clamped and with linear filtering; 0 only forgets the last one.
extern "C" void ParticleMgr__BindTexture(unsigned id)
{
    FullMaterial material;
    int none = 0;
    if (id == lbl_80405828) return;
    lbl_80405828 = id;
    if (id == 0) return;
    material.count = 1;
    material.stages[0].flags = none;
    material.stages[0].texture = id;
    material.stages[0].tevMode = 3;
    TevMaterial* tev = (TevMaterial*)TevMaterialCache__Get(gGfxContext, &material, 0, 0);
    TexBind__SetWrap(lbl_80405828, 0, 0, 0);
    TexBind__SetFilter(lbl_80405828, 1, 0);
    TexBind__Bind(lbl_80405828, 0, 0);
    CGfxContext* gfx = gGfxContext;
    if (gfx->tevLocked) return;
    if (gfx->current == tev) return;
    GXCallDisplayList(tev, tev->listSize);
    gfx->current = tev;
}
