// CFloater, the actor that ignores gravity: it follows a path, moves to a point in a given time, or drifts with its velocity.
#define OWNS_801E16EC
#include "game/functions.h"
#include "game/floater.h"
#include "game/path.h"

// FloaterMove::axes
enum { kAxisX = 1, kAxisY = 2, kAxisZ = 4, kAxesAll = kAxisX | kAxisY | kAxisZ };

// CFloater::requestedVel of an axis without a request.
#define NO_REQUEST 3.39e38f

// Head of the save record. The record of CSimple, the move and the record of the path follower come after it.
struct FloaterRecord {
    S32 magic;
    F32 moveSpeed;
    S32 size;
    U32 stationary : 1;
    U32 followingPath : 1;
    U32 hasPath : 1;
    U32 hasMove : 1;
    U32 movingToPos : 1;
};
SIZE_CHECK(FloaterRecord, 0x10);

struct SavedFloaterMove {
    FloaterMove move;
    S32 unused[3];
};
SIZE_CHECK(SavedFloaterMove, 0x50);

extern "C" {
extern const S32 lbl_80407070;      // CProtagonist::pushHint: 2

int FindNearestPath(void* manager, Vec3f* point, int group) asm("PathManager__FindNearestPath");
void* PathMgr() asm("GetPathMgr");

int CFloater__MoveToPosOnAxes(CFloater* self, Vec3f* to, float seconds, int axes);
void CFloater__SetMovingToPos(CFloater* self, int moving);
void CFloater__UpdateMovement(CFloater* self, float dt);
void CFloater__SetStationary(CFloater* self, int stationary);
int CFloater__SaveHeaderSize(CFloater* self);
}

CFloater::CFloater() : CSimple(kClass_Floater[0]) {
    pushHint = lbl_80407070;
    stationary = 0;
    move = 0;
}

CFloater::CFloater(const TypeId& id) : CSimple(id) {
    pushHint = lbl_80407070;
    stationary = 0;
    move = 0;
}

CFloater::~CFloater() {
    if (move) {
        delete move;
        move = 0;
    }
}

// Setup: starts on the path that the level settings name, at the point nearest to the actor.
int CFloater::Simple_v45() {
    if (!CSimple::Simple_v45()) return 0;
    move = 0;
    movingToPos = 0;
    oldMovingToPos = 0;
    moveSpeed = 0.0f;
    activeLOD = 2;
    requestedVel.x = NO_REQUEST;
    requestedVel.y = NO_REQUEST;
    requestedVel.z = NO_REQUEST;
    CFloater__SetStationary(this, 0);
    followingPath = 0;
    if (hasAttributes) {
        PathFollower& follower = *this;
        follower.PathFollower::PathFollower_v01(0);
        if (follower.path) {
            actor = this;
            followingPath = 1;
            float distance = follower.path->GetNearestDistance(CActor::pos);
            PathFollower_v12(distance);
            CActor::pos = follower.path->EvaluateAtDistance(distance);
            if (follower.orientYAngleOnly) {
                CSimple__SetAngleX(this, 0.0f);
                CSimple__SetAngleZ(this, 0.0f);
            }
        }
    }
    return 1;
}

extern "C" {
void CFloater__SetHeight(CFloater* self, float y) { self->CActor::pos.y = y; }

void CFloater__SetPosition(CFloater* self, Vec3f* pos) { self->CActor::pos = *pos; }
}

int CFloater::Floater_v56(Vec3f* to, F32 seconds) { return CFloater__MoveToPosOnAxes(this, to, seconds, kAxesAll); }

