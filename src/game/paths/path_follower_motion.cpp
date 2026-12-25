// PathFollower: speed, movement along the path, orientation, random paths between two bounding paths, saving.
#define OWNS_801FD57C
#include "game/functions.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/query.h"
#include "game/script.h"
#include "math/geom.h"
#include "math/quat.h"

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_803D6A94[];              // number of the frame that is drawn, compare InstanceInfo::drawnFrame
extern char gAttrReader[];              // reader of the level settings

PathManager* PathManager_Get() asm("GetPathMgr");
BezierPath* FindPath(PathManager* manager, const char* name, int groups) asm("PathManager__FindPath");
BezierPath* BezierPath_ctor(void* memory, const char* name, Vec3f* points, int count, int forceOpen) asm("BezierPath__Construct");

void PathFollower__WrapDistance(PathFollower* self);
void PathFollower__MakeRandomPath(PathFollower* self);
void PathFollower__SetPathFromPoints(PathFollower* self, Vec3f* points, int count, int forceOpen);
int PathFollower__GetSaveSize(PathFollower* self);
}

// Speeds below this one (30 miles per hour in metres per second) are slow enough for any turn.
#define kSafeTurnSpeed 13.41f
#define kGravity 9.8f

// PathFollower::state
enum PathFollowerState {
    kPathWait = 0,
    kPathRun = 1,
    kPathBrakeAtEnd = 2,
    kPathRunBack = 3,
    kPathBrakeAtStart = 4
};

// The two paths that the random paths stay between, both 0 without a mate path.
struct PathBounds {
    GP(BezierPath) paths[2];
    F32 blend;                      // where a random path starts and ends between the two, 0 to 1
};
#define BOUNDS(self) OFF(PathBounds, self, 0x10)

void PathFollower::SetDistanceFromT(F32 t)
{
    if (path) distance = t * CPath__GetLength(path);
}

// New speed: approaches targetSpeed, or slows down for a turn that is too tight.
void PathFollower::PathFollower_v10(F32 dt)
{
    if (!constantSpeed && !PathFollower_v23(dt)) {
        float stopped = 0.0f;
        float slower = speed - acceleration * dt;
        speed = slower;
        if (!(slower > stopped)) speed = 1.0f;
    } else {
        speed = PathFollower_v17(dt);
    }
}

// Puts pos on the ground when dropOnGround is set and returns the ground normal. The ground is looked for only while the
// actor is drawn; otherwise pos drops by the mean height of the path.
Vec3f PathFollower::PathFollower_v06()
{
    Vec3f up(0.0f, 1.0f, 0.0f);
    if (!constantSpeed && dropOnGround) {
        if (trueGroundTest && actor && actor->ts->info->drawnFrame == lbl_803D6A94[0]) {
            CQueryXZ query;
            query.includeMask = kLayerC0000000;
            const RayShape* ray = &query.ray;
            query.Above(pos, 1.0f);
            if (CastQuery(&query)) {
                SetY(pos, query.end.y);
                GetHitNormal(*ray, up);
            } else {
                float y = Y(pos);
                SetY(pos, y - SplinePath__GetHeightAboveGround(path));
            }
        } else {
            float y = Y(pos);
            SetY(pos, y - SplinePath__GetHeightAboveGround(path));
        }
    }
    return up;
}

// Orientation and heading from dir; no rotation with keepOrient or constantSpeed.
void PathFollower::PathFollower_v07()
{
    if (keepOrient || constantSpeed) {
        Quat q;
        *(Quat*)&orientation = q.SetIdentity();
        heading = 0.0f;
        return;
    }
    Vec3f forward = dir;
    if (faceMovementDirection && speed < 0.0f) forward *= -1.0f;
    if (!faceForward) forward *= -1.0f;
    Mtx33 m;
    Matrix3__FromUnitDirection(&m, &forward, 2, 1, 1);
    Quat q;
    q.Set(m);
    *(Quat*)&orientation = q.Normalize();
    heading = YawN(forward);
}

