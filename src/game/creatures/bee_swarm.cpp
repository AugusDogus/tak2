// CBeeSwarm: a cloud of bee particles that trails after its actor and is filled and emptied bee by bee.
#define OWNS_800B0C60
#include "game/functions.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/particle.h"

enum { kSwarmSize = 35 };
// Sent when an avatar is taken out of the game (CAvatar__Kill).
enum { kEventAvatarOut = EVENT_TO_LEVEL | EVENT_TO_GAME | 0x39 };

extern "C" {
extern S32 lbl_80405F88;                // random seed

unsigned SpawnParticle(const char* name, Vec3f* pos, Vec3f* vel, F32* speed, Vec3f*, void (*onFree)(CBeeSwarm*, unsigned), void* arg,
                       float, float) asm("Particle__SpawnOwned");
int Particle_SetVelocity(unsigned id, const Vec3f* vel) asm("Particle__SetOwnedVelocity");

Vec3f CBeeSwarm__RandomPointNear(CBeeSwarm* self, Vec3f center);
void CBeeSwarm__OnParticleFreed(CBeeSwarm* self, unsigned particle);
void CBeeSwarm__ForgetParticle(CBeeSwarm* self, unsigned particle);
int CBeeSwarm__AddBee(CBeeSwarm* self, int index);
int CBeeSwarm__RemoveBee(CBeeSwarm* self, int index);
int CBeeSwarm__OwnSaveSize(CBeeSwarm* self);
}

// SwarmBee::particle holds the id of a Particle.
static inline unsigned ParticleId(const SwarmBee& bee) { return (unsigned)(Particle*)bee.particle; }

CBeeSwarm::CBeeSwarm() : bees(8, 8)
{
    bees.Clear();
    maxBees = kSwarmSize;
    radius = 2.0f;
}

CBeeSwarm::~CBeeSwarm()
{
    for (int i = bees.count - 1; i >= 0; i--) CBeeSwarm__RemoveBee(this, i);
}

// Random point near center, on the side of the positive axes: three random weights with the sum 1, scaled by at most radius.
extern "C" Vec3f CBeeSwarm__RandomPointNear(CBeeSwarm* self, Vec3f center)
{
    int a = Rand__RangeInt(&lbl_80405F88, 0, 20000);
    int b = Rand__RangeInt(&lbl_80405F88, 0, 20000);
    int c = Rand__RangeInt(&lbl_80405F88, 0, 20000);
    int sum = a + b + c;
    Vec3f weights((float)a / sum, (float)b / sum, (float)c / sum);
    Vec3f& w = weights;
    float r = RandRange(&lbl_80405F88, 0.0f, 1.0f);
    Vec3f p(w.x * r * self->radius, w.y * r * self->radius, w.z * r * self->radius);
    p = p + center;
    return p;
}

// Called by the particle system when the particle of a bee is freed.
extern "C" void CBeeSwarm__OnParticleFreed(CBeeSwarm* self, unsigned particle)
{
    if (self) CBeeSwarm__ForgetParticle(self, particle);
}

// Forgets the bee with this particle.
extern "C" void CBeeSwarm__ForgetParticle(CBeeSwarm* self, unsigned particle)
{
    int count = self->bees.Count();
    for (int i = 0; i < count; i++)
        if (ParticleId(self->bees[i]) == particle) self->bees.RemoveAt(i);
}

// Inserts before element i, or at the end if there is no such element.
static inline int InsertBee(Array<SwarmBee>& bees, int i, const SwarmBee& bee)
{
    if (i < 0 || i > bees.count) i = bees.count;
    return bees.Insert(i, bee);
}

// Adds a bee before element index. It appears at the previous position of the swarm and flies to a random point near the
// present one. Every second bee circles the other way round.
extern "C" int CBeeSwarm__AddBee(CBeeSwarm* self, int index)
{
    SwarmBee bee;
    InsertBee(self->bees, index, bee);
    self->bees[index].position = self->startPosition;
    self->bees[index].goal = CBeeSwarm__RandomPointNear(self, self->lastPosition);
    self->bees[index].leash = RandRange(&lbl_80405F88, 0.2f, 0.35f);
    Vec3f way = self->bees[index].goal - self->bees[index].position;
    if (way.Length() > self->bees[index].leash) self->bees[index].velocity = Unit(way) * self->bees[index].leash;
    else self->bees[index].velocity = way;
    self->bees[index].age = 0.0f;       // the speed of the particle
    self->bees[index].particle = (Particle*)SpawnParticle("BeeSwarm", &self->bees[index].position, &self->bees[index].velocity,
                                                          &self->bees[index].age, 0, CBeeSwarm__OnParticleFreed, self, 1.0f, 1.0f);
    if ((index & 1) == 0) {
        float orbitSpeed = Particle__GetOwnedOrbitSpeed(ParticleId(self->bees[index]));
        Particle__SetOwnedOrbitSpeed(ParticleId(self->bees[index]), -orbitSpeed);
    }
    return 1;
}

