// The tyre force models of a wheel, its spin and its tracks, and the table of treads and surfaces behind the friction.
#define OWNS_800ECCD0
#include "game/functions.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "game/actor.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/offset.h"
#include "game/rigid_body.h"
#include "game/vehicle.h"

// Wheel::state and TireForce::state of a wheel on the ground. Bit 0 is set in the models in which the tyre slides.
enum TireState {
    kTireSliding = 1,
    kTireHolds = 4,             // held by the brake, no sliding
    kTireLockedSlide = 5,       // held by the brake, slides over the ground
    kTireRolls = 6,
    kTireSpinSlide = 7,         // turns and slides
    kTireNoSlip = 0x10          // added to kTireSpinSlide when there is no direction to slide in
};

extern "C" {
extern void* const lbl_803665F0[];      // vtable of WheelSurfaceTable

int Wheel__SlideForce(Wheel* wheel, float x, float z, float unused, float extraLoad, TireForce* out);
}

// Dynamic friction in the direction (x, z) of the contact frame. The friction limit is an ellipse with the lateral and
// the longitudinal coefficient as half axes. Returns 0 if the direction is zero.
extern "C" int Wheel__SlideForce(Wheel* wheel, float x, float z, float unused, float extraLoad, TireForce* out)
{
    if (!(Abs(x) > 0.0001f) && !(Abs(z) > 0.0001f)) return 0;
    float lat = z * wheel->friction.latDynamicCOF;
    float lon = x * wheel->friction.longDynamicCOF;
    float product = wheel->friction.latDynamicCOF * wheel->friction.longDynamicCOF;
    float k = sqrtf((product * product) / (lon * lon + lat * lat));
    Vec3f& force = out->contactForce;
    force.x = x * k * (wheel->load + extraLoad);
    force.y = wheel->load;
    force.z = z * k * (wheel->load + extraLoad);
    out->force = wheel->contactRot * force;
    out->grip.Set(force.x / wheel->stiffness.x - wheel->springOffset.x, 0.0f, force.z / wheel->stiffness.z - wheel->springOffset.z);
    return 1;
}

// The wheel stands still and the tyre holds: the force is that of the spring and the damper. Returns 0 if it is more than
// the static friction. minTorque and maxTorque: the engine torques that the brake can hold.
extern "C" int Wheel__SolveStatic(Wheel* wheel, F32* minTorque, F32* maxTorque, TireForce* out, float extraLoad)
{
    out->state = kTireHolds;
    Vec3f& force = out->contactForce;
    force = (wheel->gripOffset + wheel->springOffset) * wheel->stiffness - wheel->slipVel * wheel->damping;
    force.y = wheel->gripLoad;
    float limit = force.y + extraLoad;
    float x = force.x / wheel->friction.latStaticCOF;
    float z = force.z / wheel->friction.longStaticCOF;
    if (x * x + z * z > limit * limit) return 0;
    *minTorque = force.z * wheel->radius;
    *maxTorque = *minTorque + wheel->staticBrakeTorque;
    *minTorque = *minTorque - wheel->staticBrakeTorque;
    out->grip = wheel->gripOffset;
    out->spinSpeed = 0.0f;
    out->force = wheel->contactRot * force;
    return 1;
}

// The wheel stands still and slides: against its movement, or along `direction` if it does not move. minTorque and
// maxTorque as in Wheel__SolveStatic.
extern "C" int Wheel__SolveLockedSlide(Wheel* wheel, Vec3f* direction, F32* minTorque, F32* maxTorque, float extraLoad, TireForce* out)
{
    Vec3f& slip = wheel->slipVel;
    if (!Wheel__SlideForce(wheel, -slip.x, -slip.z, slip.z, extraLoad, out) &&
        !Wheel__SlideForce(wheel, direction->x, direction->z, slip.z, extraLoad, out)) return 0;
    out->spinSpeed = 0.0f;
    *minTorque = out->contactForce.z * wheel->radius;
    *maxTorque = *minTorque + wheel->staticBrakeTorque;
    *minTorque = *minTorque - wheel->staticBrakeTorque;
    out->state = kTireLockedSlide;
    return 1;
}

