// World space distortions: discs of rings that show the captured screen shifted, twisted and tinted, and the list of them.
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"
#include "game/offset.h"
#include "game/ring.h"
#include "game/water.h"

extern "C" {
extern RingRef<WorldSpaceDistortion> gDistortions;      // the live distortions, owned
extern S32 gDistortionsReady;                                // the system is initialized
extern S32 gDebugDistortion[];                              // debug: draw the discs in one colour, without the captured screen
extern char gPerlinNoise[];                             // state of the noise generator
extern Mtx44 kDistortionTextureMatrix;                              // identity, the texture matrix of the discs
extern S32 gDistortionMaxColorReady, gDistortionMinColorReady;                  // guards of the next two
extern Vec4f kDistortionMaxColor;                              // highest colour, 255
extern Vec4f kDistortionMinColor;                              // lowest colour, 0
extern char RenderEffect__vtable[], RenderNode__vtable[], WorldSpaceDistortion__vtable[];    // vtables of RenderEffect, RenderNode and this

short CaptureScreenTexture(int, int, float) asm("TextureMgr__CaptureScreenTexture");

void Distort__InitializeSystem()
{
    kDistortionTextureMatrix.SetIdentity();
    gDistortionsReady = 1;
}

// Shuts the system down: destroys the live distortions.
void Distort__ShutdownSystem()
{
    if (gDistortionsReady) {
        gDistortionsReady = 0;
        gDistortions.Clear();
        gDistortions.r->Free();
    }
}

static inline void Register(WorldSpaceDistortion* distortion)
{
    WorldSpaceDistortion* p = distortion;
    gDistortions.r->Add(p);
}

// Creates a distortion around pos, a disc with the axis dir. The colours are those at the center, at keyRadius and at the
// edge. It fades in for attack seconds, stays for hold and fades out for decay; without any of the three it stays forever.
WorldSpaceDistortion* Distort__Create(const Vec3f* pos, const Vec3f* dir, int segments, int rings, float scaleY, float keyRadius,
                                  float radius, float attack, float hold, float decay, float phaseScale, int randomPhase,
                                  float twist, WaterSignal* wave, const Vec4f* color0, const Vec4f* color1,
                                  const Vec4f* color2, float twistPeriod, float twistPhase, int looping, float spin, float pull)
{
    WorldSpaceDistortion* distortion = WorldSpaceDistortion__ctor((WorldSpaceDistortion*)Heap_New(sizeof(WorldSpaceDistortion)), pos, dir,
        segments, rings, scaleY, keyRadius, radius, attack, hold, decay, phaseScale, randomPhase, twist, wave, color0, color1,
        color2, twistPeriod, twistPhase, looping, spin, pull);
    Register(distortion);
    TextureMgr__GetScreenTexture(1.0f, 0, 0);     // makes the texture for the captured screen
    return distortion;
}

// Updates every distortion and destroys those that have ended.
void Distort__UpdateAll(Mtx44* view)
{
    if (!gDistortionsReady) return;
    float dt = gTime.dt;
    for (int i = gDistortions.r->count - 1; i >= 0; i--) {
        if (!WorldSpaceDistortion__Update(gDistortions.At(i), dt, view)) gDistortions.Delete(i);
    }
}

void Distort__SetEffectTransform(WorldSpaceDistortion* self, const Vec3f* pos, const Vec3f* dir)
{
    if (!gDistortionsReady) return;
    self->pos = *pos;
    self->dir = *dir;
}

// The constructor of RenderNode. The bounds are large enough to be always visible.
static inline void ConstructRenderNode(RenderNode* self, const char* name)
{
    OFF(char*, self, 0) = RenderNode__vtable;
    self->instance = (Instance*)MemAlloc(sizeof(Instance), 8);
    self->instanceInfo = (InstanceInfo*)MemAlloc(sizeof(InstanceInfo), 8);
    Vec3f& lo = self->box.lo;
    int end = 0;
    strncpy(self->name, name, sizeof(self->name) - 1);
    self->name[sizeof(self->name) - 1] = end;
    self->center.Set(0.0f, 0.0f, 0.0f);
    self->radius = 100000.0f;
    lo = self->center - self->radius;
    self->box.hi = self->center + self->radius;
    Instance__InitFromEffect(self, self->instance, self->instanceInfo, 1);
    self->instance->flags |= 0x1408;
    self->instance->state |= 1;
    self->instance->mtx.SetIdentity();
    Instance__InitBounds(self->instance);
    SceneMgr__AttachInstance(self->instance, 0, 0);
}

// Constructor. The arguments are explained at Distort__Create; `looping` is stored but never read, see self->looping.
WorldSpaceDistortion* WorldSpaceDistortion__ctor(WorldSpaceDistortion* self, const Vec3f* pos, const Vec3f* dir, int segments, int rings,
                                  float scaleY, float keyRadius, float radius, float attack, float hold, float decay,
                                  float phaseScale, int randomPhase, float twist, WaterSignal* wave, const Vec4f* color0,
                                  const Vec4f* color1, const Vec4f* color2, float twistPeriod, float twistPhase, int looping,
                                  float spin, float pull)
{
    ConstructRenderNode(self, "WorldSpaceDistortion");
    OFF(char*, self, 0) = WorldSpaceDistortion__vtable;
    self->pos = *pos;
    self->dir = *dir;
    self->attack = attack;
    self->hold = hold;
    self->decay = decay;
    self->segments = segments;
    self->rings = rings;
    self->scaleY = scaleY;
    self->keyRadius = keyRadius;
    self->outerRadius = radius;
    self->wave = wave;
    self->phaseScale = phaseScale;
    self->randomAngles = randomPhase;
    self->colors[0] = *color0;
    self->colors[1] = *color1;
    self->colors[2] = *color2;
    self->twist = twist;
    self->twistPeriod = twistPeriod;
    self->twistPhase = twistPhase;
    self->spin = spin;
    self->pull = pull;
    self->loopingArg = looping;
    self->alphas[0] = color0->w;
    self->alphas[1] = color1->w;
    self->alphas[2] = color2->w;
    if (self->attack == 0.0f && self->hold == 0.0f && self->decay == 0.0f) self->looping = 1;
    else self->looping = 0;
    self->level = 1.0f;
    self->time = 0.0f;
    self->age = 0.0f;
    self->vertexCount = self->segments * (self->rings + 1);
    self->model = new ProcModel;
    ProcModel__AllocateGeometry(self->model, 0);
    U32 texCoordSizes[8];
    memset(texCoordSizes, 0, sizeof(texCoordSizes));
    texCoordSizes[0] = 2;
    self->vertices = new WaterVertices;
    VertexBufferRef__Create(self->vertices, self->vertexCount, 9, texCoordSizes);
    ProcModel__SetVertices(self->model, self->vertices);
    if (self->randomAngles) {
        self->angles = new F32[self->vertexCount];
        for (int i = 0; i < self->vertexCount; i++) self->angles[i] = Random__Float() * kTwoPi;
    } else {
        self->angles = 0;
    }
    WorldSpaceDistortion__BuildStrips(self);
    return self;
}

// Destructor, with those of RenderNode and RenderEffect. As a member it would emit a second destructor of RenderNode.
void WorldSpaceDistortion__dtor(WorldSpaceDistortion* self, int flags)
{
    OFF(char*, self, 0) = WorldSpaceDistortion__vtable;
    delete self->wave;
    if (self->model) delete self->model;
    self->model = 0;
    if (self->vertices) delete (WaterVertices*)self->vertices;
    self->vertices = 0;
    if (self->angles) delete[] self->angles;
    self->angles = 0;
    OFF(char*, self, 0) = RenderNode__vtable;
    SceneMgr__DetachInstance(self->instance, 0);
    MemFree(self->instance);
    MemFree(self->instanceInfo);
    OFF(char*, self, 0) = RenderEffect__vtable;
    if (flags & 1) Heap_Delete(self);
}

// Advances the time and the level (up in attack, 1 in hold, down in decay) and rebuilds the vertices. Returns 0 once the
// decay is over.
int WorldSpaceDistortion__Update(WorldSpaceDistortion* self, float dt, Mtx44* view)
{
    self->time += dt;
    self->age += dt;
    if (self->looping) {
        WorldSpaceDistortion__BuildVertices(self, view);
        return 1;
    }
    if (self->time > self->attack && self->attack > 0.0f) {
        self->time -= self->attack;
        self->attack = 0.0f;
    } else if (self->attack == 0.0f && self->time > self->hold && self->hold > 0.0f) {
        self->time -= self->hold;
        self->hold = 0.0f;
    }
    if (self->attack > 0.0f) {
        self->level = 1.0f - (self->attack - self->time) / self->attack;
    } else if (self->hold > 0.0f) {
        self->level = 1.0f;
    } else {
        self->level = (self->decay - self->time) / self->decay;
        if (self->time > self->decay) return 0;
    }
    WorldSpaceDistortion__BuildVertices(self, view);
    return 1;
}
}