// Advances by a distance. At an end of the path it goes round, turns back or stops. A follower with constantSpeed uses
// the straight pieces between the knots, the others the curve.
void PathFollower::PathFollower_v08(F32 step)
{
    atEndPoint = 0;
    distance += step;
    if (distance < 0.0f || distance > CPath__GetLength(path)) {
        atEndPoint = 1;
        if (Path__IsClosed(path)) {
            PathFollower__WrapDistance(this);
        } else if (reverseAtEnd) {
            speed = -speed;
            targetSpeed = -cruiseSpeed;
        } else {
            if (distance < 0.0f) distance = 0.0f;
            else distance = CPath__GetLength(path);
            speed = 0.0f;
        }
    }
    if (constantSpeed) {
        pos = SplinePath__EvaluateAtDistance(path, distance);
        dir = SplinePath__GetTangentAtDistance(path, distance);
    } else {
        pos = path->EvaluateAtDistance(distance);
        dir = path->GetTangentAtDistance(distance);
    }
}

void PathFollower::PathFollower_v09(F32 dt) { PathFollower_v08(speed * dt); }

int PathFollower::PathFollower_v03(F32 dt)
{
    PathFollower_v10(dt);
    PathFollower_v09(dt);
    Vec3f up = PathFollower_v06();
    PathFollower_v07();
    return 1;
}

// One step of a follower that brakes at both ends and runs back.
int PathFollower::PathFollower_v04(F32 dt)
{
    switch (state) {
    case kPathWait:
        startDelay += dt;
        if (startDelay > 0.0f) state = kPathRun;
        break;
    case kPathRun:
        PathFollower_v19(dt);
        distance += speed * dt;
        if (distance > CPath__GetLength(path) - 0.5f) {
            if (Path__IsClosed(path)) {
                distance -= CPath__GetLength(path);
                wrapped = 1;
            } else {
                state = kPathBrakeAtEnd;
            }
        }
        break;
    case kPathBrakeAtEnd:
        PathFollower_v20(dt);
        distance += speed * dt;
        if (speed == 0.0f) state = kPathRunBack;
        break;
    case kPathRunBack:
        PathFollower_v21(dt);
        distance += speed * dt;
        if (distance < 0.5f) state = kPathBrakeAtStart;
        break;
    case kPathBrakeAtStart:
        PathFollower_v20(dt);
        distance += speed * dt;
        if (speed == 0.0f) state = kPathRun;
        break;
    }
    if (constantSpeed) {
        pos = SplinePath__EvaluateAtDistance(path, distance);
        if (speed < 0.0f) dir = -SplinePath__GetTangentAtDistance(path, distance);
        else dir = SplinePath__GetTangentAtDistance(path, distance);
    } else {
        pos = path->EvaluateAtDistance(distance);
        if (speed < 0.0f) dir = -path->GetTangentAtDistance(distance);
        else dir = path->GetTangentAtDistance(distance);
    }
    PathFollower_v07();
    return 1;
}

// Moves pos along a direction, without the path. Returns the new pos.
Vec3f PathFollower::PathFollower_v05(Vec3f* direction, F32 dt)
{
    Vec3f move, p;
    move = *direction * (speed * dt);
    p = pos;
    p = p + move;
    pos = p;
    return p;
}

static inline float Distance(const Vec3f& a, const Vec3f& b)
{
    Vec3f d = b.Ref() - a;
    return d.Ref().Length();
}

