// CTeeter: the seesaw. Its riders turn it by their weight, and a heavy landing throws those on the other side.
#define OWNS_800A5E60
#include "game/functions.h"
#include "game/collision.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/script.h"

enum { kEventTeeterTilted = EVENT_TO_ACTORS | 0x138 };

static const int kMaxTeeterRiders = 5;

extern "C" {
extern char gAttrReader[];              // reader of the level settings

int PlaySoundAt(const char* name, const Vec3f& pos, int) asm("Sfx__Play3DAtPos");
}

// Reads an angle in degrees; a missing setting leaves the default.
#define READ_ANGLE(key, oldKey, member) \
    value = Attr__ReadFloat(gAttrReader, key, oldKey); \
    if (value != 3.39e38f) member = Rad(value);

CTeeter::CTeeter() : CFloater(*kClass_Teeter) {}

// Reads the settings of the section teeter_info.
int CTeeter::Simple_v45()
{
    if (!CFloater::Simple_v45()) return 0;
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
    torqueX = 0.0f;
    torqueZ = 0.0f;
    tiltSent = 0;
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "teeter_info");
    float value = Attr__ReadFloat(gAttrReader, "teeter_init_x_rotation", "init_xangle");
    if (value != 3.39e38f) {
        initXAngle = Rad(value);
        CSimple__SetAngleX(this, initXAngle);
    }
    READ_ANGLE("teeter_min_x_rotation", "min_xangle", minXAngle)
    READ_ANGLE("teeter_max_x_rotation", "max_xangle", maxXAngle)
    value = Attr__ReadFloat(gAttrReader, "teeter_init_z_rotation", "init_zangle");
    if (value != 3.39e38f) CSimple__SetAngleZ(this, Rad(value));
    READ_ANGLE("teeter_min_z_rotation", "min_zangle", minZAngle)
    READ_ANGLE("teeter_max_z_rotation", "max_zangle", maxZAngle)
    READ_ANGLE("teeter_max_rotation_speed", "max_rotation_speed", maxRotationSpeed)
    value = Attr__ReadFloat(gAttrReader, "teeter_mass", "mass");
    if (value != 3.39e38f) mass = value;
    // The integer is compared with the mark of a missing float, so it always counts as set.
    int flag = Attr__ReadInt(gAttrReader, "teeter_seesaw", "seesaw");
    if (flag != 3.39e38f) seesaw = flag ? 1 : 0;
    CSimple__ReadTarget(this);
    creakTime = Timer__GetMilliseconds();
    ZeroVec(lastAngles);
    swinging = 0;
    return 1;
}

// Start of a step: the torque of the riders over the moment of inertia of the board with them. A CSimple of any kind
// weighs 4, others such as avatars 10.
void CTeeter::Protagonist_v25(F32 dt)
{
    if (!envActive) return;
    CFloater::Protagonist_v25(dt);
    if (lastHeading != angles.y) {
        lastHeading = angles.y;
        normal.Set(-sinf(lastHeading), 0.0f, -cosf(lastHeading));
        offset = -Dot(normal, CActor::pos);
    }
    float inertia = mass;
    torqueX = 0.0f;
    for (int i = 0; i < riderCount; i++) {
        float weight = IsType(riders[i], kClass_Simple) ? 4.0f : 10.0f;
        float lever = Dot(riders[i]->pos, normal) + offset;
        torqueX += weight * lever;
        inertia += weight * lever * lever;
    }
    torqueX *= -9.81f / inertia;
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
                CMover__JumpTo((char*)rider, &targetPos, targetYVel);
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

static inline bool SameSign(float a, float b)
{
    if (a == 0.0f || b == 0.0f || (a < 0.0f && b < 0.0f)) return true;
    return a > 0.0f && b > 0.0f;
}

// Turns the board. It stops at its limits, with a thump at the end that hits the ground if it passed the middle since
// the last one, and creaks at most every 1.3 seconds while it turns.
void CTeeter::Protagonist_v26(F32 dt)
{
    if (!envActive) return;
    Vec3f& speed = angVel;
    speed.x = torqueX * dt + lastSpeedX;
    speed.x = MaxN(speed.x, -maxRotationSpeed);
    speed.x = MinN(speed.x, maxRotationSpeed);
    speed.z = torqueZ * dt + lastSpeedZ;
    speed.z = MaxN(speed.z, -maxRotationSpeed);
    speed.z = MinN(speed.z, maxRotationSpeed);
    int stopped = 0;
    CSimple__AdvanceTransform(this, dt);
    if (angles.x < minXAngle) {
        angles.x = minXAngle;
        angVel.x = 0.0f;
        stopped = 1;
        if (swinging) {
            Vec3f end(0.0f, 0.0f, -((ObbShape*)ActorInterface_v14())->radius);
            PlaySoundAt("teeter_thump", Self(CActor::pos) + end * rot, 0);
            swinging = 0;
        }
    } else if (angles.x > maxXAngle) {
        angles.x = maxXAngle;
        angVel.x = 0.0f;
        stopped = 1;
        if (swinging) {
            Vec3f end(0.0f, 0.0f, ((ObbShape*)ActorInterface_v14())->radius);
            PlaySoundAt("teeter_thump", Self(CActor::pos) + end * rot, 0);
            swinging = 0;
        }
    }
    // 10 degrees nearer to level than at the start.
    if (Abs(initXAngle) - Abs(angles.x) > 0.1745329 && !tiltSent) {
        EventHandler& self = *this;
        CEventDispatcher__Send((char*)&gEvents, kEventTeeterTilted, 0, this, &self);
        tiltSent = 1;
    }
    if (!SameSign(angles.x, lastAngles.x)) swinging = 1;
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
            if (angVel.x > 0.0f) PlaySoundAt("g_ttr_tottr3", CActor::pos, 0);
            else PlaySoundAt("g_ttr_tottr4", CActor::pos, 0);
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
