// CShatterPieces, the flying pieces of a broken object: how they are made.
#include "game/functions.h"
#include "game/exploder.h"
#include "game/pickups.h"

#ifdef WHOLE_UNIT
// Retail has only the constant of this constructor: nothing calls it, so the linker dropped it. A guess.
CShatterPieces::CShatterPieces() : CRigidBody(kClass_ShatterPieces[0]) { scale.Set(1.0f, 1.0f, 1.0f); }
#endif

CShatterPieces::CShatterPieces(ModelRef* model, const Vec3f& position, const Mtx33& rotation, const Vec3f& velocity,
                               const Vec3f& spin, float life, int collide, int light, float fade)
    : CRigidBody(kClass_ShatterPieces[0])
{
    collides = collide;
    applyLighting = light;
    selectShape = 0;
    category |= kLayer01000000;
    includeMask = kLayerWorld;
    CActor__Place(this, &position, &rotation);
    vel = velocity;
    angVel = spin;
    lifeTime = life;
    fadeTime = fade;
    emitter = 0;
    scale.Set(1.0f, 1.0f, 1.0f);
    CShatterPieces::CreateInstance(model);
}

extern "C" {
// Lets an emitter follow the pieces. Declared int, but returns nothing.
int CShatterPieces__AttachEmitter(CShatterPieces* self, const char* emitterName)
{
    self->emitter = (U32)ParticleEmitter__Create(emitterName, &self->pos, 0, 0, 0, 0, 0, 0, -1);
}
}