// Removes bee index and its particle; 0 if there is no such bee.
extern "C" int CBeeSwarm__RemoveBee(CBeeSwarm* self, int index)
{
    int removed = 1;
    if (index >= self->bees.Count()) {
        removed = 0;
    } else {
        SwarmBee& bee = self->bees.At(index);
        Particle__KillOwned(bee.particle, 0);
        bee.particle = 0;
        self->bees.RemoveAt(index);
    }
    return removed;
}

void CBeeSwarm::HandleEvent(int id, void* data, CActor* sender)
{
    if (id == kEventAvatarOut) {
        CActor__MarkForDeath(this, 0.0f);
        gone = 1;
    }
    CSimple::HandleEvent(id, data, sender);
}

int CBeeSwarm::Simple_v45()
{
    if (!CMover::Simple_v45()) return 0;
    lastPosition = CActor::pos;
    startPosition = lastPosition;
    gone = 0;
    leaving = 0;
    arriving = 1;
    return 1;
}

// Number of bees that come or go in this frame: two thirds of a full swarm in a second, at least one.
static inline int BeesPerFrame(CBeeSwarm* self, float dt)
{
    float part = dt * 0.66f;
    return (int)((float)self->maxBees * part);
}

// Lets bees arrive or leave, then moves the others: their goals move with the swarm, and a bee that has reached its goal
// gets a new one.
void CBeeSwarm::Protagonist_v27(F32 dt)
{
    CMover::Protagonist_v27(dt);
    if (gTime.mode == Clock::kPaused) return;
    if (leaving == 1) {
        int n = BeesPerFrame(this, dt);
        if (n <= 0) n = 1;
        int count = bees.Count();
        if (count < n) n = count;
        int index = count - 1;
        while (n > 0) {
            CBeeSwarm__RemoveBee(this, index);
            index--;
            n--;
        }
        if (bees.Count() == 0) {
            gone = 1;
            CActor__MarkForDeath(this, 0.0f);
        }
    } else if (arriving == 1) {
        int n = BeesPerFrame(this, dt);
        if (n <= 0) n = 1;
        if (bees.Count() + n > maxBees) n = maxBees - bees.Count();
        for (int i = 0; i < n; i++) CBeeSwarm__AddBee(this, bees.Count());
        if (bees.Count() == kSwarmSize) arriving = 0;
    }
    if (gone) return;
    Vec3f now = CActor::pos;
    Vec3f moved = now - lastPosition;
    lastPosition = now;
    int count = bees.Count();
    for (int i = 0; i < count; i++) {
        SwarmBee& bee = bees.At(i);
        bee.goal = bee.goal + moved;
        Vec3f way = bee.goal - bee.position;
        if (way.Length() > bee.leash) {
            bee.velocity = Unit(way) * bee.leash;
            bee.position = bee.position + bee.velocity;
        } else {
            bee.position = bee.goal;
            bee.goal = CBeeSwarm__RandomPointNear(this, lastPosition);
        }
        Particle_SetVelocity(ParticleId(bee), &bee.velocity);
        Particle__SetOwnedWorldPosition(ParticleId(bee), &bee.position);
    }
}

// The swarm goes only after the last bee has left.
int CBeeSwarm::Actor_v08()
{
    int removable = gone != 0;
    leaving = 1;
    return removable;
}

int CBeeSwarm::Actor_v23(void* record, int save) { return CBeeSwarm::Actor_v22(); }

int CBeeSwarm::Actor_v22() { return CBeeSwarm__OwnSaveSize(this); }

// Size of the swarm's own save record: nothing is saved, the values of the base classes are left out too.
extern "C" int CBeeSwarm__OwnSaveSize(CBeeSwarm* self) { return 0; }