// Is it slow enough for the bend that it passes in the next step? The radius of the bend, length by angle, has to be at least
// the smallest radius that maxGees allows at this speed, scaled by dt.
int PathFollower::PathFollower_v23(F32 dt)
{
    if (constantSpeed || speed < kSafeTurnSpeed) return 1;
    Vec3f oldDir, newDir, oldPos, newPos;
    Segment step;
    float minRadius = speed * speed / (maxGees * kGravity);
    ZeroVec(oldDir);
    oldDir = dir;
    oldPos = pos;
    float limit = minRadius * dt;
    float next = dt * speed + distance;
    newPos = path->EvaluateAtDistance(next);
    newDir = path->GetTangentAtDistance(next);
    step.a = newPos;
    step.b = oldPos;
    float cosine = Dot(newDir, oldDir);
    if (cosine > 1.0f) cosine = 1.0f;
    else if (cosine < -1.0f) cosine = -1.0f;
    float angle = ACos(cosine);
    return Distance(step.a, step.b) / angle >= limit;
}

extern "C" {
// Goes on at the other end of a closed path. Between bounding paths it gets a new random path there.
void PathFollower__WrapDistance(PathFollower* self)
{
    int backwards = 0;
    if (self->distance < 0.0f) {
        backwards = 1;
        float length = CPath__GetLength(self->path);
        self->distance = self->distance + length;
    } else {
        float length = CPath__GetLength(self->path);
        self->distance = self->distance - length;
    }
    if (self->resetDelay != 0.0f) self->wrapped = 1;
    if (BOUNDS(self).paths[0]) {
        float fromEnd = self->distance;
        if (backwards) fromEnd = CPath__GetLength(self->path) - self->distance;
        PathFollower__MakeRandomPath(self);
        self->distance = fromEnd;
        if (backwards) self->distance = CPath__GetLength(self->path) - fromEnd;
        self->pos = self->path->EvaluateAtDistance(self->distance);
    }
}

// Looks for the mate of the path, "<name>Mate" or "<name>_Mate". With one, the follower runs on random paths between the two.
void PathFollower__SetupBoundingMatePaths(PathFollower* self)
{
    char name[0x68];
    BezierPath* path = (BezierPath*)(Path*)self->path;
    BOUNDS(self).paths[0] = path;
    sprintf(name, "%sMate", (char*)path->name);
    BezierPath* mate = FindPath(PathManager_Get(), name, PathManager::kAllGroups);
    BOUNDS(self).paths[1] = mate;
    if (!mate) {
        sprintf(name, "%s_Mate", (char*)self->path->name);
        mate = FindPath(PathManager_Get(), name, PathManager::kAllGroups);
        BOUNDS(self).paths[1] = mate;
        if (!mate) {
            BOUNDS(self).paths[0] = 0;
            return;
        }
    }
    BezierPath__MeasureSegments(BOUNDS(self).paths[0]);
    BezierPath__MeasureSegments(BOUNDS(self).paths[1]);
    BOUNDS(self).blend = RandRange(&lbl_80405F88, 0.3f, 0.7f);
    PathFollower__MakeRandomPath(self);
    Attr__ReadInt(gAttrReader, "draw_bounding_path", "draw_bounding_path");
}

// Points and directions at a fraction of the length.
static inline Vec3f PosAt(BezierPath* path, float u) { return path->EvaluateAtDistance(u * CPath__GetLength(path)); }
static inline Vec3f DirAt(BezierPath* path, float u) { return path->GetTangentAtDistance(u * CPath__GetLength(path)); }
static inline Vec3f* Points(const BezierPath* path) { return path->points; }
static inline Vec3f* Handles(const BezierPath* path) { return path->handles; }

// Makes a random closed path between the two bounding paths. Each knot of the path with more knots is blended with the point at
// the same fraction of the other one. The blend wanders from knot to knot and comes back to its first value at the end.
void PathFollower__MakeRandomPath(PathFollower* self)
{
    int more = BOUNDS(self).paths[0]->pointCount < BOUNDS(self).paths[1]->pointCount;
    int other = more ^ 1;
    int knots = BOUNDS(self).paths[more]->pointCount;
    int total = knots * 3 - 2;
    Vec3f* points = new Vec3f[total];
    float maxDown = 0.0f;
    float last = BOUNDS(self).blend;
    float maxUp = 0.0f;
    for (int i = 0; i < knots; i++) {
        float u = SplinePath__GetSegmentStart(BOUNDS(self).paths[more], i);
        u = u / CPath__GetLength(BOUNDS(self).paths[more]);
        Vec3f p = PosAt(BOUNDS(self).paths[other], u);
        Vec3f dir = DirAt(BOUNDS(self).paths[other], u);
        float blend = RandRange(&lbl_80405F88, Max(0.0f, last - maxDown), Min(1.0f, last + maxUp));
        if (knots - i <= 4) {
            float range = (float)(knots - i) * 0.1f;
            blend = Max(blend, BOUNDS(self).blend - range);
            blend = Min(blend, BOUNDS(self).blend + range);
        }
        last = blend;
        maxUp = blend < 0.5f ? 0.15f : 0.1f;
        maxDown = blend > 0.5f ? 0.15f : 0.1f;
        float rest = 1.0f - blend;
        points[i * 3] = Points(BOUNDS(self).paths[more])[i] * rest + p * blend;
        int k = i * 3 - 1;
        if (k > 0) {
            Vec3f d = Handles(BOUNDS(self).paths[more])[i * 2 - 1] - BOUNDS(self).paths[more]->points[i];
            Vec3f handle = d * rest + dir * (blend * -d.Length());
            points[k] = points[i * 3] + handle;
        }
        k = i * 3 + 1;
        if (k < total) {
            Vec3f d = Handles(BOUNDS(self).paths[more])[i * 2] - BOUNDS(self).paths[more]->points[i];
            Vec3f handle = d * rest + dir * (blend * d.Length());
            points[k] = points[i * 3] + handle;
        }
    }
    // Close it, with both handles at the seam a third of the last segment long.
    points[total - 1] = points[0];
    float length = (points[0] - points[total - 4]).Length() * 0.333f;
    Vec3f d = points[1] - points[0];
    NormFast(d);
    d *= length;
    points[total - 2] = points[0] - d;
    d = points[total - 3] - points[total - 4];
    NormFast(d);
    d *= length;
    points[total - 3] = points[total - 4] + d;
    PathFollower__SetPathFromPoints(self, points, total, 0);
    BezierPath__MeasureSegments(self->ownPath);
    delete points;
}
}

