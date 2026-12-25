// The frog form of the avatar: jumps, and the tongue that catches hold of points of the level to swing or to be pulled there.
#define OWNS_8015E00C
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/world.h"
#include "math/geom.h"

// AvatarRoamFrog::tonguePhase
enum {
    TONGUE_IDLE = 0,
    TONGUE_THROWN = 1,
    TONGUE_PULL = 2,                        // pulls the avatar to the target
    TONGUE_ATTACHED = 3,                    // pulls it into the range of the swing
    TONGUE_SWING = 4,
    TONGUE_RELEASE = 5                      // goes back into the mouth
};

// TonguePoint::kind
enum {
    TONGUE_POINT_SWING = 0,
    TONGUE_POINT_SWING_ALONG = 1,           // swings in the plane of the direction
    TONGUE_POINT_GRAPNEL = 2,
    TONGUE_POINT_NONE = 3                   // the tongue hits a wall or nothing
};

// Animations of the avatar.
enum {
    ANIM_STAND = 0x100,
    ANIM_JUMP = 0x300,
    ANIM_TONGUE_THROW = 0x4300,
    ANIM_TONGUE_PULL = 0x4304
};

// Element of AvatarRoamFrog::marks.
struct TonguePoint {
    Vec3f pos;
    Vec3f direction;                        // 0x0C
    S32 kind;                               // 0x18
    F32 rangeSq;                            // 0x1C, the swing begins closer than this, squared

    Vec3f Pos() const { return pos; }
    Vec3f Direction() const { return direction; }
};
SIZE_CHECK(TonguePoint, sizeof(AvatarTonguePoint));

// Named point of the level.
struct NamedPoint {
    Vec3f pos;
    char name[32];
};

extern "C" {
extern const F32 kPi asm("lbl_80406F68");     // const, the compiler loads it once
extern const F32 kHalfPi asm("lbl_80406F70");
extern const F32 kQuarterPi asm("lbl_80406F74");

Vec3f AvatarRoamFrog__GetTongueRoot(AvatarRoamFrog* self);
void fn_8015FEE8(AvatarRoamFrog* self);
void AvatarRoamFrog__CollectTonguePoints(AvatarRoamFrog* self);
int AvatarRoamFrog__FindTonguePoint(AvatarRoamFrog* self);
}

extern template struct FunctorA<AvatarRoamFrog>;
extern template struct FunctorB<AvatarRoamFrog>;

static inline Array<TonguePoint>& Points(AvatarRoamFrog* self) { return (Array<TonguePoint>&)self->marks; }

// The avatar stands, and the ground is too steep.
static inline bool OnSteepGround(AvatarModeRoam* mode)
{
    bool steep = false;
    if (mode->onGround && mode->steep) steep = true;
    return steep;
}

// The jaw, where the tongue begins.
extern "C" Vec3f AvatarRoamFrog__GetTongueRoot(AvatarRoamFrog* self) { return CActor__GetBonePos(self->avatar, self->unk_1BC); }

AvatarRoamFrog::AvatarRoamFrog(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      item(avatar, &inputs),
      on_120(this, &AvatarRoamFrog::On_8015FEA0),
      on_130(this, &AvatarRoamFrog::On_8015E1B0),
      on_140(this, &AvatarRoamFrog::On_8015E2A8),
      on_150(this, &AvatarRoamFrog::On_8015E29C),
      marks(8, 8)
{
}

// Input 4 is the jump, inputs 0 and 1 throw the tongue as long as they are held.
void AvatarRoamFrog::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &on_120;
    map.handlers[4][0] = &on_130;
    map.handlers[0][0] = &on_140;
    map.handlers[1][0] = &on_140;
    map.handlers[0][1] = &on_150;
    map.handlers[1][1] = &on_150;
    AvatarRoamFrog__CollectTonguePoints(this);
}

void AvatarRoamFrog::TuningChanged() {}

