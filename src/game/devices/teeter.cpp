// CTeeter: the seesaw. Its riders turn it by their weight. If it has a target, a landing throws the movers on the other side there.
#include "game/functions.h"
#include "game/collision.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/script.h"

enum { kEventTeeterTilted = EVENT_TO_ACTORS | EVENT_TEETER_TILTED };

static const int kMaxTeeterRiders = 5;

static inline void PlayAt_Teeter(const char* name, const Vec3f& pos) { Sfx__Play3DAtPos(name, &pos, 0); }

// Reads an angle in degrees; a missing setting leaves the default.
#define READ_ANGLE(key, oldKey, member) \
    value = Attr__ReadFloat(&gAttrReader, key, oldKey); \
    if (value != kNoSetting) member = Rad(value);

CTeeter::CTeeter() : CFloater(*kClass_Teeter) {}

// Reads the settings of the section teeter_info.
int CTeeter::Setup()
{
    if (!CFloater::Setup()) return 0;
    seesaw = 1;
    unk_4F0 = 0.5f;
    mass = 10.0f;
    minXAngle = -Rad(20.0f);
    maxXAngle = Rad(20.0f);
    minZAngle = -Rad(20.0f);
    maxZAngle = Rad(20.0f);
    maxRotationSpeed = 10000.0f;
    lastHeading = angles.y;
    normal.Set(-sinf(lastHeading), 0.0f, -cosf(lastHeading));
    offset = -Dot(normal, CActor::pos);
    riderCount = 0;
    angularAccelX = 0.0f;
    angularAccelZ = 0.0f;
    tiltSent = 0;
    PropertyStream__OnRead(&gAttrReader);
    AttribReader_BeginSection(&gAttrReader, "teeter_info");
    float value = Attr__ReadFloat(&gAttrReader, "teeter_init_x_rotation", "init_xangle");
    if (value != kNoSetting) {
        initXAngle = Rad(value);
        CSimple__SetAngleX(this, initXAngle);
    }
    READ_ANGLE("teeter_min_x_rotation", "min_xangle", minXAngle)
    READ_ANGLE("teeter_max_x_rotation", "max_xangle", maxXAngle)
    value = Attr__ReadFloat(&gAttrReader, "teeter_init_z_rotation", "init_zangle");
    if (value != kNoSetting) CSimple__SetAngleZ(this, Rad(value));
    READ_ANGLE("teeter_min_z_rotation", "min_zangle", minZAngle)
    READ_ANGLE("teeter_max_z_rotation", "max_zangle", maxZAngle)
    READ_ANGLE("teeter_max_rotation_speed", "max_rotation_speed", maxRotationSpeed)
    value = Attr__ReadFloat(&gAttrReader, "teeter_mass", "mass");
    if (value != kNoSetting) mass = value;
    // The integer is compared with the mark of a missing float, so it always counts as set.
    int flag = Attr__ReadInt(&gAttrReader, "teeter_seesaw", "seesaw");
    if (flag != kNoSetting) seesaw = flag ? 1 : 0;
    CSimple__ReadTarget(this);
    creakTime = Timer__GetMilliseconds();
    ZeroVec(lastAngles);
    swinging = 0;
    return 1;
}

// Start of a step: the torque of the riders over the moment of inertia of the board with them. A CSimple of any kind
// weighs 4, others such as avatars 10.
void CTeeter::BeginStep()
{
    if (!envActive) return;
    CFloater::BeginStep();
    if (lastHeading != angles.y) {
        lastHeading = angles.y;
        normal.Set(-sinf(lastHeading), 0.0f, -cosf(lastHeading));
        offset = -Dot(normal, CActor::pos);
    }
    float inertia = mass;
    angularAccelX = 0.0f;
    for (int i = 0; i < riderCount; i++) {
        float weight = IsType(riders[i], kClass_Simple) ? 4.0f : 10.0f;
        float lever = Dot(riders[i]->pos, normal) + offset;
        angularAccelX += weight * lever;
        inertia += weight * lever * lever;
    }
    angularAccelX *= -9.81f / inertia;
    lastSpeedX = X(angVel);
    lastSpeedZ = Z(angVel);
}

static inline float SpeedY(const CActor* actor) { return actor->vel.y; }

