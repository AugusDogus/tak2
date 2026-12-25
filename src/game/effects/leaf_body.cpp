// The rigid body of a leaf: its forces and one step of its motion.
#include "game/functions.h"
#include "game/water.h"

static F32 kLeafGravity = 9.8f;         // not used
static F32 kLeafDrag = -0.01f;
static F32 kLeafSpinDrag = 0.0f;

static Vec3f kLeafGravityVec(0.0f, -9.8f, 0.0f);
static Vec3f kLeafDown(0.0f, -1.0f, 0.0f);    // not used

extern "C" {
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

// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept their
// constants. The constants are retail's, the code is a guess.
// These two probably set up a kind of leaves by the size of a leaf.
void Leaf__Dropped1(LeafType* self, float size) { self->height = size * 0.5f; }

void Leaf__Dropped2(LeafType* self, float width)
{
    float size = width * 0.5f;
    self->weight = 1.0f;
    self->height = size * 0.3f;
    self->invMass = size * 0.2f;
    if (size < 1e-7f) size = 0.01f;
    self->mass = size * size * size * 8.0f;
}

// The inertia of a cube.
void Leaf__Dropped3(LeafType* self, float size)
{
    self->invMass = 1.0f / self->mass;
    float k = self->mass * size * size * (1.0f / 3.0f);
    self->inertia.SetDiag(k, k, k);
    k = 3.0f / (self->mass * size * size);
    self->invInertia.SetDiag(k, k, k);
}

void Leaf__Dropped4(Leaf* self)
{
    self->push.Zero();
    self->twist.Zero();
}

// Stops the leaf and takes its place from the matrix of the instance.
void Leaf__StopAtMatrix(Leaf* self, int resting)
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
void Leaf__Move(Leaf* self, float dt)
{
    if (self->motion.resting == 0) {
        Leaf__SumForces(self, dt);
        Leaf__Integrate(self, dt);
        self->matrix->Set(self->motion.rot, self->motion.pos);
    }
}

// A guess, see Leaf__Dropped1.
void Leaf__Dropped5(Leaf* self)
{
    self->motion.velocity.Zero();
    self->motion.rot.SetIdentity();
}

// Sums up the forces: push and twist, drag, gravity.
void Leaf__SumForces(Leaf* self, float)
{
    self->motion.force = self->push;
    self->motion.torque = self->twist;
    self->motion.force += self->motion.velocity * kLeafDrag;
    self->motion.torque += self->motion.spin * kLeafSpinDrag;
    self->motion.force += kLeafGravityVec * self->body->weight;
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

// These two are guesses as well, see Leaf__Dropped1.
float Leaf__Dropped6(const Vec3f* v)
{
    float lengthSq = LenSq(*v);
    if (lengthSq < 1e-7f) return lengthSq;
    return 1.0f / lengthSq;
}

void Leaf__Dropped7(Vec3f* v)
{
    float lengthSq = LenSq(*v);
    if (lengthSq < 1e-7f) return;
    *v *= 1.0f / lengthSq;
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