static inline float StepUp(float v, float step, float goal)
{
    float r = v + step;
    if (r > goal) return goal;
    return r;
}
static inline float StepDown(float v, float step, float goal)
{
    float r = v - step;
    if (r < goal) return goal;
    return r;
}

// Speed after dt. A target speed of 0 or less is reached at once from below.
F32 PathFollower::PathFollower_v17(F32 dt)
{
    if (constantSpeed) return targetSpeed;
    float rate = acceleration;
    if (Abs(rate) < 1e-7f) return speed;
    float goal = targetSpeed;
    float step = rate * dt;
    float v = speed;
    if (goal > 0.0f) {
        if (v < goal) v = StepUp(v, step, goal);
        else if (v > goal) v = StepDown(v, step, goal);
    } else {
        if (v > goal) v = StepDown(v, step, goal);
        else if (v < goal) v = goal;
    }
    return v;
}

// Speed after dt when braking.
F32 PathFollower::PathFollower_v18(F32 dt)
{
    if (constantSpeed) return targetSpeed;
    float rate = acceleration;
    if (Abs(rate) < 1e-7f) return speed;
    float step = rate * dt;
    float v = speed;
    float goal = targetSpeed;
    if (v == goal) return v;
    if (v < goal) v = StepUp(v, step, goal);
    else if (v > goal) v = StepDown(v, step, goal);
    return v;
}

void PathFollower::PathFollower_v19(F32 dt)
{
    targetSpeed = cruiseSpeed;
    speed = PathFollower_v17(dt);
}

void PathFollower::PathFollower_v20(F32 dt)
{
    targetSpeed = 0.0f;
    speed = PathFollower_v18(dt);
}