// Somebody lands on the board. If it has a target, the movers on the other side fly there. The landing changes the
// speed of the board by its angular momentum, unless the board already lies on that side.
void CTeeter::ProtagonistOn(CActor* who)
{
    float lever = Dot(who->Pos(), normal) + offset;
    float inertia = mass;
    for (int i = 0; i < riderCount; i++) {
        float riderLever = Dot(riders[i]->pos, normal) + offset;
        float weight = IsType(riders[i], kClass_Simple) ? 4.0f : 10.0f;
        inertia += weight * riderLever * riderLever;
        if (hasTarget) {
            CMover* rider = (CMover*)(CActor*)riders[i];
            if (IsType(rider, kClass_Mover) && !rider->ballistic.active && riderLever * lever < 0.0f)
                CMover__JumpTo(rider, &targetPos, targetYVel);
        }
    }
    if (riderCount < kMaxTeeterRiders) {
        riders[riderCount] = who;
        bool atStop = false;
        if (!(lever > 0.0f)) atStop = angles.x >= maxXAngle;
        else if (!(angles.x > minXAngle)) atStop = true;
        if (!atStop && lever * angVel.x - SpeedY(who) > 0.0f) {
            float moment = lever * 10.0f;
            angVel.x = (angVel.x * inertia + moment * who->vel.y) / (moment * lever + inertia);
        }
        DebugPrintf("CTeeter::ProtagonistOn() : added [%s] [%d]\n", who->ts->Name(), riderCount + 1);
        riderCount++;
        who->deathEvents |= EVENT_TO_ACTORS;
    }
    CSimple::ProtagonistOn(who);
}

void CTeeter::ProtagonistOff(CActor* who)
{
    int i;
    for (i = 0; i < riderCount; i++) {
        if (riders[i] == who) {
            DebugPrintf("CTeeter::ProtagonistOff() : removed [%s] [%d]\n", who->ts->Name(), riderCount - 1);
            break;
        }
    }
    if (i < riderCount) {
        for (; i < riderCount - 1; i++) riders[i] = riders[i + 1];
        riderCount--;
    }
    CSimple::ProtagonistOff(who);
}

static inline bool SameSign_Teeter(float a, float b)
{
    if (a == 0.0f || b == 0.0f || (a < 0.0f && b < 0.0f)) return true;
    return a > 0.0f && b > 0.0f;
}

// Turns the board. It stops at its limits, with a thump at the end that hits the ground if it passed the middle since
// the last one, and creaks at most every 1.3 seconds while it turns.
void CTeeter::Move(F32 dt)
{
    if (!envActive) return;
    Vec3f& speed = angVel;
    speed.x = angularAccelX * dt + lastSpeedX;
    speed.x = MaxN(speed.x, -maxRotationSpeed);
    speed.x = MinN(speed.x, maxRotationSpeed);
    speed.z = angularAccelZ * dt + lastSpeedZ;
    speed.z = MaxN(speed.z, -maxRotationSpeed);
    speed.z = MinN(speed.z, maxRotationSpeed);
    int stopped = 0;
    CSimple__AdvanceTransform(this, dt);
    if (angles.x < minXAngle) {
        angles.x = minXAngle;
        angVel.x = 0.0f;
        stopped = 1;
        if (swinging) {
            Vec3f end(0.0f, 0.0f, -((ObbShape*)GetBox())->radius);
            PlayAt_Teeter("teeter_thump", Self(CActor::pos) + end * rot);
            swinging = 0;
        }
    } else if (angles.x > maxXAngle) {
        angles.x = maxXAngle;
        angVel.x = 0.0f;
        stopped = 1;
        if (swinging) {
            Vec3f end(0.0f, 0.0f, ((ObbShape*)GetBox())->radius);
            PlayAt_Teeter("teeter_thump", Self(CActor::pos) + end * rot);
            swinging = 0;
        }
    }
    // 10 degrees nearer to level than at the start.
    if (Abs(initXAngle) - Abs(angles.x) > 0.1745329 && !tiltSent) {
        EventHandler& self = *this;
        CEventDispatcher__Send(&gEvents, kEventTeeterTilted, 0, this, &self);
        tiltSent = 1;
    }
    if (!SameSign_Teeter(angles.x, lastAngles.x)) swinging = 1;
    lastAngles = angles;
    if (!seesaw) {
        if (Self(angles).z < minZAngle) {
            Self(angles).z = minZAngle;
            Self(angVel).z = 0.0f;
            stopped = 1;
        } else if (Self(angles).z > maxZAngle) {
            Self(angles).z = maxZAngle;
            Self(angVel).z = 0.0f;
            stopped = 1;
        }
    }
    if (angVel.x > 0.3f || angVel.x < -0.3f) {
        if (Timer__GetMilliseconds() > creakTime + 1300) {
            creakTime = Timer__GetMilliseconds();
            if (angVel.x > 0.0f) Sfx__Play3DAtPos("g_ttr_tottr3", &this->CActor::pos, 0);
            else Sfx__Play3DAtPos("g_ttr_tottr4", &this->CActor::pos, 0);
        }
    }
    if (stopped) {
        rot.SetRotX(angles.x);
        rot.RotateY(Self(angles).y);
        rot.RotateZ(Self(angles).z);
    }
    CFloater__UpdateMovement(this, dt);
    obbCenter = obbCenterLocal * rot + CActor::pos;
}

const char* CTeeter::GetTypeName() { return "Teeter"; }

void CTeeter::HandleEvent(int id, void* data, CActor* sender)
{
    if ((U16)id == EVENT_ACTOR_REMOVED && sender && IsType(sender, kClass_Protagonist)) ProtagonistOff(sender);
    CSimple::HandleEvent(id, data, sender);
}