extern "C" {
// Jump pressed: jumps from the ground, and once more in the air while the first jump still rises.
void AvatarRoamFrog__OnJumpPressed(AvatarRoamFrog* self)
{
    int steep = OnSteepGround(self->mode);
    if (steep) return;
    int onGround = self->mode->onGround;
    if (onGround) {
        CAvatar__StartAnimation(self->avatar, ANIM_JUMP, 0, 0, 0, 1);
        self->unk_1F8 = 1;
        self->unk_1FC = steep;
        self->mode->airborne = steep;
        return;
    }
    if (!self->unk_1F8) return;
    if (self->avatar->vel.y <= 0.0f) return;
    CAvatar__StartAnimation(self->avatar, ANIM_JUMP, 1, 0, 0, 1);
    self->unk_1FC = 1;
    self->mode->airborne = 1;
    self->unk_1F8 = onGround;
}

// Tongue released.
void AvatarRoamFrog__OnTongueReleased(AvatarRoamFrog* self) { self->tonguePhase = TONGUE_RELEASE; }

static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

// Throws the tongue: at the best point of the level or, if none is near, 15 units ahead, up to the first thing in the way.
void AvatarRoamFrog__OnTonguePressed(AvatarRoamFrog* self)
{
    if (self->tonguePhase) return;
    CAvatar__StartAnimation(self->avatar, ANIM_TONGUE_THROW, 1, 1, 0, 1);
    Frog__NewTongueSwoosh((int*)&self->tongue);
    self->tonguePhase = TONGUE_THROWN;
    self->avatar->sounds->PlaySoundNoOffset("tongue_whip");
    self->tip = AvatarRoamFrog__GetTongueRoot(self);
    int i = AvatarRoamFrog__FindTonguePoint(self);
    if (i >= 0) {
        self->target = Points(self)[i].Pos();
        self->targetKind = Points(self)[i].kind;
        self->rangeSq = Points(self)[i].rangeSq;
        self->direction = Points(self)[i].Direction();
        self->locked = 1;
    } else {
        self->targetKind = TONGUE_POINT_NONE;
        Vec3f ahead = self->avatar->rot.Fwd();
        self->target = ahead * 15.0f + self->tip;
        gCollision->pool.Rewind();
        CQueryLine query;
        query.GetRay().SetSegment(self->tip, self->target);
        query.GetRay().SetMode(0x10);                // kRayNearest, here a plain number
        query.Ignore(self->avatar);
        self->locked = 0;
        RayHit hit;
        if (Cast(query, hit)) self->target = hit.pos;
    }
    self->reach = (self->target - self->tip).Length() - 0.01f;
    self->length = 0.0f;
    self->unk_1F0 = 0.0f;
}
}