// Vec3f with a constructor that goes through the component functions. The code for the vertices depends on that.
struct MeshVec : Vec3f {
    MeshVec() {}
    MeshVec(float ax, float ay, float az) { SetX(ax); SetY(ay); SetZ(az); }
    MeshVec operator+(const MeshVec& o) const { return MeshVec(x + o.x, y + o.y, z + o.z); }
    MeshVec operator*(const MeshVec& o) const { return MeshVec(x * o.x, y * o.y, z * o.z); }
    MeshVec operator*(float s) const { return MeshVec(x * s, y * s, z * s); }
    MeshVec operator*=(float s) { *this = *this * s; return *this; }
    MeshVec operator-() const { return MeshVec(-X(), -Y(), -Z()); }
    float Sum() const { float s = X(); s += Y(); s += Z(); return s; }
    const MeshVec& Ref() const { return *this; }
    float Length() const { return sqrtf((*this * *this).Ref().Sum()); }
    void Normalize()
    {
        float l = Length();
        if (!IsZero(l, 1.0f)) *this *= 1.0f / l;
    }
};
#define MESH_VEC(v) ((MeshVec&)(v))

static inline MeshVec Cross(const MeshVec& a, const MeshVec& b) { MeshVec r; SetCross(r, a, b); return r; }
static inline MeshVec operator*(const MeshVec& v, const Mtx44& mtx)
{
    return MeshVec(v.x * mtx.m[0][0] + v.y * mtx.m[1][0] + v.z * mtx.m[2][0] + mtx.m[3][0],
                   v.x * mtx.m[0][1] + v.y * mtx.m[1][1] + v.z * mtx.m[2][1] + mtx.m[3][1],
                   v.x * mtx.m[0][2] + v.y * mtx.m[1][2] + v.z * mtx.m[2][2] + mtx.m[3][2]);
}

