// The rigid body of a leaf: its forces and one step of its motion.
#define OWNS_802F1B10
#include "game/functions.h"
#include "game/water.h"

// Leaf from pos to resting.
struct LeafMotion {
    Vec3f pos;
    Mtx33 rot;                          // 0x0C
    Vec3f velocity;                     // 0x30
    Vec3f angularMomentum;              // 0x3C
    Vec3f force, torque;                // 0x48
    Mtx33 worldInvInertia;              // 0x60
    Vec3f spin;                         // 0x84
    S32 resting;                        // 0x90
};
SIZE_CHECK(LeafMotion, 0x94);

extern "C" {
extern F32 lbl_80405960;                // -0.01, drag
extern F32 lbl_80405964;                // 0, drag of the spin
extern Vec3f lbl_803E7434;              // gravity

void Leaf__SumForces(Leaf* self, float dt);
void Leaf__Integrate(Leaf* self, float dt);

// Stops the leaf where it is.
void Leaf__ResetMotion(LeafMotion* self)
{
    self->velocity.Zero();
    self->angularMomentum.Zero();
    self->force.Zero();
    self->torque.Zero();
    self->worldInvInertia.SetIdentity();
    self->spin.Zero();
    self->resting = 0;
}

// Stops the leaf and takes its place from the matrix of the instance.
void LeafSystem__InitLeafInstance(Leaf* self, int resting)
{
    LeafMotion* motion = (LeafMotion*)&self->pos;
    Leaf__ResetMotion(motion);
    self->resting = resting;
    self->push.Zero();
    self->twist.Zero();
    Mtx44* m = self->matrix;
    if (m) {
        self->rot.Set(*m);
        float x = m->m[3][0], y = m->m[3][1], z = m->m[3][2];
        self->pos.x = x;
        motion->pos.y = y;
        motion->pos.z = z;
    }
}

// Moves the leaf and the matrix of its instance.
void LeafSystem__UpdateLeafTransform(Leaf* self, float dt)
{
    if (self->resting == 0) {
        Leaf__SumForces(self, dt);
        Leaf__Integrate(self, dt);
        self->matrix->Set(self->rot, self->pos);
    }
}

// Sums up the forces: push and twist, drag, gravity.
void Leaf__SumForces(Leaf* self, float)
{
    self->force = self->push;
    self->torque = self->twist;
    self->force += self->velocity * lbl_80405960;
    self->torque += self->spin * lbl_80405964;
    self->force += lbl_803E7434 * self->body->weight;
}

// One Euler step: place, orientation, momentum, then the inverse inertia in world space and the spin.
void Leaf__Integrate(Leaf* self, float dt)
{
    self->pos += self->velocity * dt;
    Mat33 skew;
    skew.SetSkew(self->spin);
    self->rot += self->rot * skew * dt;
    self->velocity += self->force * (self->body->invMass * dt);
    self->angularMomentum += self->torque * dt;
    Matrix3__Orthonormalize(&self->rot);
    Mat33 toLocal = self->rot.Transposed();
    self->worldInvInertia.Assign((toLocal * self->body->invInertia).Times(self->rot));
    self->spin = self->angularMomentum * self->worldInvInertia;
}

// Adds to the spin and wakes the leaf up. The spin becomes angular momentum by the inertia in world space.
void Leaf__AddSpin(Leaf* self, const Vec3f* spin)
{
    Mat33 toLocal;
    toLocal.SetTransposed(self->rot);
    Mat33 worldInertia = toLocal * self->body->inertia * self->rot;
    self->angularMomentum += *spin * worldInertia;
    self->resting = 0;
}

}
