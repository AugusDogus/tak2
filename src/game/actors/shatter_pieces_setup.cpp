// CShatterPieces, the flying pieces of a broken object: how they are made.
#define OWNS_8009C584
#include "game/functions.h"
#include "game/pickups.h"

CShatterPieces::CShatterPieces(ModelRef* model, const Vec3f& position, const Mtx33& rotation, const Vec3f& velocity,
                               const Vec3f& spin, float life, int collide, int light, float fade)
    : CRigidBody(kClass_ShatterPieces[0])
{
    collides = collide;
    applyLighting = light;
    selectShape = 0;
    category |= kLayer01000000;
    includeMask = kLayerC0000000;
    CActor__Place((char*)this, (void*)&position, (void*)&rotation);
    vel = velocity;
    angVel = spin;
    lifeTime = life;
    fadeTime = fade;
    emitter = 0;
    scale.Set(1.0f, 1.0f, 1.0f);
    CShatterPieces::Actor_v07(model);
}

extern "C" {
// Lets an emitter follow the pieces. Declared int, but returns nothing.
int CShatterPieces__AttachEmitter(CShatterPieces* self, const char* emitterName)
{
    self->emitter = (U32)ParticleEmitter__Create(emitterName, &self->pos, 0, 0, 0, 0, 0, 0, -1);
}
}