// v in homogeneous clip coordinates.
static inline Vec4f Project(const Vec3f& v, const Mtx44& mtx)
{
    Vec4f r;
    r.x = v.x * mtx.m[0][0] + v.y * mtx.m[1][0] + v.z * mtx.m[2][0] + mtx.m[3][0];
    r.y = v.x * mtx.m[0][1] + v.y * mtx.m[1][1] + v.z * mtx.m[2][1] + mtx.m[3][1];
    r.z = v.x * mtx.m[0][2] + v.y * mtx.m[1][2] + v.z * mtx.m[2][2] + mtx.m[3][2];
    r.w = v.x * mtx.m[0][3] + v.y * mtx.m[1][3] + v.z * mtx.m[2][3] + mtx.m[3][3];
    return r;
}
static inline float ClampOnce(float v, float lo, float hi)
{
    float r;
    if (!(v >= lo)) r = lo;
    else if (!(v <= hi)) r = hi;
    else r = v;
    return r;
}
static inline Vec4f MaxN(const Vec4f& a, const Vec4f& b)
{
    return Vec4f(MaxN(b.x, a.x), MaxN(b.y, a.y), MaxN(b.z, a.z), MaxN(b.w, a.w));
}
static inline Vec4f MinN(const Vec4f& a, const Vec4f& b)
{
    return Vec4f(MinN(b.x, a.x), MinN(b.y, a.y), MinN(b.z, a.z), MinN(b.w, a.w));
}
// Packs a colour as RGBA bytes; 128 becomes 255.
static inline U32 PackColor(const Vec4f& color, float alpha)
{
    float r = ClampOnce(color.x * 2.0f, 0.0f, 255.0f);
    float g = ClampOnce(color.y * 2.0f, 0.0f, 255.0f);
    float b = ClampOnce(color.z * 2.0f, 0.0f, 255.0f);
    float a = ClampOnce(alpha * 2.0f, 0.0f, 255.0f);
    return ((int)r << 24) | ((int)g << 16) | ((int)b << 8) | (int)a;
}
static inline float NearestNoise(NoiseTable& noise, float t)
{
    t = fmodf(t, 1.0f);
    return noise.values[(int)(t * noise.last + 0.5f)];
}
static inline float SmoothNoise(NoiseTable& noise, float t)
{
    float x = fmodf(t, 1.0f) * noise.last;
    float lo = floorf(x);
    float hi = floorf(x + 1.0f);
    float a = noise.values[(int)lo];
    float b = noise.values[(int)hi];
    return (b - a) * (x - lo) + a;
}
static inline float Evaluate(WaterSignal& wave, float time, float phase)
{
    switch (wave.type) {
    case kWaterSignal_Sin: return wave.amp * sinf(time * wave.freq + phase);
    case kWaterSignal_Cos: return wave.amp * cosf(time * wave.freq + phase);
    case kWaterSignal_Noise:
        return wave.amp * PerlinNoise__TileableNoise1((const PerlinNoise*)gPerlinNoise, fmodf(time * wave.freq + phase, wave.freq), wave.freq);
    case kWaterSignal_FastNoise: return wave.amp * NearestNoise(wave.noise, time + phase);
    case kWaterSignal_FastSmoothNoise: return wave.amp * SmoothNoise(wave.noise, time + phase);
    }
    return 0.0f;
}

