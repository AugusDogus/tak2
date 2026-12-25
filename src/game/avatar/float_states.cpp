// Floating down a river: contacts, sounds and animations of the float, its settings, and the state of the avatar on it.
#define OWNS_80167438
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/query.h"
#include "game/world.h"

// An effect that follows the avatar and is switched on and off. The header calls it AvatarLoopSound.
struct FloatEmitter {
    S32 active;
    S32 emitter;                        // id of an Emitter
};

// AvatarFloatKayakState::sounds
enum { EMITTER_JUJU_HOVER = 0, EMITTER_JUJU_HOVER2 = 1, EMITTER_WAKE = 2 };

// Animations of the ride. Left is a stick position below 0.
enum FloatAnimation {
    ANIM_WAKE_UP = 0x3700,
    ANIM_FLOAT = 0x4900,
    ANIM_JUMP = 0x4A00,
    ANIM_LAND = 0x4B00,
    ANIM_DUCK = 0x4C00,
    ANIM_DUCK_END = 0x4D00,
    ANIM_LEAN_LEFT = 0x4E00,
    ANIM_LEAN_RIGHT = 0x4F00,
    ANIM_RIGHT_TO_LEFT = 0x5100,
    ANIM_LEFT_TO_RIGHT = 0x5200,
    ANIM_ATTACK_A = 0x5900,
    ANIM_ATTACK_B = 0x5A00
};

#define kContactIgnored lbl_80407084    // 0
#define kContactHandled lbl_80407088    // 1
#define kContactPush lbl_80407090       // 4: the avatar is pushed out of the contact

extern template struct FunctorA<AvatarFloatKayakState>;
extern template struct FunctorB<AvatarFloatKayakState>;

