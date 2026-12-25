// The frog form of the avatar: jumps, and the tongue that catches hold of points of the level to swing or to be pulled there.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/query.h"
#include "game/world.h"
#include "math/geom.h"
#include "game/inline/helpers.h"
#include "game/inline/avatar_helpers.h"

// AvatarRoamFrog::tonguePhase
enum {
    TONGUE_IDLE = 0,
    TONGUE_THROWN = 1,
    TONGUE_PULL = 2,                        // pulls the avatar to the target
    TONGUE_ATTACHED = 3,                    // pulls it into the range of the swing
    TONGUE_SWING = 4,
    TONGUE_RELEASE = 5                      // goes back into the mouth
};

// AvatarTonguePoint::kind
enum {
    TONGUE_POINT_SWING = 0,
    TONGUE_POINT_SWING_ALONG = 1,           // swings in the plane of the direction
    TONGUE_POINT_GRAPNEL = 2,
    TONGUE_POINT_NONE = 3                   // the tongue hits a wall or nothing
};

// Animations of the avatar.
enum {
    ANIM_JUMP = 0x300,
    ANIM_TONGUE_THROW = 0x4300,
    ANIM_TONGUE_PULL = 0x4304
};

// The avatar stands, and the ground is too steep.
static inline bool OnSteepGround(AvatarModeRoam* mode)
{
    bool steep = false;
    if (mode->onGround && mode->steep) steep = true;
    return steep;
}

// The jaw, where the tongue begins.
extern "C" Vec3f AvatarRoamFrog__GetTongueRoot(AvatarRoamFrog* self) { return CActor__GetBonePos(self->avatar, self->jawBone); }

AvatarRoamFrog::AvatarRoamFrog(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      animalForm(avatar, &inputs),
      onStick(this, &AvatarRoamFrog::OnStick),
      onJumpPressed(this, &AvatarRoamFrog::OnJumpPressed),
      onTonguePressed(this, &AvatarRoamFrog::OnTonguePressed),
      onTongueReleased(this, &AvatarRoamFrog::OnTongueReleased),
      marks(8, 8)
{
}

// A jumps, B throws the tongue as long as it is held.
void AvatarRoamFrog::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &onStick;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJumpPressed;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_PRESSED] = &onTonguePressed;
    map.handlers[AVATAR_INPUT_L_B][AVATAR_INPUT_PRESSED] = &onTonguePressed;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_RELEASED] = &onTongueReleased;
    map.handlers[AVATAR_INPUT_L_B][AVATAR_INPUT_RELEASED] = &onTongueReleased;
    AvatarRoamFrog__CollectTonguePoints(this);
}

void AvatarRoamFrog::TuningChanged() {}

// A pressed: jumps from the ground, and once more in the air while the first jump still rises.
void AvatarRoamFrog::OnJumpPressed()
{
    int steep = OnSteepGround(mode);
    if (steep) return;
    int onGround = mode->onGround;
    if (onGround) {
        CAvatar__StartAnimation(avatar, ANIM_JUMP, 0, 0, 0, 1);
        canDoubleJump = 1;
        doubleJumped = steep;
        mode->doubleJumping = steep;
        return;
    }
    if (!canDoubleJump) return;
    if (avatar->vel.y <= 0.0f) return;
    CAvatar__StartAnimation(avatar, ANIM_JUMP, 1, 0, 0, 1);
    doubleJumped = 1;
    mode->doubleJumping = 1;
    canDoubleJump = onGround;
}

// B released: lets go with the tongue.
void AvatarRoamFrog::OnTongueReleased() { tonguePhase = TONGUE_RELEASE; }