extern "C" {
// Builds the vertices: rings + 1 rings of `segments` vertices, from the center to the radius. The rings are twisted about
// the axis and pulled back along it, most at the center, and the wave moves the vertices along the axis. The texture
// coordinates are the places on the screen where the vertices would be without that, so that the captured screen appears
// shifted.
void WorldSpaceDistortion__BuildVertices(WorldSpaceDistortion* self, Mtx44* view)
{
    if (!gDistortionMaxColorReady) {
        kDistortionMaxColor.Set(255.0f, 255.0f, 255.0f, 255.0f);
        gDistortionMaxColorReady = 1;
    }
    if (!gDistortionMinColorReady) {
        kDistortionMinColor.Set(0.0f, 0.0f, 0.0f, 0.0f);
        gDistortionMinColorReady = 1;
    }
    VertexBufferRef__BeginWrite(self->vertices);
    float step = self->outerRadius / (float)self->rings;
    float radius = 0.0f;
    Mtx44 toClip = view->TimesFull(*MatrixStack__GetTop(kMatrixStack_Projection));
    for (int i = 0; i < self->rings + 1; i++) {
        Vec4f color;
        float alpha, fade;
        if (!(radius >= self->keyRadius)) {
            float t = radius / self->keyRadius;
            fade = 1.0f;
            color = (self->colors[1] - self->colors[0]) * t + self->colors[0];
            alpha = (self->alphas[1] - self->alphas[0]) * t + self->alphas[0];
        } else {
            float lo = 0.0f, hi = 1.0f;
            fade = (radius - self->keyRadius) / (self->outerRadius - self->keyRadius);
            if (!(fade >= lo)) fade = lo;
            else if (!(fade <= hi)) fade = hi;
            color = (self->colors[2] - self->colors[1]) * fade + self->colors[1];
            alpha = (self->alphas[2] - self->alphas[1]) * fade + self->alphas[1];
            fade = 1.0f - fade;
        }
        color *= 128.0f;
        alpha *= 128.0f;
        // From white at level 0 to the colour of the ring at level 1.
        Vec4f white(128.0f, 128.0f, 128.0f, 0.0f);
        Vec4f tint = (color - white) * self->level + white;
        float opacity = alpha * self->level;
        color = MinN(MaxN(tint, kDistortionMinColor), kDistortionMaxColor);
        alpha = MinN(MaxN(opacity, 0.0f), 128.0f);
        U32 packed = PackColor(color, alpha);
        if (gDebugDistortion[0]) packed = 0x80000080;
        float swing;
        if (self->twistPeriod == 0.0f) swing = sinf(self->twistPhase);
        else swing = sinf(self->twistPhase + self->age / self->twistPeriod);
        Mtx44 twist;
        float angle = self->twist * self->level * self->level * swing * kTwoPi;
        float inner = 1.0f - radius / self->outerRadius;
        inner *= inner;
        twist.SetRotZ(angle * inner + self->spin * inner * kTwoPi);
        MeshVec pull;
        pull = -MESH_VEC(self->dir) * self->pull * (1.0f - radius / self->outerRadius);
        for (int j = 0; j < self->segments; j++) {
            float around = kTwoPi / (float)self->segments * (float)j;
            int n = j + i * self->segments;
            float phase;
            if (self->randomAngles == 0) phase = radius;
            else phase = self->angles[n];
            MeshVec point = MeshVec(sinf(around), cosf(around), 0.0f) * radius;
            MeshVec side = Cross(MeshVec(0.0f, 1.0f, 0.0f), MESH_VEC(self->dir));
            side.Normalize();
            MeshVec up = Cross(MESH_VEC(self->dir), side);
            up.Normalize();
            Mtx44 basis;
            basis.SetIdentity();
            basis.SetRow(0, side);
            basis.SetRow(1, up);
            basis.SetRow(2, MESH_VEC(self->dir));
            {
                Mtx44 scale;
                basis.Mul(basis, scale.SetScaleY(self->scaleY));
            }
            MeshVec v;
            if (i != self->rings) v = MESH_VEC(self->pos) + point * twist * basis + pull;
            else v = MESH_VEC(self->pos) + point * basis + pull;
            MESH_VEC(self->vertices->Pos(n)) = v + MESH_VEC(self->dir) * fade * self->level *
                                             Evaluate(*self->wave, self->age, phase * self->phaseScale);
            self->vertices->Color(n) = packed;
            v = MESH_VEC(self->pos) + point * basis;
            Vec4f screen = Project(v, toClip);
            screen *= 0.5f / screen.w;
            screen += Vec4f(0.5f, 0.5f, 0.5f, 0.5f);
            screen.x = ClampOnce(screen.x, 0.0f, 1.0f);
            screen.y = ClampOnce(screen.y, 0.0f, 1.0f);
            self->vertices->TexCoord(n) = Vec2f(screen.x, screen.y);
        }
        radius += step;
    }
    VertexBufferRef__Flush(self->vertices);
}

void WorldSpaceDistortion__DrawMesh(WorldSpaceDistortion* self, short texture, Mtx44* mtx)
{
    ProcModel__SetLayer(self->model, 0, texture, 3, 0, 0, 1, kBlend_Alpha);
    ProcModel__DrawWithTextureMatrices(self->model, mtx, &gViewMatrix, &kDistortionTextureMatrix, 0);
}

// Adds a triangle strip for the space between each two rings.
void WorldSpaceDistortion__BuildStrips(WorldSpaceDistortion* self)
{
    U16* indices = new U16[self->segments * 2 + 2];
    for (int i = 0; i < self->rings; i++) {
        int n = 0;
        for (int j = 0; j < self->segments; j++) {
            indices[n++] = j + self->segments * i;
            indices[n++] = j + self->segments * (i + 1);
        }
        indices[n++] = self->segments * i;
        indices[n++] = self->segments * (i + 1);
        ProcModel__AddStrip(self->model, indices, (U16)n);
    }
    if (indices) delete[] indices;
}

static inline void ConstructList(RingRef<WorldSpaceDistortion>& list, int capacity, int own)
{
    list.r = new Array<WorldSpaceDistortion*>(capacity, capacity, 0);
    list.owns = own;
}

// Static construction and destruction of the list, as the compiler writes it.
void Distort__ConstructOrDestroyStatics(int construct, int priority)
{
    if (priority == 0xffff) {
        if (construct) {
            ConstructList(gDistortions, 8, 1);
        } else {
            gDistortions.~RingRef<WorldSpaceDistortion>();
        }
    }
}
}