extern "C" {
extern const S32 kContactIgnored, kContactHandled, kContactPush;
extern F32 lastIgnoredTime asm("lbl_80405148");     // game time of the last ignored contact
extern U8 lastSurface asm("lbl_80405144");          // surface type of the last accepted contact

void AvatarModeFloat__PlayEvent(AvatarModeFloat* mode, const char* name, int animation, float damage);
void AvatarFloatKayakState__JumpReleased(AvatarFloatKayakState* self);
void AvatarFloatKayakState__DuckReleased(AvatarFloatKayakState* self);
void AvatarFloatKayakState__Steer(AvatarFloatKayakState* self, float x, float y);
FloatEmitter* FloatEmitter__ctor(FloatEmitter* self);
void FloatEmitter__Activate(FloatEmitter* self);
void FloatEmitter__Deactivate(FloatEmitter* self);
void FloatEmitter__Create(FloatEmitter* self, const char* name, CAvatar* avatar);

int StartAnimation(CAvatar* avatar, U16 animation, int, int, int, int) asm("CAvatar__StartAnimation");
void SendEventToAll(CEventDispatcher* events, int id, int data, void* sender) asm("CEventDispatcher__SendToAll");
int CreateEmitter(const char* name, Vec3f* pos, Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int ActivateEmitter(int emitter) asm("Emitter__Activate");
int DeactivateEmitter(int emitter) asm("Emitter__Deactivate");
CollisionInterface* ShapeAgainst(CActor* actor, CStageEntity* other) asm("CActor__GetShape");
int TestContact(CAvatar* avatar, CActor* other, Contact** contact, int test, F32* distance) asm("CAvatar__NeedsPushOut");
void GetSurfaces(Contact* contact, Vec3f* point, Vec3f* normal, U8* a, U8* b) asm("Contact__GetSurfaces");
void Crash(AvatarModeFloat* mode, int surface, const Vec3f* point, const Vec3f& normal) asm("AvatarModeFloat__Crash");
}

static inline int HasHardSurface(AvatarModeFloat* mode) { int r = 1; if (mode->tuning->HardSurface == 0) r = 0; return r; }
static inline FloatEmitter* Emitter(AvatarFloatKayakState* s, int i) { return (FloatEmitter*)&s->sounds[i]; }
static inline int CurrentAnimation(CAvatar* avatar) { return ts_GetCurrentScript((char*)avatar->ts, 0); }
static inline void SetJump(AvatarFloatKayakState* s, int jumping, float time) { s->jumping = jumping; s->jumpTime = time; }
static inline void SetDuck(AvatarFloatKayakState* s, int ducking, float time) { s->ducking = ducking; s->duckTime = time; }
// Force for one frame that changes the speed like v would in a thirtieth of a second.
static inline void AddImpulse(AvatarModeFloat* mode, const Vec3f& v, float dt) { mode->body.force += v * 0.03333f * (1.0f / dt); }
static inline void AddForce(AvatarModeFloat* mode, const Vec3f& v) { mode->body.force += v; }
static inline void SetSegment(RayShape& ray, const Vec3f& a, const Vec3f& b) { ray.Start() = a; ray.Dir() = b - a; }
static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

extern "C" {
// Contact of the float with a surface. Without HardSurface, feathers and pickups are ignored, and so is everything but
// "wetbeach" until a quarter of a second has passed since the last ignored contact. With HardSurface, a float that
// touches a coloured triangle (the river, whose colour is the direction of the flow) counts as at least 0.01 submerged.
// The original tests hit.hasColor also when the ray did not hit a triangle and nothing has set it.
int AvatarModeFloat__TouchSurface(AvatarModeFloat* mode, int surface, const Vec3f* point, const Vec3f* normal, float depth)
{
    if (!HasHardSurface(mode)) {
        if (surface == CSurfaceTable__FindType(gSurfaces, "Feather", -1) || surface == CSurfaceTable__FindType(gSurfaces, "pickup", -1))
            return kContactIgnored;
        float now = gTime.prevTime;
        if (surface != CSurfaceTable__FindType(gSurfaces, "wetbeach", -1) && now - lastIgnoredTime < 0.25f) {
            lastIgnoredTime = now;
            return kContactIgnored;
        }
        lastSurface = surface;
    } else {
        CQueryLine query;
        SetSegment(query.ray, *point - *normal, *point + *normal);
        query.includeMask = kLayer80000000;
        query.GetRay().SetMode(0x10);       // kRayNearest
        RayHit hit;
        gCollision->pool.Rewind();
        Cast(query, hit);
        FloatingBody* body = &mode->body;
        if (hit.hasColor && body->submersion <= 0.0f) body->submersion = 0.01f;
    }
    FloatingBody__Bounce(&mode->body, (Vec3f*)point, (Vec3f*)normal, depth);
    return kContactHandled;
}

// Something happens on the float. The name, if there is one, is that of a sound, of an effect, and with a 2 at the end of
// a line of the character; the line of the character that is played has a prefix. animation is -1 for none.
void AvatarModeFloat__PlayEvent(AvatarModeFloat* mode, const char* name, int animation, float damage)
{
    if ((int)(damage * 100.0f) > 0) {
        float change = -damage;
        CAvatar__AdjustHealth(mode->avatar, change);
        SendEventToAll(&gEvents, EVENT_TO_ACTORS | 0xDB, (int)(change * 100.0f), mode->avatar);
    }
    if (name) {
        float volume = 1.0f;
        Sound__Play3DWithSourceAndVolumePitch(name, &mode->avatar->CActor::pos, volume, 0.0f, 0);
        int played = 0;
        char line[0x40];
        char ownLine[0x40];
        strcpy(line, name);
        strcat(line, "2");
        switch (gGame->characters[mode->avatar->playerIndex]) {
        case 4: sprintf(ownLine, "jib_%s", line); break;
        case 2: sprintf(ownLine, "jbv_%s", line); break;
        case 8: sprintf(ownLine, "TLA_%s", line); break;
        case 5: sprintf(ownLine, "flo_%s", line); break;
        case 6: sprintf(ownLine, "fau_%s", line); break;
        case 7: sprintf(ownLine, "dju_%s", line); break;
        case 3: sprintf(ownLine, "loc_%s", line); break;
        default: played = AvatarVoice__Say((char*)&mode->avatar->voice, line, 0, volume); break;
        }
        if (!played) {
            if (!AvatarVoice__Say((char*)&mode->avatar->voice, ownLine, 0, volume))
                AvatarVoice__Say((char*)&mode->avatar->voice, line, 0, volume);
        }
    }
    if (name) ParticleEffect__Spawn(name, &mode->avatar->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (animation != -1) StartAnimation(mode->avatar, animation, 1, 0, 0, 1);
}

// FCB_Behavior_36B148::FCB_Behavior_v00, the up vector of the camera: the normal of the river below the avatar, or straight up.
Vec3f FCB_Behavior_36B148__GetUp(FCB_Behavior_36B148* self, FlexibleCamera* camera, float dt)
{
    RayHit hit;
    self->avatar->floatHit->Get(&hit);
    if (hit.surface != 0xff) return hit.normal;
    return Vec3f(0.0f, 1.0f, 0.0f);
}
}

// The base of the floating states passes everything on to the mode.
AvatarFloatState::AvatarFloatState(CAvatar* a, AvatarModeFloat* m) : AvatarState(a) { mode = m; }
void AvatarFloatState::Begin() { CAvatar__SetInputMap(avatar, &inputs); }
void AvatarFloatState::Think() { mode->AvatarModeFloat_v14(); }
void AvatarFloatState::BeginStep(F32 dt) { mode->AvatarModeFloat_v15(); }
void AvatarFloatState::Step(F32 dt) { mode->AvatarModeFloat_v16(dt); }
void AvatarFloatState::EndStep(F32 dt) { mode->AvatarModeFloat_v17(); }
void AvatarFloatState::AfterSteps() { mode->AvatarModeFloat_v18(); }

// Registers a setting of the tuning under the prefix and its own name: default, lowest and highest value.
#define SETTING(kind, name, value, low, high) \
    strcpy(key + length, #name); \
    AvatarConfig__Register##kind##Setting((char*)config, (char*)&self->name, key, value, low, high, 0)

extern "C" {
void AvatarFloatTuning__Register(AvatarFloatTuning* self, AvatarTuning* config, const char* prefix)
{
    char key[100];
    strcpy(key, prefix);
    int length = strlen(key);
    SETTING(Float, GravityStrength, 14.0f, 0.0f, 20.0f);
    SETTING(Int, HardSurface, 1, 0, 1);
    SETTING(Int, CollisionLayer, 0, 0, 32);
    SETTING(Float, InverseAvatarMass, 2.0f, 1.0f, 10.0f);
    SETTING(Float, FlowForceScale, 2.0f, 0.0f, 5.0f);
    SETTING(Float, AvatarHeight, 1.0f, 0.0f, 2.0f);
    SETTING(Float, AvatarWaterLineHeight, 0.4f, 0.001f, 2.0f);
    SETTING(Float, WaterDepth, 0.6f, 0.0f, 2.0f);
    SETTING(Float, AngularInertia, 0.001f, 0.0f, 0.01f);
    SETTING(Float, AngularDampening, 0.95f, 0.8f, 1.0f);
    SETTING(Float, ForwardTorqueScale, 1.0f, 0.0f, 4.0f);
    SETTING(Float, UpTorqueScale, 1.0f, 0.0f, 4.0f);
    SETTING(Float, MaxJumpPressTime, 0.33337f, 0.0f, 2.0f);
    SETTING(Float, MaxDuckPressTime, 5.0f, 1.0f, 20.0f);
    SETTING(Float, MinTimeBetweenJumps, 0.0f, 0.0f, 10.0f);
    SETTING(Float, MinTimeBetweenDucks, 0.75f, 0.0f, 2.0f);
    SETTING(Float, JumpHoldForceScale, 0.0f, 0.0f, 50.0f);
    SETTING(Float, DuckForceScale, 5.0f, 1.0f, 10.0f);
    SETTING(Float, MaxCrashDamageSpeed, 0.0f, 10.0f, 50.0f);
    SETTING(Float, MinCrashForEffect, 0.1f, 0.0f, 1.0f);
    SETTING(Float, Min2CrashForEffect, 0.2f, 0.0f, 1.0f);
    SETTING(Float, CrashDamage, 0.2f, 0.0f, 0.5f);
    SETTING(Float, JumpReleaseForceScale, 20.0f, 100.0f, 400.0f);
    SETTING(Float, ControlForceOutOfWater, 3.0f, 0.0f, 50.0f);
    SETTING(Float, ControlForceInWater, 10.0f, 5.0f, 50.0f);
    SETTING(Float, TurningTorqueScale, 1.0f, 0.0f, 5.0f);
    SETTING(Float, LandHardLimit, 0.0f, 10.0f, 50.0f);
    SETTING(Float, AccelForceInWater, 0.0f, 0.0f, 20.0f);
    SETTING(Float, AccelForceOutOfWater, 0.0f, 0.0f, 20.0f);
    SETTING(Float, BrakeForceInWater, 0.0f, 0.0f, 20.0f);
    SETTING(Float, BrakeForceOutOfWater, 0.0f, 0.0f, 20.0f);
    SETTING(Float, WoodCrashDamage, 0.2f, 0.0f, 0.5f);
    SETTING(Float, StoneCrashDamage, 0.2f, 0.0f, 0.5f);
    SETTING(Float, SandCrashDamage, 0.2f, 0.0f, 0.5f);
    SETTING(Float, DirtCrashDamage, 0.2f, 0.0f, 0.5f);
    SETTING(Float, WetBeachCrashDamage, 0.2f, 0.0f, 0.5f);
    SETTING(Float, SlowCrashDamage, 0.2f, 0.0f, 0.5f);
    SETTING(Float, ManaBurnRate, 5.0f, 0.0f, 10.0f);
    SETTING(Float, JujuAccelStrength, 10.0f, 0.0f, 20.0f);
    SETTING(Float, MomentumMaintainWeight, 0.2f, 0.0f, 1.0f);
    SETTING(Float, TurnLeanScale, 1.0f, -1.0f, 1.0f);
    SETTING(Float, MinTimeBetweenAttacks, 0.0f, 0.0f, 1.0f);
    SETTING(Float, RRWoodySpearDamage, 0.05f, 0.0f, 0.5f);
}

// Values before the settings are read. Four of them differ from the registered defaults.
void AvatarFloatTuning__SetDefaults(AvatarFloatTuning* self)
{
    self->GravityStrength = 14.0f;
    self->HardSurface = 1;
    self->CollisionLayer = 0;
    self->InverseAvatarMass = 2.0f;
    self->FlowForceScale = 2.0f;
    self->AvatarHeight = 1.0f;
    self->AvatarWaterLineHeight = 0.4f;
    self->WaterDepth = 0.6f;
    self->AngularInertia = 0.0015f;
    self->AngularDampening = 0.9f;
    self->ForwardTorqueScale = 2.0f;
    self->UpTorqueScale = 2.0f;
    self->MaxJumpPressTime = 0.33337f;
    self->MaxDuckPressTime = 5.0f;
    self->MinTimeBetweenJumps = 0.0f;
    self->MinTimeBetweenDucks = 0.75f;
    self->JumpHoldForceScale = 0.0f;
    self->DuckForceScale = 5.0f;
    self->MaxCrashDamageSpeed = 0.0f;
    self->MinCrashForEffect = 0.1f;
    self->Min2CrashForEffect = 0.2f;
    self->CrashDamage = 0.2f;
    self->JumpReleaseForceScale = 20.0f;
    self->ControlForceOutOfWater = 3.0f;
    self->ControlForceInWater = 10.0f;
    self->TurningTorqueScale = 1.0f;
    self->LandHardLimit = 0.0f;
    self->AccelForceInWater = 0.0f;
    self->AccelForceOutOfWater = 0.0f;
    self->BrakeForceInWater = 0.0f;
    self->BrakeForceOutOfWater = 0.0f;
    self->WoodCrashDamage = 0.2f;
    self->StoneCrashDamage = 0.2f;
    self->SandCrashDamage = 0.2f;
    self->DirtCrashDamage = 0.2f;
    self->WetBeachCrashDamage = 0.2f;
    self->SlowCrashDamage = 0.2f;
    self->ManaBurnRate = 5.0f;
    self->JujuAccelStrength = 10.0f;
    self->MomentumMaintainWeight = 0.2f;
    self->TurnLeanScale = 1.0f;
    self->MinTimeBetweenAttacks = 0.0f;
    self->RRWoodySpearDamage = 0.05f;
}
}

// The emitters are cleared by their constructors, before the handlers are bound.
static inline AvatarFloatKayakState* InitEmitters(AvatarFloatKayakState* s)
{
    FloatEmitter__ctor(Emitter(s, EMITTER_JUJU_HOVER));
    FloatEmitter__ctor(Emitter(s, EMITTER_JUJU_HOVER2));
    FloatEmitter__ctor(Emitter(s, EMITTER_WAKE));
    return s;
}

AvatarFloatKayakState::AvatarFloatKayakState(CAvatar* a, AvatarModeFloat* m)
    : AvatarFloatState(a, m),
      on_10C(InitEmitters(this), &AvatarFloatKayakState::On_80169D38),
      on_11C(this, &AvatarFloatKayakState::On_801696F8),
      on_12C(this, &AvatarFloatKayakState::On_80169998),
      on_13C(this, &AvatarFloatKayakState::On_80169B04),
      on_14C(this, &AvatarFloatKayakState::On_80169BB0),
      on_15C(this, &AvatarFloatKayakState::On_80169CA0),
      on_16C(this, &AvatarFloatKayakState::On_80169C08)
{
    jumpTime = 0.0f;
    duckTime = 0.0f;
    jumping = 0;
    ducking = 0;
    attackTime = 1000.0f;
    unk_1A4 = 0;
}

void AvatarFloatKayakState::Init()
{
    AvatarInputMap* map = &inputs;
    map->stick = &on_10C;
    map->handlers[4][0] = &on_11C;
    map->handlers[4][1] = &on_12C;
    map->handlers[5][0] = &on_13C;
    map->handlers[5][1] = &on_14C;
    map->handlers[6][0] = &on_13C;
    map->handlers[6][1] = &on_14C;
    map->handlers[2][0] = &on_16C;
    inputs.handlers[0][0] = &on_15C;
    map->handlers[7][0] = &on_16C;
    map->handlers[9][0] = &on_15C;
}

void AvatarFloatKayakState::Begin()
{
    AvatarFloatState::Begin();
    FloatEmitter__Create(Emitter(this, EMITTER_JUJU_HOVER), "JujuHoverEmitter", avatar);
    FloatEmitter__Create(Emitter(this, EMITTER_JUJU_HOVER2), "JujuHoverEmitter2", avatar);
    FloatEmitter__Create(Emitter(this, EMITTER_WAKE), "WakeEmitter", avatar);
    F32 x, y;
    CAvatar__GetStick(avatar, &x, &y);
    AvatarFloatKayakState__Steer(this, x, y);
    mode->body.force.Zero();
    // Everything is allowed at once.
    SetJump(this, 0, mode->tuning->MinTimeBetweenJumps);
    SetDuck(this, 0, mode->tuning->MinTimeBetweenDucks);
    attackTime = mode->tuning->MinTimeBetweenAttacks;
    if (HasHardSurface(mode)) AvatarModeFloat__PlayEvent(mode, 0, ANIM_FLOAT, 0.0f);
    CCameraMgr* camera = avatar->camera;
    savedCameraMode = camera->stack.CurrentId();
    if (savedCameraMode != kFlexibleCam) {
        CCameraMgr__SetBlendTime(camera, 0.5f);
        if (camera->stack.SetCurrent(kFlexibleCam)) camera->BlendFromHere();
    }
}

void AvatarFloatKayakState::End() {}

// Counts down the stun. After it the avatar wakes up and cannot be hurt for 3 seconds.
void AvatarFloatKayakState::AvatarState_v04()
{
    if (avatar->stunTime > 0.0f) {
        Approach(avatar->stunTime, 0.0f, gTime.dt);
        if (avatar->stunTime == 0.0f) {
            avatar->Actor_v11(0);
            CAvatar__StartAnimation(avatar, ANIM_WAKE_UP, 1, 1, 0, 1);
            avatar->invulnerableTime = 3.0f;
        }
        CAvatar__EnableControl(avatar, 1);
    }
}

// Ends the stun at once.
void AvatarFloatKayakState::AvatarState_v03()
{
    avatar->Actor_v11(0);
    CAvatar__StartAnimation(avatar, ANIM_WAKE_UP, 1, 1, 0, 1);
    avatar->invulnerableTime = 3.0f;
    CAvatar__EnableControl(avatar, 1);
}

extern "C" {
// Jump button pressed, in the water. With HardSurface the float jumps at once, otherwise the jump is charged until the
// button is released. FloatingBody::riding is 1 from a jump until the float is back in the water.
void AvatarFloatKayakState__JumpPressed(AvatarFloatKayakState* self)
{
    if (self->jumpTime < self->mode->tuning->MinTimeBetweenJumps) return;
    if (self->jumping || self->ducking) return;
    if (!AvatarGetScriptVarInt((char*)self->avatar, "RR_jump_enabled", 0)) return;
    FloatingBody* body = &self->mode->body;
    if (body->submersion <= 0.0f) return;
    if (HasHardSurface(self->mode)) {
        float up = self->mode->tuning->JumpReleaseForceScale;
        body->riding = 1;
        AddImpulse(self->mode, self->mode->body.surface.ToLocal(Vec3f(0.0f, up, 0.0f)), gTime.dt);
        CActor__SetAnimScriptVarInt((char*)self->avatar, "jumpType", 1, 0);
        AvatarModeFloat__PlayEvent(self->mode, "Float_JumpTrigger", ANIM_JUMP, 0.0f);
        self->jumpTime = 0.0f;
    } else {
        CurrentAnimation(self->avatar);
        self->jumpTime = 0.0f;
        self->jumping = 1;
        CActor__SetAnimScriptVarInt((char*)self->avatar, "jumpType", 0, 0);
        AvatarModeFloat__PlayEvent(self->mode, "Float_JumpCharge", ANIM_JUMP, 0.0f);
    }
}

// Jump button released: jumps with the share of the force that the button was held for.
void AvatarFloatKayakState__JumpReleased(AvatarFloatKayakState* self)
{
    if (!self->jumping) return;
    if (HasHardSurface(self->mode)) return;
    float up = self->jumpTime * self->mode->tuning->JumpReleaseForceScale / self->mode->tuning->MaxJumpPressTime;
    self->mode->body.riding = 1;
    AddImpulse(self->mode, Vec3f(0.0f, up, 0.0f), gTime.dt);
    CActor__SetAnimScriptVarInt((char*)self->avatar, "jumpType", 1, 0);
    AvatarModeFloat__PlayEvent(self->mode, "Float_JumpTrigger", ANIM_JUMP, 0.0f);
    self->jumpTime = 0.0f;
    self->jumping = 0;
}

// Duck button pressed, in the water.
void AvatarFloatKayakState__DuckPressed(AvatarFloatKayakState* self)
{
    AvatarModeFloat* mode = self->mode;
    if (self->duckTime < mode->tuning->MinTimeBetweenDucks) return;
    if (self->ducking || self->jumping) return;
    if (!(mode->body.submersion > 0.0f)) return;
    CurrentAnimation(self->avatar);
    self->duckTime = 0.0f;
    self->ducking = 1;
    AvatarModeFloat__PlayEvent(self->mode, "Float_DuckStart", ANIM_DUCK, 0.0f);
}

// Duck button released.
void AvatarFloatKayakState__DuckReleased(AvatarFloatKayakState* self)
{
    if (self->ducking) {
        self->ducking = 0;
        self->duckTime = 0.0f;
        AvatarModeFloat__PlayEvent(self->mode, "Float_DuckEnd", ANIM_DUCK_END, 0.0f);
    }
}

// The two attacks. They exist only in Silverfin River, without HardSurface and with a MinTimeBetweenAttacks.
void AvatarFloatKayakState__AttackB(AvatarFloatKayakState* self)
{
    AvatarModeFloat* mode = self->mode;
    if (HasHardSurface(mode)) return;
    if (gWorld->setup->level != LEVEL_ST1RR2) return;
    float pause = mode->tuning->MinTimeBetweenAttacks;
    if (Abs(pause) < 1e-07f) return;
    if (self->attackTime < pause) return;
    self->attackTime = 0.0f;
    AvatarModeFloat__PlayEvent(mode, "whoosh", ANIM_ATTACK_B, 0.0f);
}

void AvatarFloatKayakState__AttackA(AvatarFloatKayakState* self)
{
    AvatarModeFloat* mode = self->mode;
    if (HasHardSurface(mode)) return;
    if (gWorld->setup->level != LEVEL_ST1RR2) return;
    float pause = mode->tuning->MinTimeBetweenAttacks;
    if (Abs(pause) < 1e-07f) return;
    if (self->attackTime < pause) return;
    self->attackTime = 0.0f;
    AvatarModeFloat__PlayEvent(mode, "whoosh", ANIM_ATTACK_A, 0.0f);
}

// Steers with the stick: x turns the float and pushes it sideways, y pushes it forward or brakes. The avatar leans with x,
// except in Bedlam Falls and Barrel Blitz.
void AvatarFloatKayakState__Steer(AvatarFloatKayakState* self, float x, float y)
{
    int level = gWorld->setup->level;
    ts_Actor* ts = self->avatar->ts;
    if (level != LEVEL_ST1RR1 && level != LEVEL_D_KUALIFIER) {
        int animation = (S16)ts_GetCurrentScript((char*)ts, 0);
        if (Abs(x) >= 0.1f) {
            if (x > 0.0f) {
                if (animation == ANIM_FLOAT) {
                    AvatarModeFloat__PlayEvent(self->mode, 0, ANIM_LEAN_RIGHT, 0.0f);
                    animation = ANIM_LEAN_RIGHT;
                } else if (animation == ANIM_LEAN_LEFT) {
                    AvatarModeFloat__PlayEvent(self->mode, 0, ANIM_LEFT_TO_RIGHT, 0.0f);
                    animation = ANIM_LEAN_RIGHT;
                }
            } else {
                if (animation == ANIM_FLOAT) {
                    AvatarModeFloat__PlayEvent(self->mode, 0, ANIM_LEAN_LEFT, 0.0f);
                    animation = ANIM_LEAN_LEFT;
                } else if (animation == ANIM_LEAN_RIGHT) {
                    AvatarModeFloat__PlayEvent(self->mode, 0, ANIM_RIGHT_TO_LEFT, 0.0f);
                    animation = ANIM_LEAN_LEFT;
                }
            }
        } else if (animation == ANIM_LEAN_LEFT || animation == ANIM_LEAN_RIGHT) {
            AvatarModeFloat__PlayEvent(self->mode, 0, ANIM_FLOAT, 0.0f);
            animation = ANIM_FLOAT;
        }
        // The lean animations hold a pose for each stick position.
        if (animation == ANIM_LEAN_LEFT || animation == ANIM_LEAN_RIGHT)
            CActor__SetFrameFraction(self->avatar, 0, (-x * self->mode->tuning->TurnLeanScale + 1.0f) * 0.5f);
    }
    self->mode->body.torque = Vec3f(0.0f, -x * self->mode->tuning->TurningTorqueScale, 0.0f);
    float force;
    if (self->mode->body.submersion < 0.2f) force = self->mode->tuning->ControlForceOutOfWater;
    else force = self->mode->tuning->ControlForceInWater;
    AddForce(self->mode, Vec3f(x * force, 0.0f, 0.0f));
    if (y < 0.0f) {
        if (self->mode->body.submersion < 0.2f) force = self->mode->tuning->BrakeForceOutOfWater;
        else force = self->mode->tuning->BrakeForceInWater;
    } else {
        if (self->mode->body.submersion < 0.2f) force = self->mode->tuning->AccelForceOutOfWater;
        else force = self->mode->tuning->AccelForceInWater;
    }
    AddForce(self->mode, Vec3f(0.0f, 0.0f, y * -force));
}

// Speed of the paddling, 1 is normal.
void AvatarFloatKayakState__SetPaddleRate(AvatarFloatKayakState* self, float rate)
{
    AvatarSetScriptVarFloat(self->avatar, "paddleRate", rate, 0);
    S16 animation = CurrentAnimation(self->avatar);
    if (animation == ANIM_LEAN_LEFT || animation == ANIM_LEAN_RIGHT) AnimPlayer__SetRate((char*)&self->avatar->ts->players[0], rate);
}

// Pushes the float forward with juju, less when it is not fully in the water.
void AvatarFloatKayakState__JujuAccelerate(AvatarFloatKayakState* self)
{
    AvatarModeFloat* mode = self->mode;
    float share = mode->body.submersion;
    if (share > 1.0f) share = 1.0f;
    AddForce(mode, Vec3f(0.0f, 0.0f, -mode->tuning->JujuAccelStrength * share));
}
}

// Burns juju to speed the float up, as long as the avatar uses it and has enough.
void AvatarFloatKayakState::BeginStep(F32 dt)
{
    AvatarFloatState::BeginStep(dt);
    if (Abs(mode->tuning->ManaBurnRate) < 1e-07f) return;
    if (AvatarInventory__WantsPower(avatar->inventory) && AvatarInventory__PayJuju(avatar->inventory, 0, mode->tuning->ManaBurnRate)) {
        AvatarFloatKayakState__JujuAccelerate(this);
        AvatarFloatKayakState__SetPaddleRate(this, 2.0f);
        mode->body.unk_050 = 1;
        FloatEmitter__Activate(Emitter(this, EMITTER_JUJU_HOVER));
    } else {
        AvatarFloatKayakState__SetPaddleRate(this, 1.0f);
        mode->body.unk_050 = 0;
        FloatEmitter__Deactivate(Emitter(this, EMITTER_JUJU_HOVER));
        FloatEmitter__Deactivate(Emitter(this, EMITTER_JUJU_HOVER2));
    }
}

// Runs the times of jump, duck and attack, and notices when the float comes down on the water or leaves it.
void AvatarFloatKayakState::EndStep(F32 dt)
{
    push.Zero();
    float limit;
    if (jumping) limit = mode->tuning->MaxJumpPressTime;
    else limit = mode->tuning->MinTimeBetweenJumps;
    if (jumpTime < limit) {
        jumpTime += dt;
        if (jumpTime >= limit) {
            jumpTime = limit;
            if (!jumping) {
                FloatingBody* body = &mode->body;
                if (body->submersion > 0.0f) body->riding = 0;
            }
        }
    }
    if (ducking) limit = mode->tuning->MaxDuckPressTime;
    else limit = mode->tuning->MinTimeBetweenDucks;
    if (duckTime < limit) {
        duckTime += dt;
        if (duckTime >= limit) duckTime = limit;
    }
    if (attackTime < mode->tuning->MinTimeBetweenAttacks) attackTime += dt;
    mode->body.force.Zero();
    mode->body.weight = 1.0f;
    AvatarFloatState::EndStep(dt);
    FloatingBody* body = &mode->body;
    if (body->lastSubmersion == 0.0f && body->submersion != 0.0f) {
        body->riding = 0;
        RayHit hit;
        avatar->floatHit->Get(&hit);
        Vec3f vel = avatar->vel;
        if (hit.surface != 0xff) vel -= hit.color;      // the flow of the river
        float hard = mode->tuning->LandHardLimit;
        if (LenSq(vel) > hard * hard) AvatarModeFloat__PlayEvent(mode, "Float_LandedHard", ANIM_LAND, 0.0f);
        else AvatarModeFloat__PlayEvent(mode, "Float_Landed", ANIM_LAND, 0.0f);
        FloatEmitter__Activate(Emitter(this, EMITTER_WAKE));
    } else {
        body = &mode->body;
        if (body->lastSubmersion != 0.0f && body->submersion == 0.0f) {
            AvatarModeFloat__PlayEvent(mode, "Float_Catch_Air", -1, 0.0f);
            FloatEmitter__Deactivate(Emitter(this, EMITTER_WAKE));
        }
    }
}

// Pushes the float down while a jump is charged or the avatar ducks, and ends both after their longest time.
void AvatarFloatKayakState::Step(F32 dt)
{
    if (!(Abs(dt) < 1e-07f)) {
        if (jumping) {
            if (jumpTime >= mode->tuning->MaxJumpPressTime) AvatarFloatKayakState__JumpReleased(this);
            else AddImpulse(mode, Vec3f(0.0f, -mode->tuning->JumpHoldForceScale, 0.0f), dt);
        }
        if (ducking) {
            if (duckTime >= mode->tuning->MaxDuckPressTime) AvatarFloatKayakState__DuckReleased(this);
            else AddImpulse(mode, Vec3f(0.0f, -mode->tuning->DuckForceScale, 0.0f), dt);
        }
    }
    AvatarFloatState::Step(dt);
}

int AvatarFloatKayakState::AvatarState_v16(CActor* other, Contact* contact, int arg)
{
    Contact* c = contact;
    F32 distance;
    if (!TestContact(avatar, other, &c, arg, &distance) || arg) return kContactIgnored;
    Vec3f point, normal;
    U8 surfaceA, surfaceB;
    F32 back, front;
    if (!Contact__GetPlane(c, &point, &normal)) return kContactPush;
    GetSurfaces(c, &point, &normal, &surfaceA, &surfaceB);
    Contact__GetDepths(c, &point, &normal, &back, &front);
    return AvatarModeFloat__TouchSurface(mode, surfaceB, &point, &normal, back + front);
}

CollisionInterface* AvatarFloatKayakState::AvatarState_v14(CStageEntity* other) { return ShapeAgainst(avatar, other); }

// Crashes into the other entity, with the normal turned towards the avatar.
void AvatarFloatKayakState::Touch(CActor* other, Contact* contact)
{
    Vec3f point, normal;
    U8 surfaceA, surfaceB;
    if (!Contact__GetPlane(contact, &point, &normal)) return;
    GetSurfaces(contact, &point, &normal, &surfaceA, &surfaceB);
    if (other == contact->b) Crash(mode, surfaceB, &point, normal);
    else Crash(mode, surfaceA, &point, -normal);
}

// When the avatar is shut off, the float no longer looks for the river surface (unk_054), unless there is juju to hover with.
void AvatarFloatKayakState::HandleEvent(int id, void* data, CActor* sender)
{
    if (id != (EVENT_TO_AVATARS | EVENT_AVATAR_SHUT_OFF)) return;
    if (!AvatarInventory__WantsPower(avatar->inventory)) {
        mode->body.unk_054 = 1;
    } else {
        float needed = mode->tuning->ManaBurnRate;
        if (AvatarInventory__GetAmount(avatar->inventory, AVATAR_ITEM_JUJU) < needed) mode->body.unk_054 = 1;
        else FloatEmitter__Activate(Emitter(this, EMITTER_JUJU_HOVER2));
    }
}

extern "C" {
FloatEmitter* FloatEmitter__ctor(FloatEmitter* self)
{
    self->active = 0;
    self->emitter = 0;
    return self;
}

void FloatEmitter__Activate(FloatEmitter* self)
{
    if (!self->active && self->emitter) {
        self->active = 1;
        ActivateEmitter(self->emitter);
    }
}

void FloatEmitter__Deactivate(FloatEmitter* self)
{
    if (self->active && self->emitter) {
        self->active = 0;
        DeactivateEmitter(self->emitter);
    }
}

// Creates the emitter at the avatar, switched off.
void FloatEmitter__Create(FloatEmitter* self, const char* name, CAvatar* avatar)
{
    if (!self->emitter) {
        int emitter = CreateEmitter(name, &avatar->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
        self->emitter = emitter;
        if (emitter) DeactivateEmitter(emitter);
    }
}
}