extern "C" {
// Starts a straight move to a point on the given axes. Without a time it moves with moveSpeed. When it is nearer than 0.01
// it is placed there at once. The result is not set.
int CFloater__MoveToPosOnAxes(CFloater* self, Vec3f* to, float seconds, int axes) {
    if (!self->move) self->move = PORT_NEW(FloaterMove);
    self->move->smooth = 0;
    self->move->axes = axes;
    if (__builtin_fabsf(seconds) < 1e-7f) {
        Vec3f way;
        ZeroVec(way);
        Vec3f d = *to - self->CActor::pos;
        if (axes & kAxisX) SetX(way, d.x);
        if (axes & kAxisY) SetY(way, d.y);
        if (axes & kAxisZ) SetZ(way, d.z);
        seconds = way.Length() / self->moveSpeed;
    }
    Vec3f way;
    ZeroVec(way);
    if (axes & kAxisX) SetX(way, self->CActor::pos.x - to->x);
    if (axes & kAxisY) SetY(way, self->CActor::pos.y - to->y);
    if (axes & kAxisZ) SetZ(way, self->CActor::pos.z - to->z);
    if (way.Length() < 0.01f) {
        if (axes & kAxisX) self->CActor::pos.x = to->x;
        if (axes & kAxisY) self->CActor::pos.y = to->y;
        if (axes & kAxisZ) self->CActor::pos.z = to->z;
        CFloater__SetMovingToPos(self, 0);
    } else {
        self->move->from = self->CActor::pos;
        self->move->to = *to;
        self->move->time = 0.0f;
        self->move->duration = seconds;
        self->move->startVel.Set(0.0f, 0.0f, 0.0f);
        self->move->endVel.Set(0.0f, 0.0f, 0.0f);
        Vec3f vel = (self->move->to - self->move->from) * (1.0f / seconds);
        if (axes & kAxisX) self->vel.x = vel.x;
        if (axes & kAxisY) self->vel.y = vel.y;
        if (axes & kAxisZ) self->vel.z = vel.z;
        CFloater__SetMovingToPos(self, 1);
    }
}

// Starts a move to a point along a curve that begins and ends with the given velocities.
void CFloater__MoveToPosOnCurve(CFloater* self, Vec3f* to, Vec3f* startVel, Vec3f* endVel, float seconds) {
    if (!self->move) self->move = PORT_NEW(FloaterMove);
    float distance = (self->CActor::pos - *to).Length();
    if (distance < 0.01f) {
        self->CActor::pos = *to;
        CFloater__SetMovingToPos(self, 0);
    } else {
        self->move->smooth = 1;
        self->move->axes = kAxesAll;
        self->move->from = self->CActor::pos;
        self->move->to = *to;
        self->move->time = 0.0f;
        self->move->duration = seconds;
        self->move->startVel = *startVel;
        self->move->endVel = *endVel;
        CFloater__SetMovingToPos(self, 1);
    }
}

// Begins or ends the move to a point. The end stops the actor on the axes of the move.
void CFloater__SetMovingToPos(CFloater* self, int moving) {
    if (moving == 0) {
        int axes = kAxesAll;
        FloaterMove* move = self->move;
        if (move) axes = move->axes;
        if (axes & kAxisX) self->vel.x = 0.0f;
        if (axes & kAxisY) self->vel.y = 0.0f;
        if (axes & kAxisZ) self->vel.z = 0.0f;
    }
    self->movingToPos = moving;
}
}

static inline void CopyVec(Vec3f& to, const Vec3f& from) {
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
}

// Both functions also leave the velocity in the argument.
void CFloater::Floater_v57(Vec3f* from, F32 speed) {
    *from = CActor::pos - *from;
    from->Normalize();
    *from *= speed;
    vel.x = from->x;
    vel.z = from->z;
}

void CFloater::Floater_v58(Vec3f* from, F32 speed) {
    *from = CActor::pos - *from;
    from->Normalize();
    *from *= speed;
    CopyVec(vel, *from);
}

// Cubic from p0 to p1 with the velocities v0 and v1 at the ends, t from 0 to 1.
static inline float Hermite(float p0, float p1, float v0, float v1, float t) {
    float d = p1 - p0;
    float a = d * -2.0f + (v0 + v1);
    float b = d * 3.0f + (v0 * -2.0f - v1);
    return ((a * t + b) * t + v0) * t + p0;
}

// A rotation as a quaternion: the axis, as long as the sine of half the angle, and the cosine of half the angle.
struct AxisAngle {
    Vec3f axis;
    F32 cosine;

    void Set(const Mtx33& r) {
        Mtx44 m;
        m.Set(r);
        Quat__FromMatrix(&m, (Quat*)this);
    }
    Vec3f Axis() const { return axis; }
};

static inline int TurnsAroundYOnly(const PathFollower& follower) { return follower.orientYAngleOnly; }