void AvatarRoamFrog::Begin()
{
    AvatarItemUse__Begin((char*)&item, "AnmlBoundFr");
    CAvatar* owner = avatar;
    footBones[1] = owner->rightFootBone;
    footBones[0] = owner->leftFootBone;
    CActor__GetBoneMatrix(owner, "footLeft", &owner->leftFootBone);
    CActor__GetBoneMatrix(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* roam = mode;
    CAvatar* feet = avatar;
    footBones[2] = roam->toesLeftBone;
    footBones[3] = roam->toesRightBone;
    U8 left = feet->leftFootBone, right = feet->rightFootBone;
    roam->toesLeftBone = left;
    roam->toesRightBone = right;
    AvatarRoamTuning__SetForm((char*)&mode->tuning, (char*)&mode->tuning.Frog);
    AvatarRoamTuning__SetAir((char*)&mode->tuning, (char*)&mode->tuning.StandardAir);
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt((char*)avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, ANIM_STAND, 1, 1, 0, 1);
    {
        LazyValueBase* control = avatar->control;
        S32 on = 1;
        control->Set(&on);
    }
    CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
    tonguePhase = TONGUE_IDLE;
    tongue = 0;
    unk_1BC = CActor__GetBoneMatrixAlt(avatar, "jaw");
    unk_1FC = 0;
    unk_1F8 = 0;
}

void AvatarRoamFrog::BeginStep(F32 dt) { AvatarModeRoam__BeginStep((char*)mode); }

// The swing moves the avatar itself.
void AvatarRoamFrog::Step(F32 dt)
{
    if (tonguePhase != TONGUE_SWING) AvatarRoamState::Step(dt);
}

static inline void SetStick(AvatarRoamFrog* self, int moving, float speed)
{
    self->moving = moving;
    self->stickSpeed = speed;
}
static inline void SetGoalSpeed(AvatarModeRoam* mode, int speedMode, float speed)
{
    mode->speedMode = speedMode;
    mode->goalSpeed = speed;
}

// Runs the tongue: its phase, then its length and the ribbon that shows it. It is gone when it is shorter than 1 on its way back.
// The swing is a pendulum of the arm around the axis: angle goes from 0 to twice swingSpeed (the angle between the
// arm and the vertical at the start) and back.
void AvatarRoamFrog::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    AvatarItemUse__AfterSteps((char*)&item, 1.0f);
    fn_8015FEE8(this);
    if (tonguePhase == TONGUE_IDLE) return;
    float speed, limit;
    switch (tonguePhase) {
    case TONGUE_THROWN:
        speed = 30.0f;
        limit = 15.0f;
        if (length >= reach) {
            if (locked) {
                if ((U32)targetKind <= TONGUE_POINT_SWING_ALONG) {
                    tonguePhase = TONGUE_ATTACHED;
                    unk_1C8 = 0.0f;
                } else {
                    tonguePhase = TONGUE_PULL;
                    CAvatar__StartAnimation(avatar, ANIM_TONGUE_PULL, 1, 1, 0, 1);
                }
                avatar->sounds->PlaySoundNoOffset("tongue_impact");
            } else {
                tonguePhase = TONGUE_RELEASE;
            }
        }
        SetStick(this, 1, 0.0f);
        break;
    case TONGUE_ATTACHED:
        arm = avatar->pos - target;
        if (LenSq(arm) < rangeSq) {
            tonguePhase = TONGUE_SWING;
            arm = avatar->pos - target;
            Vec3f down(0.0f, -1.0f, 0.0f);
            Vec3f along = arm;
            NormFast(along);
            axis = Cross(along, down);
            angle = 0.0f;
            swingSide = 1.0f;
            swingSpeed = ACos(Dot(along, down));
            if (targetKind == TONGUE_POINT_SWING_ALONG) {
                Vec3f wantedAxis = Cross(direction, down);
                turn = Atan2(wantedAxis.x, wantedAxis.z) - Atan2(X(axis), Z(axis));
            }
        }
        // fall through
    case TONGUE_PULL: {
        tip = target;
        speed = -1e-6f;
        limit = 0.0f;
        unk_1F0 = 7.5f;
        SetStick(this, 1, 7.5f);
        SetGoalSpeed(mode, 0, 7.5f);
        Vec3f d = target - avatar->pos;
        if (LenSq(d) < 1.0f) tonguePhase = TONGUE_RELEASE;
        NormFast(d);
        avatar->vel = d * 7.5f;
        if (Y(d) > 0.0f) mode->onGround = 0;
        break;
    }
    case TONGUE_SWING: {
        tip = target;
        speed = -1e-6f;
        limit = 0.0f;
        mode->onGround = 0;
        float dt = gTime.dt;
        // Fastest at the bottom.
        float rate = cosf(angle / (swingSpeed * 2.0f) * kPi - kHalfPi);
        if (rate < 0.0f) rate = 0.0f;
        float half = dt * 0.5f;
        float least = swingSide * 0.5f;
        angle += half * kPi * swingSide * rate + dt * least;
        if (angle > swingSpeed * 2.0f) swingSide = -1.0f;
        if (angle < 0.0f) swingSide = 1.0f;
        if (targetKind == TONGUE_POINT_SWING_ALONG && Abs(turn) >= 1e-7f) {
            float old = turn;
            Approach(turn, 0.0f, dt * rate);
            Mtx33 m;
            m.SetRotY(old - turn);
            axis = axis * m;
            arm = arm * m;
        }
        Vec3f offset = Vec3__RotateAboutAxis(angle, &arm, &axis);
        Vec3f place = offset + target;
        avatar->vel = (place - avatar->pos) * (1.2f / dt);
        float v = LenXZ(avatar->vel);
        unk_1F0 = v;
        SetStick(this, 1, v);
        SetGoalSpeed(mode, 0, v);
        avatar->pos = place;
        mode->groundPos = place;
        break;
    }
    case TONGUE_RELEASE:
        speed = -20.0f;
        limit = 0.0f;
        break;
    }
    {
        Vec3f root(AvatarRoamFrog__GetTongueRoot(this));
        length = Frog__MoveTongueEnd(&root, &tip, &target, speed, limit);
    }
    {
        int swoosh = (int)tongue;
        Vec3f root(AvatarRoamFrog__GetTongueRoot(this));
        Frog__SetTongueSwoosh(swoosh, &root, &tip);
    }
    if (speed < 0.0f && length < 1.0f) {
        if (tongue) SwooshStreak__Free(tongue);
        tongue = 0;
        tonguePhase = TONGUE_IDLE;
        CAvatar__StartAnimation(avatar, ANIM_STAND, 1, 1, 0, 1);
    }
}

void AvatarRoamFrog::End()
{
    AvatarItemUse__End((char*)&item);
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    U8 left = footBones[2];
    U8 right = footBones[3];
    AvatarModeRoam* roam = mode;
    roam->toesLeftBone = left;
    roam->toesRightBone = right;
    if (tongue) SwooshStreak__Free(tongue);
}

