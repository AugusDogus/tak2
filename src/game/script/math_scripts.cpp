// Script natives for maths: angles (in radians), random numbers, named points and vectors; also for collision layers and debug shapes.
#define OWNS_801DF968
#include "game/functions.h"
#include "game/files.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "math/geom.h"

extern "C" {
extern S32 lbl_80405F88;    // state of the random numbers
extern F32 lbl_80406F8C;    // 180 / pi

// Heading from the actor of the script to a point. The z of the point is on top of the stack, then x.
void GetYAngleToTarget(ts_Actor* ts, int thread) {
    float targetZ = ts_PopFloat(ts, thread);
    float targetX = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    float dz = targetZ - self->pos.z;
    float dx = targetX - self->pos.x;
    ts_PushFloat(ts, thread, Atan2N(dx, dz));
}

// The same relative to the heading of the actor, from -pi to pi.
void GetDeltaYAngleToTarget(ts_Actor* ts, int thread) {
    float targetZ = ts_PopFloat(ts, thread);
    float targetX = ts_PopFloat(ts, thread);
    CSimple* self = (CSimple*)ts->actorInfo.actor;
    float dz = targetZ - self->pos.z;
    float dx = targetX - self->pos.x;
    ts_PushFloat(ts, thread, WrapPi(Atan2N(dx, dz) - self->angles.y));
}

// Heading from one point to another. The z of the second point is on top of the stack, then its x, then z and x of the first.
void GetYAngle(ts_Actor* ts, int thread) {
    float toZ = ts_PopFloat(ts, thread);
    float toX = ts_PopFloat(ts, thread);
    float fromZ = ts_PopFloat(ts, thread);
    float fromX = ts_PopFloat(ts, thread);
    float dx = toX - fromX;
    float dz = toZ - fromZ;
    ts_PushFloat(ts, thread, Atan2N(dx, dz));
}

// The point at a distance from (x, z) on the way to the actor of the script. If the actor is there, the way is along z.
void GetIntermediatePoint(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float x = ts_PopFloat(ts, thread);
    if (distance == 0.0f) {
        ts_PushFloat(ts, thread, x);
        ts_PushFloat(ts, thread, z);
    } else {
        CActor* self = ts->actorInfo.actor;
        float dz = self->pos.z - z;
        float dx = self->pos.x - x;
        float length = sqrtf(dx * dx + dz * dz);
        if (length == 0.0f) {
            dz = distance;
            length = dz;
        }
        float t = distance / length;
        dz *= t;
        ts_PushFloat(ts, thread, dx * t + x);
        ts_PushFloat(ts, thread, z + dz);
    }
}

void GetRandomNum(ts_Actor* ts, int thread) {
    float max = ts_PopFloat(ts, thread);
    float min = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, RandRange(&lbl_80405F88, min, max));
}

void GetRandomInt(ts_Actor* ts, int thread) {
    int max = ts_PopInt(ts, thread);
    int min = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, Rand__RangeInt(&lbl_80405F88, min, max));
}

// Length of a vector.
void GetLength(ts_Actor* ts, int thread) {
    float a = ts_PopFloat(ts, thread);
    float b = ts_PopFloat(ts, thread);
    float c = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, sqrtf(c * c + (a * a + b * b)));
}

void GetSqrt(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, sqrtf(ts_PopFloat(ts, thread)));
}

// The base is on top of the stack.
void GetPow(ts_Actor* ts, int thread) {
    float base = ts_PopFloat(ts, thread);
    float exponent = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, powf(base, exponent));
}

// Pushes x, y, z of a point of the level, or the integer -1 three times if there is none with this name.
void GetNamedPoint(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    Vec3f* point = NamedPoint__FindByName((char*)&gDataPath, name, 0);
    if (point) {
        ts_PushFloat(ts, thread, point->x);
        ts_PushFloat(ts, thread, point->y);
        ts_PushFloat(ts, thread, point->z);
    } else {
        ts_PushInt(ts, thread, -1);
        ts_PushInt(ts, thread, -1);
        ts_PushInt(ts, thread, -1);
    }
    if (owned && name) delete[] name;
}

