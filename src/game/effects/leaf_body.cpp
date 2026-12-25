// The rigid body of a leaf: its forces and one step of its motion.
#include "game/functions.h"
#include "game/water.h"

extern "C" {
extern F32 lbl_80405960;                // -0.01, drag
extern F32 lbl_80405964;                // 0, drag of the spin
extern Vec3f lbl_803E7434;              // gravity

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
    LeafMotion* motion = &self->motion;
    Leaf__ResetMotion(motion);
    self->motion.resting = resting;
    self->push.Zero();
    self->twist.Zero();
    Mtx44* m = self->matrix;
    if (m) {
        self->motion.rot.Set(*m);
        float x = m->m[3][0], y = m->m[3][1], z = m->m[3][2];
        self->motion.pos.x = x;
        motion->pos.y = y;
        motion->pos.z = z;
    }
}

// Moves the leaf and the matrix of its instance.
void LeafSystem__UpdateLeafTransform(Leaf* self, float dt)
{
    if (self->motion.resting == 0) {
        Leaf__SumForces(self, dt);
        Leaf__Integrate(self, dt);
        self->matrix->Set(self->motion.rot, self->motion.pos);
    }
}

// Sums up the forces: push and twist, drag, gravity.
void Leaf__SumForces(Leaf* self, float)
{
    self->motion.force = self->push;
    self->motion.torque = self->twist;
    self->motion.force += self->motion.velocity * lbl_80405960;
    self->motion.torque += self->motion.spin * lbl_80405964;
    self->motion.force += lbl_803E7434 * self->body->weight;
}

// One Euler step: place, orientation, momentum, then the inverse inertia in world space and the spin.
void Leaf__Integrate(Leaf* self, float dt)
{
    self->motion.pos += self->motion.velocity * dt;
    Mat33 skew;
    skew.SetSkew(self->motion.spin);
    self->motion.rot += self->motion.rot * skew * dt;
    self->motion.velocity += self->motion.force * (self->body->invMass * dt);
    self->motion.angularMomentum += self->motion.torque * dt;
    Matrix3__Orthonormalize(&self->motion.rot);
    Mat33 toLocal = self->motion.rot.Transposed();
    self->motion.worldInvInertia.Assign((toLocal * self->body->invInertia).Times(self->motion.rot));
    self->motion.spin = self->motion.angularMomentum * self->motion.worldInvInertia;
}

// Adds to the spin and wakes the leaf up. The spin becomes angular momentum by the inertia in world space.
void Leaf__AddSpin(Leaf* self, const Vec3f* spin)
{
    Mat33 toLocal;
    toLocal.SetTransposed(self->motion.rot);
    Mat33 worldInertia = toLocal * self->body->inertia * self->motion.rot;
    self->motion.angularMomentum += *spin * worldInertia;
    self->motion.resting = 0;
}

}
