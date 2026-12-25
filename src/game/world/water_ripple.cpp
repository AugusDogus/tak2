// Ripples of a water pool: textures such as splash rings that turn, grow, fade and drift with the pool.
#define OWNS_802FFC48
#include "game/functions.h"
#include "game/water.h"

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern const F32 lbl_80406F70;          // pi / 2

void WaterRipple__UpdateMatrix(WaterRipple* self);
}

// Clears what the constructor sets again afterwards, but also some members that it has set before.
static inline void Reset(WaterRipple* self)
{
    self->mtx.SetIdentity();
    self->pos.Zero();
    self->offset.Zero();
    self->angle = 0.0f;
    self->shrinkRate = 0.0f;
    self->fadeInEnd = 0.0f;
    self->fadeOutStart = 0.0f;
    self->fadeInRate = 0.0f;
    self->fadeOutRate = 0.0f;
}

static inline unsigned Largest(unsigned a, unsigned b) { if (a > b) return a; return b; }
static inline unsigned Smallest(unsigned a, unsigned b) { if (a < b) return a; return b; }

extern "C" {
// Constructor. `texture` is an index until the ripple gets its pool. Times are in seconds, angles in degrees with a random part of up
// to angleVar and spinVar. The size goes from size0 to size1 during growTime, stays during holdTime and goes to size2 until the end; the
// alpha does the same. But the original clears shrinkRate and the times and rates of the alpha again: the size stays after growTime
// and the alpha is always alpha0.
WaterRipple* WaterRipple__ctor(WaterRipple* self, int texture, Vec3f* pos, float life, float angle, float angleVar, float spin, float spinVar,
                         float growTime, float holdTime, float size0, S32 blendMode, float size1, float size2, float fadeInTime,
                         float fadeHoldTime, float alpha0, float alpha1, float alpha2)
{
    self->texture = texture;
    self->blendMode = blendMode;
    self->timeLeft = life;
    self->pool = 0;
    self->growEnd = life - growTime;
    self->shrinkStart = life - (holdTime + growTime);
    self->size = size0;
    self->growRate = (size1 - size0) / growTime;
    self->shrinkRate = (size2 - size1) / self->shrinkStart;
    self->fadeInEnd = life - fadeInTime;
    self->fadeOutStart = life - (fadeHoldTime + fadeInTime);
    self->alpha = alpha0;
    self->fadeInRate = (alpha1 - alpha0) / fadeInTime;
    self->fadeOutRate = (alpha2 - alpha1) / self->fadeOutStart;
    Reset(self);
    self->pos = *pos;
    self->offset.Set(0.5f, 0.5f, 0.5f);
    self->angle = angle + RandRange(&lbl_80405F88, -angleVar, angleVar);
    self->spin = spin + RandRange(&lbl_80405F88, -spinVar, spinVar);
    self->angle *= lbl_80406F88;
    self->spin *= lbl_80406F88;
    return self;
}

// Destructor
void WaterRipple__dtor(WaterRipple* self, int flags)
{
    if (flags & 1) Heap_Delete(self);
}

// Computes the texture matrix: from the place in the pool, in cells, to the texture with its centre at the ripple.
void WaterRipple__UpdateMatrix(WaterRipple* self)
{
    if (!self->pool) return;
    PORT_TEMP0(Mtx44, m);
    m.SetIdentity();
    m.RotateX(lbl_80406F70);
    Mtx44 frame = ((WaterMesh*)Water__FindPoolByNumber(gWater, self->pool->id))->instance->mtx;
    Vec3f origin = frame.Pos();
    Vec3f d = origin - self->pos;
    frame.SetIdentity();
    frame.SetRotY(-self->pool->angle);
    d = frame.Rotate(d);
    m.PostTranslate(0.5f, 0.0f, 0.5f);
    m.PostScale(self->pool->cellSizeX, 1.0f, self->pool->cellSizeZ);
    m.PostTranslate(d);
    float scale = 1.0f / self->size;
    m.PostScale(scale, scale, scale);
    m.RotateY(self->angle);
    m.PostTranslate(self->offset);
    m.RotateX(-lbl_80406F70);
    self->mtx = m;
}

// Puts the ripple into a pool. The texture index becomes the texture of the water surface with the number of the pool.
void WaterRipple__SetPool(WaterRipple* self, WaterPool* pool)
{
    self->pool = pool;
    WaterMesh* mesh = (WaterMesh*)Water__FindPoolByNumber(gWater, pool->id);
    if (mesh) self->texture = TextureSet__GetTexture(mesh->textures, self->texture);
    WaterRipple__UpdateMatrix(self);
}

// Turns, drifts, grows and fades the ripple over dt seconds.
void WaterRipple__Step(WaterRipple* self, float dt)
{
    int changed = 0;
    if ((float)__builtin_fabs(self->spin) >= 1e-7f) {
        self->angle += self->spin * dt;
        changed = 1;
    }
    self->pos.Set(self->pos.x + dt * self->pool->spriteFlowX, Y(self->pos), Z(self->pos) + dt * self->pool->spriteFlowZ);
    if (self->timeLeft > self->growEnd) {
        self->size += self->growRate * dt;
        changed = 1;
    } else if (self->timeLeft < self->shrinkStart) {
        self->size += self->shrinkRate * dt;
        changed = 1;
    }
    if (self->timeLeft > self->fadeInEnd) self->alpha += self->fadeInRate * dt;
    else if (self->timeLeft < self->fadeOutStart) self->alpha += self->fadeOutRate * dt;
    unsigned alpha = (unsigned)(self->alpha * 255.0f);
    alpha = Largest(alpha, 0u);
    alpha = Smallest(alpha, 255u);
    self->color = (alpha << 24) | 0xFFFFFF;
    if (changed) WaterRipple__UpdateMatrix(self);
}
}
