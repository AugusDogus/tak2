// Rails that the snowboard grinds on. A rail is a pair of paths whose names differ in the last letter, a or b.
#define OWNS_8016AB04
#include "game/functions.h"
#include "game/path.h"
#include "math/geom.h"

extern "C" {
char* strcpy(char* to, const char* from);
U32 strlen(const char* s);
float cosf(float a);
PathManager* PathMgr() asm("GetPathMgr");
Path* FindPathInGroup(PathManager* paths, const char* name, int mask) asm("PathManager__FindPath");
int GroupMask(PathManager* paths, const char* group) asm("PathManager__GetGroupMask");
}

static inline Vec3f operator/(const Vec3f& v, float s) { return v * (1.0f / s); }
static inline bool SameSign(float a, float b)
{
    if (a == 0.0f || b == 0.0f) return true;
    if (a < 0.0f && b < 0.0f) return true;
    return a > 0.0f && b > 0.0f;
}

extern "C" {
// The other path of the rail.
Path* Rail__GetOtherPath(Path* path)
{
    char name[64];
    strcpy(name, path->name);
    if (name[strlen(name) - 1] == 'A' || name[strlen(name) - 1] == 'a') name[strlen(name) - 1] = 'b';
    else if (name[strlen(name) - 1] == 'B' || name[strlen(name) - 1] == 'b') name[strlen(name) - 1] = 'a';
    return FindPathInGroup(PathMgr(), name, GroupMask(PathMgr(), "rail"));
}

// Point in the middle of the rail.
Vec3f Rail__EvaluateAtDistance(Path* path, float distance)
{
    Path* other = Rail__GetOtherPath(path);
    Vec3f a, b, middle;
    a = path->EvaluateAtDistance(distance);
    b = other->EvaluateAtDistance(distance);
    middle = a + (b - a) * 0.5f;
    return middle;
}

// Direction of the rail, the mean of the two tangents.
Vec3f Rail__GetTangentAtDistance(Path* path, float distance)
{
    Path* other = Rail__GetOtherPath(path);
    Vec3f a, b, direction;
    a = path->GetTangentAtDistance(distance);
    b = other->GetTangentAtDistance(distance);
    direction = (a + b) / 2.0f;
    return direction;
}

// Whether something that moves with velocity leaves the rail: it is within 0.5 of an end and moves out over it.
int Rail__IsLeavingAtEnd(Path* path, float distance, Vec3f* velocity)
{
    float margin = 0.5f;
    int leaves = 0;
    if (distance <= margin || distance >= CPath__GetLength(path) - margin) {
        Vec3f direction;
        direction = Rail__GetTangentAtDistance(path, distance);
        Vec3f& out = direction;
        if (distance < margin) out = Vec3f(-out.x, -out.y, -out.z);
        if (Dot(*velocity, out) > 0.0f) leaves = 1;
    }
    return leaves;
}

// The way in which something that moves with velocity takes the rail: 1 along its direction, -1 against it. On a course with the
// path "TheRightWay" the rail is taken forward along the course, unless the velocity is within 60 degrees of the way back.
float Rail__GetRideDirection(const Vec3f* velocity, const Vec3f* direction, const Vec3f* pos)
{
    Vec3f v;
    float limit = 0.0f;
    Path* course = FindPathInGroup(PathMgr(), "TheRightWay", GroupMask(PathMgr(), "TheRightWay"));
    if (course) {
        float distance = course->GetNearestDistance(*pos);
        Vec3f forward = course->GetTangentAtDistance(distance);
        if (Dot(*direction, forward) >= 0.0f) limit = cosf(Rad(120.0f));
        else limit = cosf(Rad(60.0f));
    }
    v = *velocity;
    if (!SameSign(velocity->y, direction->y)) SetY(v, 0.0f);
    if (LenSq(v) == 0.0f) v = *velocity;
    NormFast(v);
    return Dot(v, *direction) < limit ? -1.0f : 1.0f;
}
}