void PathFollower::PathFollower_v21(F32 dt)
{
    targetSpeed = -cruiseSpeed;
    speed = PathFollower_v17(dt);
}

// What a saved game keeps of a follower.
struct PathFollowerRecord {
    F32 distance;
    F32 unk_20;
    F32 cruiseSpeed;
    F32 targetSpeed;
    F32 speed;                      // 0x10
    F32 acceleration;
    F32 maxGees;
    Vec3f dir;                      // 0x1C
    Vec3f pos;                      // 0x28
    Vec4f orientation;              // 0x34
    F32 resetDelay;                 // 0x44
    F32 unk_68;
    F32 unk_6C;
    F32 startDelay;                 // 0x50
    U32 state;
    S32 wrapped;
    S32 atEndPoint;
    S32 keepOrient;                 // 0x60
    S32 reverseAtEnd;
    S32 faceMovementDirection;
    S32 constantSpeed;
    S32 dropOnGround;               // 0x70
    S32 faceForward;
    S32 unused[2];
};
SIZE_CHECK(PathFollowerRecord, 0x80);

extern "C" {
// Follows a new path of its own through the points (knots with two handles after each).
void PathFollower__SetPathFromPoints(PathFollower* self, Vec3f* points, int count, int forceOpen)
{
    delete self->ownPath;
    BezierPath* path = BezierPath_ctor(Heap_New(sizeof(BezierPath)), "From scratch", points, count, forceOpen);
    self->ownPath = path;
    self->path = path;
    self->pos = *points;
    self->distance = 0.0f;
}

// Size of the save record.
int PathFollower__GetSaveSize(PathFollower* self) { return sizeof(PathFollowerRecord); }

// Saves the follower to the record, or restores it when save is 0. Returns the size of the record.
int PathFollower__SaveRestore(PathFollower* self, PathFollowerRecord* record, int save)
{
    if (save) {
        record->distance = self->distance;
        record->unk_20 = self->unk_20;
        record->cruiseSpeed = self->cruiseSpeed;
        record->targetSpeed = self->targetSpeed;
        record->speed = self->speed;
        record->acceleration = self->acceleration;
        record->maxGees = self->maxGees;
        record->dir = self->dir;
        record->pos = self->pos;
        record->orientation = self->orientation;
        record->resetDelay = self->resetDelay;
        record->unk_68 = self->unk_68;
        record->unk_6C = self->unk_6C;
        record->startDelay = self->startDelay;
        record->state = self->state;
        record->wrapped = self->wrapped;
        record->atEndPoint = self->atEndPoint;
        record->keepOrient = self->keepOrient;
        record->reverseAtEnd = self->reverseAtEnd;
        record->faceMovementDirection = self->faceMovementDirection;
        record->constantSpeed = self->constantSpeed;
        record->dropOnGround = self->dropOnGround;
        record->faceForward = self->faceForward;
    } else {
        self->distance = record->distance;
        self->unk_20 = record->unk_20;
        self->cruiseSpeed = record->cruiseSpeed;
        self->targetSpeed = record->targetSpeed;
        self->speed = record->speed;
        self->acceleration = record->acceleration;
        self->maxGees = record->maxGees;
        self->dir = record->dir;
        self->pos = record->pos;
        self->orientation = record->orientation;
        self->resetDelay = record->resetDelay;
        self->unk_68 = record->unk_68;
        self->unk_6C = record->unk_6C;
        self->startDelay = record->startDelay;
        self->state = record->state;
        self->wrapped = record->wrapped;
        self->atEndPoint = record->atEndPoint;
        self->keepOrient = record->keepOrient;
        self->reverseAtEnd = record->reverseAtEnd;
        self->faceMovementDirection = record->faceMovementDirection;
        self->constantSpeed = record->constantSpeed;
        self->dropOnGround = record->dropOnGround;
        self->faceForward = record->faceForward;
    }
    return PathFollower__GetSaveSize(self);
}
}