// Draws the disc with a copy of the screen as its texture, without depth writes. With the debug flag on, `depthWrite` is
// restored to a value that was never set.
void WorldSpaceDistortion::Draw(Instance* inst, Mtx44* mtx, float distance)
{
    short texture;
    int depthWrite;
    if (!gDebugDistortion[0]) {
        texture = CaptureScreenTexture(0, 0, 1.0f);
        RenderState__Unlock(kRenderState_DepthWrite);
        depthWrite = RenderState__Get(kRenderState_DepthWrite);
        RenderState__Change(kRenderState_DepthWrite, 0);
        RenderState__Change(kRenderState_DepthTest, 1);
        RenderState__Change(kRenderState_AlphaTest, 0);
    } else {
        texture = TextureMgr__GetDefaultTexture();
    }
    RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(1.0f));
    WorldSpaceDistortion__DrawMesh(this, texture, mtx);
    RenderState__Change(kRenderState_DepthWrite, depthWrite);
    RenderState__Change(kRenderState_DepthTest, 1);
    RenderState__Change(kRenderState_AlphaTest, 1);
    RenderState__Change(kRenderState_BlendMode, kBlend_Alpha);
}

extern "C" {
// Entry of the constructor table.
void Distort__ConstructStatics() { Distort__ConstructOrDestroyStatics(1, 0xffff); }

// Entry of the destructor table.
void Distort__DestroyStatics() { Distort__ConstructOrDestroyStatics(0, 0xffff); }
}
