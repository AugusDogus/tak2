// Script natives of the plant men and other creatures that turn a bone: heading to the player and bones under script control.
#include "game/functions.h"
#include "game/actor.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/script.h"
#include "game/world.h"

// Atan2 of math/geom.h with the zero as an argument, which gives other code.
static inline float ArcTan(float y, float x, float zero) {
    if (x == zero) {
        if (y == zero) return zero;
        if (y > zero) return kPI * 0.5f;
        return -kPI * 0.5f;
    }
    return atan2f(y, x);
}
static inline float AtMost(float a, float limit) { if (a > limit) a = limit; return a; }

extern "C" {
// Arguments: id of an attached emitter, seconds between two particles.
void Attacher__EmitterUpdateDelay(ts_Actor* ts, int thread) {
    int emitter = ts_PopInt(ts, thread);
    float interval = ts_PopFloat(ts, thread);
    if (emitter) Emitter__SetEmitRate(Attacher__GetEmitter(emitter), interval, 0);
}

// Turns an angle towards the nearest player. Arguments: ControlSurface that gets the new angle or 0, angle, largest speed
// in radians per second. Pushes the new angle.
void HomePlantmanInOnAvatar(ts_Actor* ts, int thread) {
    ControlSurface* surface = (ControlSurface*)ts_PopInt(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    float dt = gTime.dt;
    Vec3f point = self->pos;
    Vec3f& pos = point;
    float distance;
    CActor* avatar = (CActor*)CWorld__FindNearestPlayer(gWorld, &pos, &distance);
    if (avatar) {
        pos = avatar->pos;
        Vec3f d = pos - self->pos;
        float heading = ArcTan(d.x, d.z, 0.0f);
        // Both angles are wrapped without using the results.
        WrapPi(heading);
        WrapPi(angle);
        float turn = WrapPi(heading - angle);
        float step = speed * dt;
        float amount = AtMost(step, Abs(turn));
        if (turn < 0.0f) amount = -amount;
        angle += amount;
        if (surface) ControlSurface__SetAngle(surface, angle);
    }
    ts_PushFloat(ts, thread, angle);
}

// Computes the heading to the nearest player, but pushes 0. The argument is not used.
void PlantminiGetHeading(ts_Actor* ts, int thread) {
    ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    float result = 0.0f;
    Vec3f point = self->pos;
    Vec3f& pos = point;
    float distance;
    CActor* avatar = (CActor*)CWorld__FindNearestPlayer(gWorld, &pos, &distance);
    if (avatar) {
        pos = avatar->pos;
        Vec3f d = pos - self->pos;
        WrapPiN(Yaw(d));
    }
    ts_PushFloat(ts, thread, result);
}

// Arguments: name of a bone, a number that is not used. Pushes a new ControlSurface for the bone.
void GetControlSurface(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    ControlSurface* surface = new ControlSurface(name, self->ts->skeleton);
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, (int)surface);
}

// Pushes 0, the new value for the variable that held the ControlSurface.
void DeleteControlSurface(ts_Actor* ts, int thread) {
    ControlSurface* surface = (ControlSurface*)ts_PopInt(ts, thread);
    if (surface) {
        delete surface;
        surface = 0;
    }
    ts_PushInt(ts, thread, (int)surface);
}
}