// Throws the tongue: at the best point of the level or, if none is near, 15 units ahead, up to the first thing in the way.
void AvatarRoamFrog::OnTonguePressed()
{
    if (tonguePhase) return;
    CAvatar__StartAnimation(avatar, ANIM_TONGUE_THROW, 1, 1, 0, 1);
    Frog__NewTongueSwoosh((int*)&tongue);
    tonguePhase = TONGUE_THROWN;
    avatar->sounds->PlaySoundNoOffset("tongue_whip");
    tip = AvatarRoamFrog__GetTongueRoot(this);
    int i = AvatarRoamFrog__FindTonguePoint(this);
    if (i >= 0) {
        target = marks[i].Pos();
        targetKind = marks[i].kind;
        rangeSq = marks[i].rangeSq;
        direction = marks[i].Direction();
        locked = 1;
    } else {
        targetKind = TONGUE_POINT_NONE;
        Vec3f ahead = avatar->rot.Fwd();
        target = ahead * 15.0f + tip;
        gCollision->pool.Rewind();
        CQueryLine query;
        query.GetRay().SetSegment(tip, target);
        query.GetRay().SetMode(RayShape::kNearest);
        query.Ignore(avatar);
        locked = 0;
        RayHit hit;
        if (Cast(query, hit)) target = hit.pos;
    }
    reach = (target - tip).Length() - 0.01f;
    length = 0.0f;
    moveSpeed = 0.0f;
}

void AvatarRoamFrog::Begin()
{
    AvatarAnimalForm__Begin(&animalForm, "AnmlBoundFr");
    CAvatar* owner = avatar;
    savedFootBones[1] = owner->rightFootBone;
    savedFootBones[0] = owner->leftFootBone;
    CActor__FindBoneId(owner, "footLeft", &owner->leftFootBone);
    CActor__FindBoneId(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* roam = mode;
    CAvatar* feet = avatar;
    savedFootBones[2] = roam->toesLeftBone;
    savedFootBones[3] = roam->toesRightBone;
    U8 left = feet->leftFootBone, right = feet->rightFootBone;
    roam->toesLeftBone = left;
    roam->toesRightBone = right;
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Frog);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.StandardAir);
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, ANIM_STAND, 1, 1, 0, 1);
    {
        LazyValueBase* control = avatar->control;
        S32 on = 1;
        control->Set(&on);
    }
    HintTable__Show(&gGame->hints, 0, 0.0f, 0);
    tonguePhase = TONGUE_IDLE;
    tongue = 0;
    jawBone = CActor__GetBoneIdByName(avatar, "jaw");
    doubleJumped = 0;
    canDoubleJump = 0;
}

void AvatarRoamFrog::BeginStep() { AvatarModeRoam__BeginStep(mode); }

// The swing moves the avatar itself.
void AvatarRoamFrog::Step(F32 dt)
{
    if (tonguePhase != TONGUE_SWING) AvatarRoamState::Step(dt);
}

static inline void FixSpeed(AvatarRoamFrog* self, int fixed, float speed)
{
    self->speedFixed = fixed;
    self->fixedSpeed = speed;
}
static inline void SetGoalSpeed(AvatarModeRoam* mode, int speedMode, float speed)
{
    mode->speedMode = speedMode;
    mode->goalSpeed = speed;
}