static inline int CanMove(CFloater* self) {
    int can = 0;
    if (!self->Simple_v54()) can = self->carrier == 0;
    return can;
}

#define MOVE_ON_CURVE(axis, c) \
    if (self->move->axes & axis) { \
        self->CActor::pos.c = Hermite(self->move->from.c, self->move->to.c, self->move->startVel.c, self->move->endVel.c, t); \
        if (!(__builtin_fabsf(dt) < 1e-7f)) Self(self->vel).c = (self->CActor::pos.c - Self(self->oldPos).c) / dt; \
    }

#define TAKE_REQUEST(c) \
    if (self->requestedVel.c != NO_REQUEST) { \
        Self(self->vel).c = self->requestedVel.c; \
        self->requestedVel.c = NO_REQUEST; \
    }

extern "C" {
// Moves the actor for one step. On a path the velocity and the angular velocity are computed from the step made. During a
// move to a point the other axes drift with the velocity. A drifting actor also moves with what it stands on.
void CFloater__UpdateMovement(CFloater* self, float dt) {
    if (!CanMove(self)) return;
    if (self->followingPath) {
        self->PathFollower::pos = self->oldPos;
        self->PathFollower_v03(dt);
        self->CActor::pos = self->PathFollower::pos;
        if (self->Simple_v51()) {
            if (TurnsAroundYOnly(*self)) {
                Self(self->angles).y = self->heading;
                self->rot.SetEulerSteps(self->angles);
            } else {
                Quat orientation;
                orientation.Assign(*(const Quat*)&self->orientation);
                self->rot.Assign(orientation.Matrix());
                Matrix3__ToEulerAngles(&self->rot, &self->angles);
            }
            Mat33 turn = self->rot.MulT(self->oldRot);
            AxisAngle q;
            q.Set(turn);
            self->angVel = q.Axis();
            float sine = self->angVel.Length();
            if (IsZero(sine, 1.0f)) self->angVel.Set(0.0f, 1.0f, 0.0f);
            else self->angVel *= 1.0f / sine;
            float angle = 2.0f * Atan2(sine, q.cosine);
            if (IsZero(dt, angle)) self->angVel.Set(0.0f, 0.0f, 0.0f);
            else self->angVel *= angle / dt;
        }
        self->vel = self->CActor::pos - self->oldPos;
        if (dt != 0.0f) self->vel *= 1.0f / dt;
    } else if (self->oldMovingToPos) {
        self->move->time = self->move->oldTime + dt;
        float t = Clamp(self->move->time / self->move->duration, 0.0f, 1.0f);
        if (self->move->smooth == 0) {
            if (self->move->axes & kAxisX) self->CActor::pos.x = self->move->from.x + (self->move->to.x - self->move->from.x) * t;
            if (self->move->axes & kAxisY) self->CActor::pos.y = self->move->from.y + (self->move->to.y - self->move->from.y) * t;
            if (self->move->axes & kAxisZ) self->CActor::pos.z = self->move->from.z + (self->move->to.z - self->move->from.z) * t;
        } else if (self->move->smooth == 1) {
            MOVE_ON_CURVE(kAxisX, x)
            MOVE_ON_CURVE(kAxisY, y)
            MOVE_ON_CURVE(kAxisZ, z)
        }
        Vec3f drift = Self(self->oldPos) + Self(self->vel) * dt;
        if (!(self->move->axes & kAxisX)) self->CActor::pos.x = drift.x;
        if (!(self->move->axes & kAxisY)) self->CActor::pos.y = drift.y;
        if (!(self->move->axes & kAxisZ)) self->CActor::pos.z = drift.z;
        if (self->move->time >= self->move->duration) {
            CFloater__SetMovingToPos(self, 0);
            if (self->move->axes & kAxisX) {
                Self(self->vel).x = self->move->endVel.x;
                self->CActor::pos.x = self->move->to.x;
            }
            if (self->move->axes & kAxisY) {
                Self(self->vel).y = self->move->endVel.y;
                self->CActor::pos.y = self->move->to.y;
            }
            if (self->move->axes & kAxisZ) {
                Self(self->vel).z = self->move->endVel.z;
                self->CActor::pos.z = self->move->to.z;
            }
        }
    } else {
        TAKE_REQUEST(x)
        TAKE_REQUEST(y)
        TAKE_REQUEST(z)
        self->CActor::pos = self->oldPos + self->vel * dt;
        if (self->support) {
            CActor* support = (CActor*)CProtagonist__GetParent(self);
            if (support == self->support) {
                Vec3f carried = self->posOnSupport * support->rot + support->pos;
                self->CActor::pos += carried - self->oldPos;
            }
        }
    }
}
}