// The wheel rolls without sliding: what the damping and the brake leave of the engine torque drives it. Returns 0 if that
// is more than the static friction, unless the wheel accepts any force.
extern "C" int Wheel__SolveRolling(Wheel* wheel, float engineTorque, float extraLoad, TireForce* out)
{
    out->state = kTireRolls;
    float torque = engineTorque - wheel->rollSpeed * (wheel->internalDamping + wheel->friction.rollDamping);
    if (!(wheel->rollSpeed < 0.0f)) torque -= wheel->dynamicBrakeTorque;
    else torque += wheel->dynamicBrakeTorque;
    Vec3f& force = out->contactForce;
    force.x = (wheel->gripOffset.x + wheel->springOffset.x) * wheel->stiffness.x - wheel->slipVel.x * wheel->damping.x;
    force.y = wheel->load;
    float limit = force.y + extraLoad;
    force.z = torque / wheel->radius;
    float x = force.x / wheel->friction.latStaticCOF;
    float z = force.z / wheel->friction.longStaticCOF;
    if (wheel->unk_0A8 == 0 && wheel->unk_0AC == 0 && !(x * x + z * z <= limit * limit)) return 0;
    Vec3f& f = out->contactForce;
    out->force = wheel->contactRot * f;
    out->grip.x = wheel->gripOffset.x;
    out->grip.y = 0.0f;
    out->grip.z = f.z / wheel->stiffness.z - wheel->springOffset.z;
    out->spinSpeed = wheel->rollSpeed;
    return 1;
}

// The wheel turns and slides: in the direction in which the rim moves over the ground or, if it does not, in that of the
// force that would keep it rolling. Without either only the load acts, and the result is 0. The rest of the engine torque
// turns the wheel.
extern "C" int Wheel__SolveSpinSlide(Wheel* wheel, TireForce* out, float engineTorque, float extraLoad)
{
    out->state = kTireSpinSlide;
    out->spinSpeed = wheel->spinSpeed;
    float x = -wheel->slipVel.x;
    float rimSpeed = wheel->spinSpeed * wheel->radius;
    if (!(wheel->spinSlideClamp < 0.0f)) {
        if (!(rimSpeed <= wheel->spinSlideClamp)) rimSpeed = wheel->spinSlideClamp;
        else if (!(rimSpeed >= -wheel->spinSlideClamp)) rimSpeed = -wheel->spinSlideClamp;
    }
    if (!Wheel__SlideForce(wheel, x, rimSpeed - wheel->slipVel.z, 0.0f, extraLoad, out)) {
        float torque = engineTorque - wheel->spinSpeed * (wheel->internalDamping + wheel->friction.rollDamping);
        if (!(wheel->spinSpeed < 0.0f)) torque -= wheel->dynamicBrakeTorque;
        else torque += wheel->dynamicBrakeTorque;
        Vec3f& offset = wheel->springOffset;
        if (!Wheel__SlideForce(wheel, (wheel->gripOffset.x + offset.x) * wheel->stiffness.x - wheel->slipVel.x * wheel->damping.x,
                         torque / wheel->radius, 0.0f, extraLoad, out)) {
            Vec3f& force = out->contactForce;
            force.x = 0.0f;
            force.y = wheel->load;
            force.z = 0.0f;
            out->force = wheel->contactRot * force;
            out->grip.Set(-offset.x, 0.0f, -offset.z);
            out->state |= kTireNoSlip;
            wheel->spinning = 1;
            wheel->torque = engineTorque;
            wheel->spinDamping = wheel->internalDamping + wheel->friction.rollDamping;
            return 0;
        }
    }
    wheel->spinning = 1;
    wheel->torque = engineTorque - out->contactForce.z * wheel->radius;
    wheel->spinDamping = wheel->internalDamping + wheel->friction.rollDamping;
    return 1;
}

// Takes the result of a force model over: the force goes to the space of the body, the grip point to world space.
extern "C" void Wheel__ApplyTireForce(Wheel* wheel, TireForce* result)
{
    wheel->force = result->force * wheel->mountRot;
    wheel->grip = wheel->contactRot * result->grip * wheel->worldMountRot + wheel->hitPos;
    if (wheel->ground) wheel->gripLocal = wheel->ground->ActorInterface_v06(wheel->grip);
    wheel->spinSpeed = result->spinSpeed;
    wheel->state = result->state;
}