// Runs the tongue: its phase, then its length and the ribbon that shows it. Unless it is on its way out, it is gone when it is shorter than 1.
// The swing is a pendulum of the arm around the axis: angle goes from 0 to twice startAngle (the angle between the
// arm and the vertical at the start) and back.
void AvatarRoamFrog::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    AvatarAnimalForm__AfterSteps(&animalForm, 1.0f);
    AvatarRoamFrog__EmptyAfterSteps(this);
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
        FixSpeed(this, 1, 0.0f);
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
            startAngle = ACos(Dot(along, down));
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
        moveSpeed = 7.5f;
        FixSpeed(this, 1, 7.5f);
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
        float rate = cosf(angle / (startAngle * 2.0f) * kPi - kHalfPi);
        if (rate < 0.0f) rate = 0.0f;
        float half = dt * 0.5f;
        float least = swingSide * 0.5f;
        angle += half * kPi * swingSide * rate + dt * least;
        if (angle > startAngle * 2.0f) swingSide = -1.0f;
        if (angle < 0.0f) swingSide = 1.0f;
        if (targetKind == TONGUE_POINT_SWING_ALONG && Abs(turn) >= 1e-7f) {
            float old = turn;
            Approach(turn, 0.0f, dt * rate);
            Mtx33 m;
            m.SetRotY(old - turn);
            axis = axis * m;
            arm = arm * m;
        }
        Vec3f offset = Vec3__RotateAboutAxis(angle, arm, axis);
        Vec3f place = offset + target;
        avatar->vel = (place - avatar->pos) * (1.2f / dt);
        float v = LenXZ(avatar->vel);
        moveSpeed = v;
        FixSpeed(this, 1, v);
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
    AvatarAnimalForm__End(&animalForm);
    avatar->rightFootBone = savedFootBones[1];
    avatar->leftFootBone = savedFootBones[0];
    U8 left = savedFootBones[2];
    U8 right = savedFootBones[3];
    AvatarModeRoam* roam = mode;
    roam->toesLeftBone = left;
    roam->toesRightBone = right;
    if (tongue) SwooshStreak__Free(tongue);
}

// The stick, ignored while the tongue is out.
void AvatarRoamFrog::OnStick(float x, float y)
{
    switch (tonguePhase) {
    case TONGUE_IDLE:
    case TONGUE_RELEASE:
        AvatarRoamState__OnStick(this, x, y);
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

void AvatarRoamFrog__EmptyAfterSteps(AvatarRoamFrog* self) {}

// Collects the named points of the level for the tongue. "FrogTongueGrapnel..." is one to be pulled to, "FrogTongueSwing<key>" one to
// swing on. "FrogTongueSwingDir<key>" gives the direction of that swing, the distance to "FrogTongueSwingGnd<key>" its range.
void AvatarRoamFrog__CollectTonguePoints(AvatarRoamFrog* self)
{
    int n = NamedPoint__GetCount(&gDataPath, 0);
    for (int i = 0; i < n; i++) {
        NamedPoint* point = NamedPoint__GetByIndex(&gDataPath, i, 0);
        if (strncasecmp(point->name, "FrogTongueGrapnel", 17) == 0) {
            AvatarTonguePoint mark;
            mark.pos = point->pos;
            mark.kind = TONGUE_POINT_GRAPNEL;
            ZeroVec(mark.direction);
            self->marks.Add(mark);
        } else if (strncasecmp(point->name, "FrogTongueSwing", 15) == 0 && strncasecmp(point->name, "FrogTongueSwingDir", 18) != 0 &&
                   strncasecmp(point->name, "FrogTongueSwingGnd", 18) != 0) {
            AvatarTonguePoint mark;
            mark.pos = point->pos;
            mark.kind = TONGUE_POINT_SWING;
            mark.rangeSq = 3.39e38f;
            for (int j = 0; j < n; j++) {
                NamedPoint* other = NamedPoint__GetByIndex(&gDataPath, j, 0);
                if (strncasecmp(other->name, "FrogTongueSwingDir", 18) == 0 && strcasecmp(point->name + 15, other->name + 18) == 0) {
                    mark.kind = TONGUE_POINT_SWING_ALONG;
                    Vec3f d = point->pos - other->pos;
                    mark.direction = d;
                    NormFast(mark.direction);
                    break;
                }
            }
            Array<AvatarTonguePoint>* marks = &self->marks;
            for (int j = 0; j < n; j++) {
                NamedPoint* other = NamedPoint__GetByIndex(&gDataPath, j, 0);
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
    int n = self->marks.count;
    float heading = WrapPi(self->avatar->yaw);
    float best = 3.39e38f;
    int found = -1;
    for (int i = 0; i < n; i++) {
        float distanceSq = LenSq(self->marks[i].pos - self->avatar->pos);
        if (distanceSq < 225.0f) {
            F32 angle;
            Camera__TryComputeHeadingBetweenXZPoints(&self->avatar->pos, self->marks[i].pos.x, self->marks[i].pos.z, &angle);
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