// The path follower gives the rotation while it moves, unless it has to keep the orientation.
int CFloater::Simple_v51() {
    if (!followingPath) return 0;
    PathFollower& follower = *this;
    if (follower.speed == 0.0f) return 0;
    return follower.keepOrient == 0;
}

extern "C" void CFloater__SetStationary(CFloater* self, int stationary) {
    self->stationary = stationary;
    CSimple__UpdateCollisionMask(self);
}

void CFloater::Protagonist_v25(F32 dt) {
    if (envActive) {
        CSimple::Protagonist_v25(dt);
        oldPos = CActor::pos;
        oldVel = vel;
        FloaterMove* m = move;
        oldMovingToPos = movingToPos;
        if (m) m->oldTime = m->time;
    }
}

void CFloater::Protagonist_v26(F32 dt) {
    if (envActive) {
        CSimple__AdvanceTransform(this, dt);
        CFloater__UpdateMovement(this, dt);
        UpdateObbCenter();
    }
}

int CFloater::Simple_v55() {
    if (collisionParticipating != -1) return collisionParticipating;
    if (!envActive) return 0;
    int carried = 1;
    if (carrier == 0) carried = 0;
    if (carried) return 0;
    return 5;
}

extern "C" int CFloater__SaveHeaderSize(CFloater* self) { return sizeof(FloaterRecord); }

int CFloater::Actor_v22() {
    int size = CFloater__SaveHeaderSize(this);
    size += CSimple::Actor_v22();
    if (move) size += sizeof(SavedFloaterMove);
    PathFollower& follower = *this;
    if (follower.path) size += PathFollower__GetSaveSize(&follower);
    return size;
}

static inline Path* PathOf(const PathFollower& follower) { return follower.path; }

// After loading, the follower gets the path nearest to the actor in the group of its path.
int CFloater::Actor_v23(void* record, int save) {
    FloaterRecord* head = (FloaterRecord*)record;
    int size;
    if (save) {
        head->magic = 0x12345678;
        head->moveSpeed = moveSpeed;
        head->stationary = stationary;
        head->followingPath = followingPath;
        head->movingToPos = movingToPos;
        head->hasPath = HasPath();
        int hasMove = 1;
        if (move == 0) hasMove = 0;
        head->hasMove = hasMove;
        size = CFloater__SaveHeaderSize(this);
        head->size = size;
        size += CSimple::Actor_v23((char*)record + size, save);
        if (head->hasMove) {
            SavedFloaterMove* saved = (SavedFloaterMove*)((char*)record + size);
            memset(saved, 0, sizeof(SavedFloaterMove));
            saved->move = *move;
            size += sizeof(SavedFloaterMove);
        }
        if (head->hasPath) size += PathFollower__SaveRestore((PathFollower*)this, (char*)record + size, save);
        return size;
    } else {
        moveSpeed = head->moveSpeed;
        stationary = head->stationary;
        followingPath = head->followingPath;
        movingToPos = head->movingToPos;
        size = CFloater__SaveHeaderSize(this);
        size += CSimple::Actor_v23((char*)record + size, 0);
        if (head->hasMove) {
            if (!move) move = PORT_NEW(FloaterMove);
            *move = *(FloaterMove*)((char*)record + size);
            size += sizeof(SavedFloaterMove);
        }
        if (head->hasPath) {
            int group = PathManager__GetMaskOfPath(PathMgr(), (int)PathOf(*this));
            if (group) {
                Vec3f p = CActor::pos;
                Path* nearest = (Path*)FindNearestPath(PathMgr(), &p, group);
                if (nearest != 0 && nearest != PathOf(*this)) PathFollower_v11(nearest);
            }
            size += PathFollower__SaveRestore((PathFollower*)this, (char*)record + size, save);
        }
        return size;
    }
}

const char* CFloater::GetTypeName() { return "Floater"; }