extern "C" {
// The stick, ignored while the tongue is out.
void AvatarRoamFrog__OnStick(AvatarRoamFrog* self, float x, float y)
{
    switch (self->tonguePhase) {
    case TONGUE_IDLE:
    case TONGUE_RELEASE:
        AvatarRoamState__OnStick((char*)self, x, y);
        break;
    case TONGUE_THROWN:
    case TONGUE_PULL:
    case TONGUE_ATTACHED:
    case TONGUE_SWING:
        break;
    default:
        break;
    }
}

void fn_8015FEE8(AvatarRoamFrog* self) {}

// Collects the named points of the level for the tongue. "FrogTongueGrapnel..." is one to be pulled to, "FrogTongueSwing<key>" one to
// swing on. "FrogTongueSwingDir<key>" gives the direction of that swing, the distance to "FrogTongueSwingGnd<key>" its range.
void AvatarRoamFrog__CollectTonguePoints(AvatarRoamFrog* self)
{
    int n = NamedPoint__GetCount((char*)&gDataPath, 0);
    for (int i = 0; i < n; i++) {
        NamedPoint* point = (NamedPoint*)NamedPoint__GetByIndex((char*)&gDataPath, i, 0);
        if (strncasecmp(point->name, "FrogTongueGrapnel", 17) == 0) {
            TonguePoint mark;
            mark.pos = point->pos;
            mark.kind = TONGUE_POINT_GRAPNEL;
            ZeroVec(mark.direction);
            ((Array<TonguePoint>&)self->marks).Add(mark);
        } else if (strncasecmp(point->name, "FrogTongueSwing", 15) == 0 && strncasecmp(point->name, "FrogTongueSwingDir", 18) != 0 &&
                   strncasecmp(point->name, "FrogTongueSwingGnd", 18) != 0) {
            TonguePoint mark;
            mark.pos = point->pos;
            mark.kind = TONGUE_POINT_SWING;
            mark.rangeSq = 3.39e38f;
            for (int j = 0; j < n; j++) {
                NamedPoint* other = (NamedPoint*)NamedPoint__GetByIndex((char*)&gDataPath, j, 0);
                if (strncasecmp(other->name, "FrogTongueSwingDir", 18) == 0 && strcasecmp(point->name + 15, other->name + 18) == 0) {
                    mark.kind = TONGUE_POINT_SWING_ALONG;
                    Vec3f d = point->pos - other->pos;
                    mark.direction = d;
                    NormFast(mark.direction);
                    break;
                }
            }
            Array<TonguePoint>* marks = &Points(self);
            for (int j = 0; j < n; j++) {
                NamedPoint* other = (NamedPoint*)NamedPoint__GetByIndex((char*)&gDataPath, j, 0);
                if (strncasecmp(other->name, "FrogTongueSwingGnd", 18) == 0 && strcasecmp(point->name + 15, other->name + 18) == 0) {
                    Vec3f d = point->pos - other->pos;
                    mark.rangeSq = LenSq(d);
                    break;
                }
            }
            marks->Add(mark);
        }
    }
}

// The best point for the tongue, -1 for none: closer than 15 units and less than 45 degrees off the heading of the avatar, with the
// least sum of squared distance and angle.
int AvatarRoamFrog__FindTonguePoint(AvatarRoamFrog* self)
{
    int n = Points(self).count;
    float heading = WrapPi(self->avatar->yaw);
    float best = 3.39e38f;
    int found = -1;
    for (int i = 0; i < n; i++) {
        float distanceSq = LenSq(Points(self)[i].pos - self->avatar->pos);
        if (distanceSq < 225.0f) {
            F32 angle;
            Camera__TryComputeHeadingBetweenXZPoints(&self->avatar->pos, Points(self)[i].pos.x, Points(self)[i].pos.z, &angle);
            angle = Rad(angle);
            float off = Abs(WrapPi(angle - heading));
            if (off < kQuarterPi) {
                float score = distanceSq + off;
                if (found < 0 || score < best) {
                    best = score;
                    found = i;
                }
            }
        }
    }
    return found;
}
}

int AvatarRoamFrog::GetSaveSize() { return 16; }

int AvatarRoamFrog::Save(void* data, int save)
{
    F32* record = (F32*)data;
    if (save) {
        record[0] = unk_160;
        record[1] = unk_164;
    } else {
        Begin();
        unk_160 = record[0];
        unk_164 = record[1];
    }
    return AvatarRoamFrog::GetSaveSize();
}