// The same for a name that ends in a number.
void GetNamedAndNumberedPoint(ts_Actor* ts, int thread) {
    int owned;
    char fullName[128];
    char* name = ts_PopString(ts, thread, &owned);
    int number = ts_PopInt(ts, thread);
    sprintf(fullName, "%s%d", name, number);
    Vec3f* point = NamedPoint__FindByName((char*)&gDataPath, fullName, 0);
    if (point) {
        ts_PushFloat(ts, thread, point->x);
        ts_PushFloat(ts, thread, point->y);
        ts_PushFloat(ts, thread, point->z);
    } else {
        ts_PushInt(ts, thread, -1);
        ts_PushInt(ts, thread, -1);
        ts_PushInt(ts, thread, -1);
    }
    if (owned && name) delete[] name;
}

// The same for a pointer from GetNamedPointFromName.
void GetNamedPointValues(ts_Actor* ts, int thread) {
    Vec3f* point = (Vec3f*)ts_PopInt(ts, thread);
    if (point) {
        ts_PushFloat(ts, thread, point->x);
        ts_PushFloat(ts, thread, point->y);
        ts_PushFloat(ts, thread, point->z);
    } else {
        ts_PushInt(ts, thread, -1);
        ts_PushInt(ts, thread, -1);
        ts_PushInt(ts, thread, -1);
    }
}

// Pushes a pointer to the point, 0 if there is none. The original never frees the name.
void GetNamedPointFromName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    ts_PushInt(ts, thread, (int)NamedPoint__FindByName((char*)&gDataPath, name, 0));
}

void GetCos(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, cosf(ts_PopFloat(ts, thread)));
}

void GetSin(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, sinf(ts_PopFloat(ts, thread)));
}

// Moves a pointer on by one word.
void IncDataPtr(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, ts_PopInt(ts, thread) + 4);
}

// Pushes the vector at an address.
void DeRefVect3P(ts_Actor* ts, int thread) {
    Vec3f* v = (Vec3f*)ts_PopInt(ts, thread);
    ts_PushFloat(ts, thread, v->z);
    ts_PushFloat(ts, thread, v->y);
    ts_PushFloat(ts, thread, v->x);
}

// The same for the address of a pointer to a vector.
void DeRefVect3PP(ts_Actor* ts, int thread) {
    Vec3f* v = *(Vec3f**)ts_PopInt(ts, thread);
    ts_PushFloat(ts, thread, v->z);
    ts_PushFloat(ts, thread, v->y);
    ts_PushFloat(ts, thread, v->x);
}

// Switches the mesh parts and static boxes of a layer (0 to 31) on.
void Collision__EnableLayer(ts_Actor* ts, int thread) {
    int layer = ts_PopInt(ts, thread);
    CCollisionMgr__SetLayer(gCollision, layer, 1);
}

void Collision__DisableLayer(ts_Actor* ts, int thread) {
    int layer = ts_PopInt(ts, thread);
    CCollisionMgr__SetLayer(gCollision, layer, 0);
}

// Wraps an angle to -pi to pi. A value beyond 1000 gives 0.
void Math__NormalAngle(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, WrapPi(ts_PopFloat(ts, thread)));
}

// The second angle on the stack minus the top one, wrapped in the same way.
void Math__AngleDelta(ts_Actor* ts, int thread) {
    float from = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, WrapPi(ts_PopFloat(ts, thread) - from));
}

void Math__Sqrt(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, sqrtf(ts_PopFloat(ts, thread)));
}

// The base is on top of the stack.
void Math__Pow(ts_Actor* ts, int thread) {
    float base = ts_PopFloat(ts, thread);
    float exponent = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, powf(base, exponent));
}

void Math__Sin(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, sinf(ts_PopFloat(ts, thread)));
}

void Math__Cos(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, cosf(ts_PopFloat(ts, thread)));
}

// The vector functions from here on have x on top of the stack, except RotateVector.
void Math__Vector3Length(ts_Actor* ts, int thread) {
    Vec3f v;
    Vec3f& r = v;
    v.x = ts_PopFloat(ts, thread);
    r.y = ts_PopFloat(ts, thread);
    r.z = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, v.Length());
}