// Turns the wheel for dt seconds. One with a torque of its own changes its speed, at most 200 radians per second; the
// brake stops it when the torque is within what it holds.
extern "C" void Wheel__UpdateSpin(Wheel* wheel, float dt)
{
    if (wheel->spinning) {
        if (wheel->spinSpeed < -0.001f || !(wheel->spinSpeed <= 0.001f)) {
            float change = wheel->torque - wheel->spinSpeed * wheel->spinDamping;
            if (!(wheel->spinSpeed < 0.0f)) change -= wheel->dynamicBrakeTorque;
            else change += wheel->dynamicBrakeTorque;
            change = change * (wheel->invInertia * dt);
            if (((wheel->spinSpeed >= 0.0f && change < -wheel->spinSpeed) || (wheel->spinSpeed <= 0.0f && !(change <= wheel->spinSpeed))) &&
                !(wheel->torque <= -wheel->staticBrakeTorque) && !(wheel->torque >= wheel->staticBrakeTorque)) {
                wheel->spinSpeed = 0.0f;
            } else {
                wheel->spinSpeed += change;
                if (wheel->spinSpeed > 200.0f) wheel->spinSpeed = 200.0f;
                else if (!(wheel->spinSpeed >= -200.0f)) wheel->spinSpeed = -200.0f;
            }
        } else {
            float torque = wheel->torque;
            if (torque < -wheel->staticBrakeTorque || !(torque <= wheel->staticBrakeTorque)) {
                if (!(torque < 0.0f)) torque -= wheel->dynamicBrakeTorque;
                else torque += wheel->dynamicBrakeTorque;
                wheel->spinSpeed = wheel->invInertia * torque * dt;
            }
        }
    }
    wheel->spinAngle += wheel->spinSpeed * dt;
    wheel->spinAngle = WrapPiN(wheel->spinAngle);
    Wheel__UpdateMaterial(wheel);
}

// Extends the tyre track while the wheel slides on the ground, along its movement in the plane of the ground.
extern "C" void Wheel__UpdateTrack(Wheel* wheel)
{
    if (!wheel->track) return;
    if (wheel->hitGround && (wheel->state & kTireSliding)) {
        CRigidBody* body = wheel->body;
        Vec3f vel(body->vel + Cross(body->angVel, wheel->localPos) * body->rot);
        vel -= wheel->hitNormal * Dot(wheel->hitNormal, vel);
        TireTrack__Update(wheel->track, &wheel->hitPos, &vel, 1);
    } else {
        Vec3f vel;      // not used by the call
        TireTrack__Update(wheel->track, &wheel->hitPos, &vel, 0);
    }
}

// Constructor
extern "C" WheelSurfaceTable* WheelSurfaceTable__ctor(WheelSurfaceTable* self)
{
    TableSet__Construct(self);
    OFF(const void*, self, 0x10) = lbl_803665F0;
    self->rowTypes = 0;
    self->columnTypes = 0;
    return self;
}

// Destructor
extern "C" void WheelSurfaceTable__dtor(WheelSurfaceTable* self, int flags)
{
    OFF(const void*, self, 0x10) = lbl_803665F0;
    self->WheelSurfaceTable::Clear();
    GridBase__Destroy(self, flags);
}

// Sets the treads and the surfaces of an empty table.
extern "C" int WheelSurfaceTable__SetTypes(WheelSurfaceTable* self, NameTable* rows, NameTable* columns)
{
    if (self->rowTypes || !rows || self->columnTypes || !columns) return 0;
    self->rowTypes = rows;
    self->columnTypes = columns;
    int rowCount = rows->count;
    self->rowCount = rowCount;
    int columnCount = columns->count;
    self->columnCount = columnCount;
    self->pairCount = rowCount * columnCount;
    return 1;
}

void WheelSurfaceTable::Clear()
{
    SurfacePairTable::Clear();
    rowTypes = 0;
    columnTypes = 0;
    rowCount = 0;
    columnCount = 0;
}

int WheelSurfaceTable::FindRow(const char* name) { return CSurfaceTable__FindType(rowTypes, name, -1); }

int WheelSurfaceTable::FindColumn(const char* name) { return CSurfaceTable__FindType(columnTypes, name, -1); }

int WheelSurfaceTable::GetPair(int row, int column)
{
    if (row < 0 || row >= rowCount || column < 0 || column >= columnCount) return -1;
    return row * columnCount + column;
}

// Names of the row and the column of a pair. Returns 0 if there is no such pair.
int WheelSurfaceTable::GetPairNames(int pair, const char** row, const char** column)
{
    if (pair < 0) return 0;
    int i = pair / columnCount;
    if (i >= rowCount) return 0;
    *row = rowTypes->GetEntryName(i);
    *column = columnTypes->GetEntryName(pair - i * columnCount);
    return 1;
}

extern "C" const char* WheelSurfaceTable__GetRowName(WheelSurfaceTable* self, int row) { return self->rowTypes->GetEntryName(row); }

extern "C" const char* WheelSurfaceTable__GetColumnName(WheelSurfaceTable* self, int column) { return self->columnTypes->GetEntryName(column); }