void Math__Vector3LengthSquared(ts_Actor* ts, int thread) {
    Vec3f v;
    Vec3f& r = v;
    v.x = ts_PopFloat(ts, thread);
    r.y = ts_PopFloat(ts, thread);
    r.z = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, LenSq(v));
}

void Math__Vector2Length(ts_Actor* ts, int thread) {
    Vec2f v;
    Vec2f& r = v;
    v.x = ts_PopFloat(ts, thread);
    r.y = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, v.Length());
}

void Math__Vector2LengthSquared(ts_Actor* ts, int thread) {
    Vec2f v;
    Vec2f& r = v;
    v.x = ts_PopFloat(ts, thread);
    r.y = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, v.LenSq());
}

// Pushes the vector with length 1. A vector without length stays as it is.
void Math__Vector3SafeNormalize(ts_Actor* ts, int thread) {
    Vec3f v;
    Vec3f& r = v;
    v.x = ts_PopFloat(ts, thread);
    r.y = ts_PopFloat(ts, thread);
    r.z = ts_PopFloat(ts, thread);
    Normalize(r);
    ts_PushFloat(ts, thread, Z(v));
    ts_PushFloat(ts, thread, Y(v));
    ts_PushFloat(ts, thread, v.x);
}

// Pushes x and z of the point at a distance from (x, z) in the direction of a heading.
void MathUtil__SetPointPosXZ(ts_Actor* ts, int thread) {
    PORT_TEMP0(Vec3f, from);
    Vec3f& r = from;
    from.x = ts_PopFloat(ts, thread);
    r.z = ts_PopFloat(ts, thread);
    float distance = ts_PopFloat(ts, thread);
    float yaw = ts_PopFloat(ts, thread);
    Vec3f to;
    MathUtil__OffsetPointXZByAngle(yaw * lbl_80406F8C, distance, &r, &to);
    ts_PushFloat(ts, thread, to.x);
    ts_PushFloat(ts, thread, to.z);
}

// Debug sphere. The color is an index: 0 to 7 are red, green, blue, cyan, magenta, yellow, white and black, 8 to 15 the same but
// transparent, 16 is invisible.
void ScriptDrawSphere(ts_Actor* ts, int thread) {
    PORT_TEMP0(Vec3f, center);
    Vec3f& r = center;
    center.x = ts_PopFloat(ts, thread);
    r.y = ts_PopFloat(ts, thread);
    r.z = ts_PopFloat(ts, thread);
    float radius = ts_PopFloat(ts, thread);
    int color = ts_PopInt(ts, thread);
    DebugDraw__Sphere_801BDB9C(&r, color, radius);
}

// Debug line from a point in the direction of a heading. The colors are those of ScriptDrawSphere.
void ScriptDrawHeading(ts_Actor* ts, int thread) {
    Mtx33 rot;
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float yaw = ts_PopFloat(ts, thread);
    float length = ts_PopFloat(ts, thread);
    int color = ts_PopInt(ts, thread);
    rot.SetRotY(yaw);
    Vec3f ahead(0.0f, 0.0f, length);
    Vec3f from(x, y, z);
    Vec3f to = from + ahead * rot;
    DebugDraw__Line_801BDA74(&from, &to, color);
}

// Rotates a vector about x, then z, then y. Both arguments have z on top of the stack, first the angles, then the vector.
// Pushes x, y, z.
void RotateVector(ts_Actor* ts, int thread) {
    Vec3f v;
    Vec3f result;
    Vec3f angles;
    Mtx33 rot;
    angles.z = ts_PopFloat(ts, thread);
    angles.y = ts_PopFloat(ts, thread);
    angles.x = ts_PopFloat(ts, thread);
    SetZ(v, ts_PopFloat(ts, thread));
    SetY(v, ts_PopFloat(ts, thread));
    v.x = ts_PopFloat(ts, thread);
    rot.SetEuler(angles);
    result = v * rot;
    ts_PushFloat(ts, thread, result.x);
    ts_PushFloat(ts, thread, result.y);
    ts_PushFloat(ts, thread, result.z);
}
}
