// Commands of a cutscene script, second part: reading the rest of them, running their events, and moving actors, cameras, lights and
// effects along the curves.
#include "game/functions.h"
#include "game/actor.h"
#include "game/actor_mgr.h"
#include "game/animation.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/cutscene.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/light.h"
#include "game/lodbounds.h"
#include "game/path.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/water.h"
#include "game/world.h"
#include "math/geom.h"
#include "math/quat.h"

extern "C" {
extern Vec3f kZeroVector;              // zero
extern S32 gDrawnFrame[];              // number of the frame that is drawn
extern Mtx44 gCutsceneRotation;              // result of CutsceneCommand__GetRotationMatrix
extern S32 gCutsceneRotationReady;                // set when it was used
extern Vec3f gCutsceneLightAxis;              // direction of a light that is not turned
extern S32 gCutsceneLightAxisReady;                // set when it has its value

void SetCameraEye(GeneralCamera*, const Vec3f&) asm("GeneralCamera__SetEye");
void SetCameraLook(GeneralCamera*, const Vec3f&) asm("GeneralCamera__SetLook");
void SetCameraUp(GeneralCamera*, const Vec3f&) asm("GeneralCamera__SetUp");
int PlaySoundAt(const char* name, const Vec3f* pos, int, int) asm("Sound__Play3D");
}

static inline bool IsUpdated(CutsceneCommand* c)
{
    bool updated = true;
    if (!(c->flags & kCommandFlag_Updated)) updated = false;
    return updated;
}
static inline void SetDistance(PathCamera*& camera, float v) { camera->distance = v; }
static inline void SetSpeed(PathCamera*& camera, float v) { camera->speed = v; }
static inline Scene* ScreenScene() { return (Scene*)SceneMgr__FindSceneByType(kSceneScreen); }
static inline float MaxAbs(const Vec3f& v) { return Max(Abs(v.x), Max(Abs(v.y), Abs(v.z))); }

extern "C" {

// Reads a sound command. The first .wav among its sounds becomes the stream that the cutscene starts with, see CutscenePlayer::sound.
int CutsceneCommand__ReadSound(CutsceneCommand* self)
{
    int done = 0;
    const char* start = self->script;
    do {
        CutsceneCommand__SkipToNextTime(self);
        if (self->nextTime == kNever) {
            done = 1;
        } else if (CutsceneCommand__ReadEventType(self) && self->event == kEvent_Start) {
            CutsceneCommand__ReadOptionalToken(self, kToken_SoundType);
            if (ReadToken(self, kToken_Sound) && strstr(self->stringValue, ".wav")) {
                done = 1;
                strcpy(self->player->sound, self->stringValue);
            }
        }
    } while (!done);
    self->script = start;
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a trigger.
int CutsceneCommand__ReadTrigger(CutsceneCommand* self) { return CutsceneCommand__ReadNextTime(self); }

// Reads a dummy parent.
int CutsceneCommand__ReadDummyParent(CutsceneCommand* self)
{
    self->pos.Set(0.0f, 0.0f, 0.0f);
    self->rot.Set(0.0f, 0.0f, 0.0f, 1.0f);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a fade and saves the one that is on the screen.
int CutsceneCommand__ReadFade(CutsceneCommand* self)
{
    Scene__GetOverlay(ScreenScene(), &self->oldFadeColor, (U32*)&self->oldFadeMode);
    CutsceneCommand__ReadColor(self);
    Vec4f color = self->ColorWord();    // never used
    color.w = 0.0f;
    if (ReadToken(self, kToken_FadeAlpha)) color.w = self->floatValue;
    if (ReadToken(self, kToken_Settings)) self->flags |= self->intValue;
    return CutsceneCommand__ReadNextTime(self);
}

// Reads an actor link.
int CutsceneCommand__ReadActorLink(CutsceneCommand* self) { return CutsceneCommand__ReadNextTime(self); }

// Brings a command, and its parent before it, to the time t. After an error in an event it goes on with the next one.
int CutsceneCommand__Update(CutsceneCommand* self, float t)
{
    CutsceneCommand* parent = self->parent;
    if (parent) {
        if (!IsUpdated(parent)) CutsceneCommand__Update(parent, t);
    }
    self->flags |= kCommandFlag_Updated;
    int ok;
    switch (self->type) {
    case kCommand_Actor: ok = CutsceneCommand__UpdateActor(self, t); break;
    case kCommand_Instance: ok = CutsceneCommand__UpdateObject(self, t); break;
    case kCommand_Camera: ok = CutsceneCommand__UpdateCamera(self, t); break;
    case kCommand_ParticleEmitter: ok = CutsceneCommand__UpdateParticleEmitter(self, t); break;
    case kCommand_ParticleEffect: ok = CutsceneCommand__UpdateParticleEffect(self, t); break;
    case kCommand_Light: ok = CutsceneCommand__UpdateLight(self, t); break;
    case kCommand_Distortion: ok = CutsceneCommand__UpdateDistortion(self, t); break;
    case kCommand_MotionBlur: ok = CutsceneCommand__UpdateMotionBlur(self, t); break;
    case kCommand_Sound: ok = CutsceneCommand__UpdateSound(self, t); break;
    case kCommand_Trigger: ok = CutsceneCommand__UpdateTrigger(self, t); break;
    case kCommand_DummyParent: ok = CutsceneCommand__UpdateDummyParent(self, t); break;
    case kCommand_Fade: ok = CutsceneCommand__UpdateFade(self, t); break;
    case kCommand_ActorLink: ok = CutsceneCommand__UpdateActorLink(self, t); break;
    default: return 0;
    }
    if (!ok) CutsceneCommand__SkipToNextTime(self);
    return ok;
}

// Actor: starts animations, places the actor and sets its frame from the time of the cutscene.
int CutsceneCommand__UpdateActor(CutsceneCommand* self, float t)
{
    if (!(self->flags & kCommandFlag_Started)) {
        self->flags |= kCommandFlag_Started;
        CActor* actor = self->actor;
        if (IsType(actor, kClass_Avatar)) {
            CAvatar* avatar = (CAvatar*)actor;
            Instance__SelectAnimationSlot(avatar->ts, 0);
            if (self->flags & kCommandFlag_ShowThwark) CActor__ShowBone(avatar, avatar->thwarkBone, 1);
            if (self->flags & kCommandFlag_ShowBolas) CActor__ShowBone(avatar, avatar->bolasBone, 1);
            if (self->flags & kCommandFlag_ShowDreamshaker) CActor__ShowBone(avatar, avatar->dreamshakerBone, 1);
        }
    }
    Vec3f oldPos = self->actor->pos;
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Animation: {
            if (!ReadToken(self, kToken_Animation)) return 0;
            int found = 0;
            int i;
            // The animations of the cutscene first, then those of the actor.
            for (int slot = 1; slot >= 0; slot--) {
                Instance__SelectAnimationSlot(self->actor->ts, slot);
                if (self->actor->ts->animations) {
                    for (i = 0; i < self->actor->ts->animations->count; i++) {
                        if (!strcasecmp(self->stringValue, (const char*)AnimationTable__GetById(self->actor->ts->animations, i))) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) break;
                }
            }
            if (!found) i = -1;
            if (!ReadToken(self, kToken_Loop)) return 0;
            if (i != -1) {
                int flags = 0x20;
                if (self->intValue) flags = 0x20 | kAnimKeepFrame;
                if (IsType(self->actor, kClass_Simple)) flags |= 0x400;
                CActor__StartAnimationById(self->actor, i, flags, 0, 0, 0);
                self->flags |= kCommandFlag_Animated;
                if (flags & kAnimKeepFrame) self->flags |= kCommandFlag_AnimationLoops;
                self->lastFrame = Animation__GetFrameCount(self->actor->ts->players[0].next) - 1;
                self->animationStart = self->nextTime;
                self->animationStart += self->player->animationDelay;
            }
            break;
        }
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            break;
        case kEvent_Position:
            if (!CutsceneCommand__ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!CutsceneCommand__ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
            CutsceneCommand__SetHidden(self, 0);
            break;
        case kEvent_Hide:
            CutsceneCommand__SetHidden(self, 1);
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    self->actor->ts->mtx = self->world;
    if ((self->flags & kCommandFlag_NewActor) && !self->radiusOverridden) {
        ts_Actor* ts = self->actor->ts;
        ts->UpdateBounds(MaxAbs(self->scale));
    } else {
        self->actor->ts->UpdateBounds();
    }
    self->actor->pos = self->world.Pos();
    self->actor->OnMoved();
    const Vec3f& scale = self->scale;
    if (scale.x == 0.0f || scale.y == 0.0f || scale.z == 0.0f) Instance__Hide_80275DE0(self->actor->ts);
    else if (self->flags & kCommandFlag_Shown) Instance__Show_80275DD0(self->actor->ts);
    if (IsType(self->actor, kClass_Simple)) CSimple__SetAlpha((CSimple*)self->actor, self->alpha);
    if (IsType(self->actor, kClass_Avatar)) ((CAvatar*)self->actor)->yaw = Yaw(self->actor->ts->mtx.Fwd());
    if ((self->flags & (kCommandFlag_Animated | kCommandFlag_AnimationLoops)) == kCommandFlag_Animated) {
        S16 frame = (S16)((t - self->animationStart) * 30.0f);
        if (frame < 0) frame = 0;
        if (frame > (U16)self->lastFrame) frame = self->lastFrame;
        AnimPlayer__SetFrame(&self->actor->ts->players[0], (U16)frame);
    }
    // Hair and cloth start again at rest after a jump of more than one unit.
    if (self->actor->chains) {
        Vec3f moved = self->actor->pos - oldPos;
        if (LenSq(moved) > 1.0f) BoneChainSet__ResetAll(self->actor->chains);
    }
    self->actor->ts->info->drawnFrame = gDrawnFrame[0] + 1;
    return 1;
}

// Object: the same for a model without an actor.
int CutsceneCommand__UpdateObject(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Animation: {
            if (!ReadToken(self, kToken_Animation)) return 0;
            int found = 0;
            int i = 0;
            char* name = self->stringValue;
            for (; i < self->instance->animations->count; i++) {
                const char* animation = (const char*)AnimationTable__GetById(self->instance->animations, i);
                if (!strncasecmp(name, animation, strlen(name))) {
                    found = 1;
                    break;
                }
            }
            if (!found) return 0;
            if (!ReadToken(self, kToken_Loop)) return 0;
            AnimScript__StartAnimation(self->instance, i, 0, self->intValue ? kAnimKeepFrame : 0, -1);
            break;
        }
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            break;
        case kEvent_Position:
            if (!CutsceneCommand__ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!CutsceneCommand__ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
            CutsceneCommand__SetHidden(self, 0);
            break;
        case kEvent_Hide:
            CutsceneCommand__SetHidden(self, 1);
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    self->instance->mtx = self->world;
    self->instance->UpdateBounds();
    return 1;
}

// Camera: flies along a path, or is placed by the curves and looks at the target actor if there is one.
int CutsceneCommand__UpdateCamera(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Path:
            if (!CutsceneCommand__ReadPath(self)) return 0;
            CutsceneCommand__SelectCamera(self, kCommandFlag_PathCamera);
            break;
        case kEvent_Distance:
            if (!ReadToken(self, kToken_Distance)) return 0;
            SetDistance(self->pathCamera, self->floatValue);
            break;
        case kEvent_Speed:
            if (!ReadToken(self, kToken_Speed)) return 0;
            SetSpeed(self->pathCamera, self->floatValue);
            break;
        case kEvent_Target: {
            if (!ReadToken(self, kToken_Target)) return 0;
            CActor* target = (CActor*)CActorMgr__FindSimpleByName(self->stringValue);
            self->actor = target;
            if (target) self->pathCamera->look = target->ts;
            break;
        }
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            CutsceneCommand__SelectCamera(self, kCommandFlag_GeneralCamera);
            break;
        case kEvent_Position:
            if (!CutsceneCommand__ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!CutsceneCommand__ReadRotation(self)) return 0;
            break;
        case kEvent_Lens:
            if (!ReadToken(self, kToken_FocalLength)) return 0;
            self->focalLength = self->floatValue;
            if (!ReadToken(self, kToken_VerticalAperture)) return 0;
            self->verticalAperture = self->floatValue;
            if (!ReadToken(self, kToken_HorizontalAperture)) return 0;
            self->horizontalAperture = self->floatValue;
            if (!CutsceneCommand__ReadRotationType(self)) return 0;
            if (!strcasecmp(self->player->name, "soundtest")) self->flags &= ~kCommandFlag_RotateMask;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    if (self->player->flags & CUTSCENE_CAMERA_TO_FOLLOW) {
        for (int i = 0; i < self->numTracks; i++) {
            switch (self->tracks[i].channel) {
            case kChannel_TranslateX:
            case kChannel_TranslateY:
            case kChannel_TranslateZ:
            case kChannel_RotateX:
            case kChannel_RotateY:
            case kChannel_RotateZ:
            case kChannel_RotateW:
            case kChannel_FocalLength:
                CutsceneCommand__JoinCurveToGameCamera(self, &self->tracks[i], 0);
            }
        }
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    // 13.8 is about half an inch in millimetres (12.7): the aperture seems to be in inches, the focal length in millimetres.
    float fov = atanf(self->verticalAperture * 13.8f / self->focalLength);
    fov = fov + fov;
    ScreenScene()->view.SetFov(fov * kRadToDeg);
    ScreenScene()->view.SetAspect(self->horizontalAperture / self->verticalAperture);
    if (self->flags & kCommandFlag_GeneralCamera) {
        SetCameraEye(self->generalCamera, self->world.Pos());
        CActor* target = self->actor;
        if (target) {
            SetCameraLook(self->generalCamera, target->pos);
        } else {
            SetCameraUp(self->generalCamera, self->world.Up());
            GeneralCamera__SetDir(self->generalCamera, self->world.Fwd());
        }
    }
    return 1;
}

// Particle emitter: only its place changes.
int CutsceneCommand__UpdateParticleEmitter(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            break;
        case kEvent_Position:
            if (!CutsceneCommand__ReadPosition(self)) return 0;
            if (self->flags & kCommandFlag_AtPlayer) self->pos += gWorld->GetPlayer(0)->CActor::pos;
            break;
        case kEvent_Rotation:
            if (!CutsceneCommand__ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
            CutsceneCommand__SetHidden(self, 0);
            break;
        case kEvent_Hide:
            CutsceneCommand__SetHidden(self, 1);
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    return 1;
}

// Particle effect: one of the three splashes or an effect by its name.
int CutsceneCommand__UpdateParticleEffect(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Position:
            if (!CutsceneCommand__ReadPosition(self)) return 0;
            if (self->flags & kCommandFlag_AtPlayer) self->pos += gWorld->GetPlayer(0)->CActor::pos;
            break;
        case kEvent_PlayerPosition:
            self->pos = gWorld->GetPlayer(0)->CActor::pos;
            break;
        case kEvent_Rotation:
            if (!CutsceneCommand__ReadRotation(self)) return 0;
            break;
        case kEvent_Start: {
            if (!ReadToken(self, kToken_Effect)) return 0;
            char* name = self->stringValue;
            if (!strcasecmp(name, "SplashBig"))
                SplashSpawner__Spawn(gWorld->splashes, 0, &self->pos);
            else if (!strcasecmp(name, "SplashMedium"))
                SplashSpawner__Spawn(gWorld->splashes, 1, &self->pos);
            else if (!strcasecmp(name, "SplashSmall"))
                SplashSpawner__Spawn(gWorld->splashes, 2, &self->pos);
            else
                ParticleEffect__Spawn(name, &self->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            break;
        }
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    return 1;
}

// Light: the first ambient and the first directional light of a cutscene replace those of the level.
int CutsceneCommand__UpdateLight(CutsceneCommand* self, float t)
{
    if (!(self->flags & kCommandFlag_Started)) {
        self->flags |= kCommandFlag_Started;
        if (gLightMgr.IsActive()) gLightMgr.enabled = 0;
        if ((self->flags & kCommandFlag_AmbientLight) && !(self->player->flags & CUTSCENE_AMBIENT_CHANGED)) {
            SceneLights__SaveAmbientColor();
            self->player->flags |= CUTSCENE_AMBIENT_CHANGED;
            SceneLights__SetAmbientColor(&self->color);
        }
        if ((self->flags & kCommandFlag_DirectionalLight) && !(self->player->flags & CUTSCENE_LIGHTS_REPLACED)) {
            SceneLights__SuspendDirectionalLights();
            self->player->flags |= CUTSCENE_LIGHTS_REPLACED;
        }
        switch (self->flags & kCommandFlag_LightMask) {
        case kCommandFlag_AmbientLight:
            SceneLights__SetAmbientColor(&self->color);
            break;
        case kCommandFlag_DirectionalLight: {
            CutsceneCommand__UpdateLightDirection(self);
            HwLight light;
            light.pos = self->pos;
            light.color = self->color;
            light.flags = kHwLight_On | kHwLight_Directional;
            self->handle = SceneLights__AddLight(&light);
            break;
        }
        case kCommandFlag_PointLight: {
            HwLight light;
            light.pos = self->pos;
            light.color = self->color;
            light.flags = kHwLight_On | kHwLight_Point;
            self->handle = SceneLights__AddLight(&light);
            break;
        }
        }
    }
    Vec3f oldPos = self->pos;
    Quat oldRot = self->rot;
    Vec3f oldColor = self->color;
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Position:
            if (!CutsceneCommand__ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!CutsceneCommand__ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
        case kEvent_Hide:
            break;
        case kEvent_Color:
            if (!CutsceneCommand__ReadColor(self)) return 0;
            break;
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    bool moved = memcmp(&self->pos, &oldPos, sizeof(oldPos)) != 0;
    bool changed = moved;
    changed |= memcmp(&self->rot, &oldRot, sizeof(oldRot)) != 0;
    changed |= memcmp(&self->color, &oldColor, sizeof(oldColor)) != 0;
    if (changed) {
        switch (self->flags & kCommandFlag_LightMask) {
        case kCommandFlag_AmbientLight:
            SceneLights__SetAmbientColor(&self->color);
            break;
        case kCommandFlag_DirectionalLight:
            CutsceneCommand__UpdateLightDirection(self);
            SceneLights__SetLightPos(self->handle, &self->pos);
            SceneLights__SetLightColor(self->handle, &self->color);
            break;
        case kCommandFlag_PointLight:
            SceneLights__SetLightPos(self->handle, &self->pos);
            SceneLights__SetLightColor(self->handle, &self->color);
            break;
        }
    }
    return 1;
}

// Distortion of the screen: scale.x is the amplitude of both waves, scale.y goes to ScreenRipples__SetOpacity.
int CutsceneCommand__UpdateDistortion(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Scale:
            if (!CutsceneCommand__ReadScale(self)) return 0;
            break;
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    WaterSignal* wave = self->waves[0];
    wave->amp = self->scale.x;
    float amplitude = self->scale.x;
    self->waves[1]->amp = amplitude;
    ScreenRipples__SetOpacity(self->scale.y);
    return 1;
}

// Motion blur: the display reads its strength from scale.x.
int CutsceneCommand__UpdateMotionBlur(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Scale:
            if (!CutsceneCommand__ReadScale(self)) return 0;
            break;
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    return 1;
}

// Sound: sound_type 1 plays it without a place. A .wav is left out here, see CutsceneCommand__ReadSound.
int CutsceneCommand__UpdateSound(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Position:
            if (!CutsceneCommand__ReadPosition(self)) return 0;
            break;
        case kEvent_PlayerPosition:
            self->pos = gWorld->GetPlayer(0)->CActor::pos;
            break;
        case kEvent_Start: {
            int flat = 0;
            if (CutsceneCommand__ReadOptionalToken(self, kToken_SoundType)) flat = self->intValue == 1;
            if (!ReadToken(self, kToken_Sound)) return 0;
            char* name = self->stringValue;
            if (!strstr(name, ".wav")) {
                if (flat) Sfx__Play2DDefault(name, 0);
                else PlaySoundAt(name, &self->pos, 0, 0);
            }
            break;
        }
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    return 1;
}

// Trigger: sends an event to all actors, to the level script or to one actor, whose AI script it wakes up.
int CutsceneCommand__UpdateTrigger(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Start: {
            if (!ReadToken(self, kToken_TriggerEvent)) return 0;
            int event;
            if (!strcasecmp(self->stringValue, "go")) event = EVENT_TO_ACTORS | EVENT_GO;
            else if (!strcasecmp(self->stringValue, "stop")) event = EVENT_TO_ACTORS | EVENT_STOP;
            else if (!strcasecmp(self->stringValue, "explode")) event = EVENT_TO_ACTORS | EVENT_EXPLODE;
            else if (!strcasecmp(self->stringValue, "credits")) event = EVENT_TO_LEVEL | EVENT_CREDITS;
            else if (!strcasecmp(self->stringValue, "levelgo")) event = EVENT_TO_LEVEL | EVENT_LEVEL_GO;
            else if (!strcasecmp(self->stringValue, "levelstop")) event = EVENT_TO_LEVEL | EVENT_LEVEL_STOP;
            else return 0;
            if (!ReadToken(self, kToken_Name)) return 0;
            if (!strcasecmp(self->stringValue, "all")) {
                CEventDispatcher__Send(&gEvents, event, 0, 0, 0);
            } else if (event == (EVENT_TO_LEVEL | EVENT_LEVEL_GO) || event == (EVENT_TO_LEVEL | EVENT_LEVEL_STOP)) {
                CEventDispatcher__Send(&gEvents, event, 0, 0, 0);
            } else if (!strcasecmp(self->stringValue, "level")) {
                event &= 0xFFFF;
                CEventDispatcher__Send(&gEvents, event | EVENT_TO_LEVEL, 0, 0, 0);
            } else {
                CActor* actor = (CActor*)CActorMgr__FindSimpleByName(self->stringValue);
                if (!actor) return 0;
                ts_Actor* ts = actor->ts;
                ts_Thread* ai = ts->threads[TS_THREAD_AI];
                if (ai && (ai->flags & TS_PAUSED)) Instance__SetScriptPaused(ts, 0, -1);
                CEventDispatcher__SendTo(&gEvents, event, 0, 0, actor);
            }
            break;
        }
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    return 1;
}

// Dummy parent: only its matrix is used, by other commands.
int CutsceneCommand__UpdateDummyParent(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            break;
        case kEvent_Position:
            if (!CutsceneCommand__ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!CutsceneCommand__ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
            CutsceneCommand__SetHidden(self, 0);
            break;
        case kEvent_Hide:
            CutsceneCommand__SetHidden(self, 1);
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    return 1;
}

// Fade: covers the screen with the colour, as far as alpha says.
int CutsceneCommand__UpdateFade(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Curve:
            if (!CutsceneCommand__ReadCurve(self)) return 0;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    Vec4f color = self->ColorWord();
    color.w = self->alpha;
    Scene__SetFadeColor(ScreenScene(), color, self->flags);
    return 1;
}

// Actor link: ties the actor of one command to a bone of the actor of another. Showing the link command makes the tie.
int CutsceneCommand__UpdateActorLink(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!CutsceneCommand__ReadEventType(self)) return 0;
        switch (self->event) {
        case kEvent_Show:
            CutsceneCommand__SetHidden(self, 0);
            break;
        case kEvent_Hide:
            CutsceneCommand__SetHidden(self, 1);
            break;
        case kEvent_Link: {
            if (!ReadToken(self, kToken_Name)) return 0;
            char* name = self->stringValue;
            self->linkChild = CutscenePlayer__FindActorCommand(self->player, name);
            if (!self->linkChild) return 0;
            if (!ReadToken(self, kToken_Name)) return 0;
            self->linkParent = CutscenePlayer__FindActorCommand(self->player, name);
            if (!self->linkParent) {
                self->linkChild = 0;
                return 0;
            }
            if (!ReadToken(self, kToken_Name)) return 0;
            self->linkBone = CActor__GetBoneIdByName(self->linkParent->actor, name);
            if (self->linkBone == 0xFF) {
                self->linkChild = 0;
                return 0;
            }
            if (!ReadToken(self, kToken_X)) return 0;
            self->linkOffset.x = self->floatValue;
            Vec3f* offset = &self->linkOffset;
            if (!ReadToken(self, kToken_Y)) return 0;
            offset->y = self->floatValue;
            if (!ReadToken(self, kToken_Z)) return 0;
            offset->z = self->floatValue;
            break;
        }
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    return 1;
}

// Called for an event that the command does not know; empty in this version of the game.
void CutsceneCommand__UnknownEvent(CutsceneCommand* self) {}

// Reads the next token, which has to be a, b or c; everything is accepted when a is kToken_Any. The text with the tokens that were
// expected is not shown in this version of the game.
int CutsceneCommand__ExpectToken(CutsceneCommand* self, int a, int b, int c)
{
    if (!CutsceneCommand__NextToken(self, 0)) return 0;
    int token = self->token;
    if (token == a || token == b || token == c) return 1;
    if (a == kToken_Any) return 1;
    const char* nameA = CutsceneCommand__GetTokenName(self, a);
    const char* nameB = CutsceneCommand__GetTokenName(self, b);
    const char* nameC = CutsceneCommand__GetTokenName(self, c);
    char text[100];
    strcpy(text, "");
    if (nameA) {
        strcat(text, " \"");
        strcat(text, nameA);
        strcat(text, "\"");
    }
    if (nameB) {
        strcat(text, " \"");
        strcat(text, nameB);
        strcat(text, "\"");
    }
    if (nameC) {
        strcat(text, " \"");
        strcat(text, nameC);
        strcat(text, "\"");
    }
    return 0;
}

// Reads the next token if it is the given one; otherwise it stays the next one and the result is 0.
int CutsceneCommand__ReadOptionalToken(CutsceneCommand* self, int token)
{
    const char* start = self->script;
    if (!CutsceneCommand__ExpectToken(self, kToken_Any, kToken_Any, kToken_Any)) return 0;
    if (self->token == token) return 1;
    self->script = start;
    return 0;
}

// Reads the time of the next event.
int CutsceneCommand__ReadNextTime(CutsceneCommand* self)
{
    if (!CutsceneCommand__ExpectToken(self, kToken_Time, kToken_End, kToken_Any)) return 0;
    float time;
    switch (self->token) {
    case kToken_Time:
        time = self->floatValue;
        break;
    case kToken_End:
        time = kNever;
        break;
    default:
        return 0;
    }
    self->nextTime = time;
    return 1;
}

// Skips the rest of an event and reads the time of the next one.
void CutsceneCommand__SkipToNextTime(CutsceneCommand* self)
{
    const char* start;
    for (;;) {
        start = self->script;
        if (!CutsceneCommand__NextToken(self, 1)) {
            self->nextTime = kNever;
            return;
        }
        if (self->token == kToken_Time) break;
        if (self->token == kToken_End) break;
    }
    self->script = start;
    CutsceneCommand__ReadNextTime(self);
}

// Reads the order of the rotations.
int CutsceneCommand__ReadRotationType(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_RotationType)) return 0;
    self->flags &= ~kCommandFlag_RotateMask;
    switch (self->intValue) {
    case 0:
        break;
    case 1:
        self->flags |= kCommandFlag_RotateXZY;
        break;
    case 2:
        self->flags |= kCommandFlag_RotateQuat;
        break;
    case 3:
        self->flags |= kCommandFlag_RotateZXY;
        break;
    }
    return 1;
}

// Sets the rotation from angles in radians, in the form that the flags ask for.
void CutsceneCommand__SetRotation(CutsceneCommand* self, const Vec3f* angles)
{
    if (self->flags & kCommandFlag_RotateQuat) {
        Quat__FromEulerDegrees(&self->rot, angles->x * kRadToDeg, angles->y * kRadToDeg, angles->z * kRadToDeg);
    } else {
        self->rot.SetCopy(angles->x, angles->y, angles->z, 1.0f);
    }
}

// Matrix of the rotation. It is valid until the next call.
Mtx44* CutsceneCommand__GetRotationMatrix(CutsceneCommand* self)
{
    if (!gCutsceneRotationReady) gCutsceneRotationReady = 1;
    switch (self->flags & kCommandFlag_RotateMask) {
    case 0: {
        Quat& angles = self->rot;
        gCutsceneRotation.SetRotX(angles.x);
        gCutsceneRotation.RotateY(angles.y);
        gCutsceneRotation.RotateZ(angles.z);
        break;
    }
    case kCommandFlag_RotateXZY: {
        Quat& angles = self->rot;
        gCutsceneRotation.SetRotX(angles.x);
        gCutsceneRotation.RotateZ(angles.z);
        gCutsceneRotation.RotateY(angles.y);
        break;
    }
    case kCommandFlag_RotateZXY: {
        Quat& angles = self->rot;
        gCutsceneRotation.SetRotZ(angles.z);
        gCutsceneRotation.RotateX(angles.x);
        gCutsceneRotation.RotateY(angles.y);
        break;
    }
    case kCommandFlag_RotateQuat:
        Quat__ToMatrix(&self->rot, &gCutsceneRotation);
        break;
    }
    return &gCutsceneRotation;
}

static inline int Contains(ActorListNode* node, CActor* actor)
{
    if (node) do {
        if (actor == node->actor) return 1;
        node = node->next;
    } while (node);
    return 0;
}

// Reads a token that switches something on.
#define READ_SWITCH(token) (CutsceneCommand__ReadOptionalToken(self, token) && self->intValue)

// Finds the actor named by the last token, or makes it, and prepares it for the cutscene. "tak" is the player.
CActor* CutsceneCommand__AcquireActor(CutsceneCommand* self)
{
    char name[32];
    char type[100];
    char model[100];
    CActor* actor;
    strncpy(name, self->stringValue, sizeof(name));
    name[31] = 0;
    if (!strcasecmp(name, "tak")) {
        CAvatar* tak = gWorld->GetPlayer(0);
        ((AvatarIdleMode*)tak->modes[AVATAR_MODE_1])->active = 1;
        actor = tak;
        if (READ_SWITCH(kToken_RestoreToStartPos)) self->flags |= kCommandFlag_RestoreStartPos;
        if (READ_SWITCH(kToken_ShowThwark)) self->flags |= kCommandFlag_ShowThwark;
        if (READ_SWITCH(kToken_ShowBolas)) self->flags |= kCommandFlag_ShowBolas;
        if (READ_SWITCH(kToken_ShowDreamshaker)) self->flags |= kCommandFlag_ShowDreamshaker;
    } else {
        if (!ReadToken(self, kToken_New)) return 0;
        if (self->intValue == 1) {
            if (!ReadToken(self, kToken_EnvName)) return 0;
            strcpy(type, self->stringValue);
            if (!ReadToken(self, kToken_ModelName)) return 0;
            strcpy(model, self->stringValue);
            char path[100] = "";
            if (CutsceneCommand__ReadOptionalToken(self, kToken_AlternateLoadPath)) strcpy(path, self->stringValue);
            actor = Simple__CreateFromType(type, model, path, "", kZeroVector, 0.0f, -1);
            if (actor) {
                strcpy(actor->ts->info->name, name);
                actor->Hide(1);
                if (actor->ts->skeleton != 0 && strcasecmp(type, "simple")) {
                    char motion[200];
                    sprintf(motion, "Environ\\%s\\%s.mdb", type, type);
                    CActor__LoadMotion(actor, motion, "", 0xFFFF, 0, 0xFFFF);
                }
                ts_Actor* ts = actor->ts;
                if (ts->model->flags & 0x100) ts->lightMask |= 7;
            }
            if (READ_SWITCH(kToken_Shadow)) {
                ReadToken(self, kToken_Radius);
                if (actor) {
                    float radius = self->floatValue;
                    CSimple__AddShadow((CSimple*)actor, radius, radius);
                }
                ReadToken(self, kToken_Alpha);
                if (actor) {
                    CSimple__SetShadowAlpha((CSimple*)actor, self->floatValue);
                    CSimple__HideShadow((CSimple*)actor, 1);
                }
            }
            if (CutsceneCommand__ReadOptionalToken(self, kToken_AlphaSort) && actor && self->intValue) actor->ts->flags |= 8;
            if (CutsceneCommand__ReadOptionalToken(self, kToken_NoReceiveShadows) && actor && self->intValue) actor->ts->state |= 0x80;
            self->flags |= kCommandFlag_NewActor;
        } else {
            actor = (CActor*)CActorMgr__FindSimpleByName(name);
            if (READ_SWITCH(kToken_RestoreToBasePose)) self->flags |= kCommandFlag_RestoreBasePose;
            if (READ_SWITCH(kToken_RestoreToStartPos)) self->flags |= kCommandFlag_RestoreStartPos;
        }
        if (CutsceneCommand__ReadOptionalToken(self, kToken_AdditiveRender) && actor && self->intValue) Instance__SetHolographic(actor->ts, 1);
        if (CutsceneCommand__ReadOptionalToken(self, kToken_OverrideBoundingRadius)) {
            if (!actor) return 0;
            float radius = self->floatValue;
            if (radius != 0.0f) {
                ((CSimple*)actor)->boundingRadius = radius;
                CSimple__UpdateInstanceBounds((CSimple*)actor);
                self->radiusOverridden = 1;
            }
        }
    }
    if (!actor) return 0;
    CEventDispatcher__SendTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_CUTSCENE_BEGIN, 0, 0, actor);
    Instance__SetScriptPaused(actor->ts, 1, -1);
    if ((self->player->flags ^ CUTSCENE_AT_PLAYER) & CUTSCENE_AT_PLAYER) {
        int found = Contains(gActorMgr->protagonists.head, actor);
        if (found) {
            self->flags |= kCommandFlag_WasProtagonist;
            CProtagonist__DisableCollision((CProtagonist*)actor);
        }
    }
    if (IsType(actor, kClass_Simple)) {
        CSimple* simple = (CSimple*)actor;
        if (simple->envActive) self->flags |= kCommandFlag_WasEnvActive;
        simple->envActive = 1;
        simple->envActiveLocked = 1;
        CSimple__UpdateCollisionMask(simple);
        if (IsType(simple, kClass_Floater)) {
            if (simple->IsStationary()) self->flags |= kCommandFlag_WasStationary;
            CFloater__SetStationary((CFloater*)simple, 1);
        }
    }
    self->oldLightSource = actor->light.source;
    if (self->player->flags & CUTSCENE_NO_ACTOR_LIGHT) {
        CActor__SetLightSource(actor, 0);
    } else {
        actor->light.baseAmbient = SceneLights__GetAmbientColor();
        CActor__SetLightSource(actor, 1);
    }
    return actor;
}

// &gCameraMgr[player] adds the address up in another order.
static inline void SetCameraMode(int player, int type)
{
    int mgr = player * sizeof(CCameraMgr);
    mgr += (int)gCameraMgr;
    ((CCameraMgr*)mgr)->SetMode(type);
}

// Makes one of the two cameras of a cutscene the current one: kCommandFlag_PathCamera or kCommandFlag_GeneralCamera.
void CutsceneCommand__SelectCamera(CutsceneCommand* self, int camera)
{
    switch (camera) {
    case kCommandFlag_GeneralCamera:
        SetCameraMode(self->player->view, kGeneralCam);
        break;
    case kCommandFlag_PathCamera:
        SetCameraMode(self->player->view, kPathCam);
        break;
    }
    self->flags = (self->flags & ~kCommandFlag_CameraMask) | camera;
}

static inline Quat& Rot(CutsceneCommand* c) { return c->rot; }

// Reads the curves at the time t. An actor that is linked to another one then takes the place of the bone.
void CutsceneCommand__EvaluateTracks(CutsceneCommand* self, float t)
{
    for (int i = 0; i < self->numTracks; i++) {
        CutsceneTrack* track = &self->tracks[i];
        float v = KeyCurveReader__Evaluate(&track->reader, kCutsceneChannelNames[track->channel], t);
        switch (self->tracks[i].channel) {
        case kChannel_TranslateX: self->pos.x = v; break;
        case kChannel_TranslateY: SetY(self->pos, v); break;
        case kChannel_TranslateZ: SetZ(self->pos, v); break;
        case kChannel_RotateX: Rot(self).x = v; break;
        case kChannel_RotateY: Rot(self).y = v; break;
        case kChannel_RotateZ: Rot(self).z = v; break;
        case kChannel_RotateW: Rot(self).w = v; break;
        case kChannel_ScaleX: self->scale.x = v; break;
        case kChannel_ScaleY: SetY(self->scale, v); break;
        case kChannel_ScaleZ: SetZ(self->scale, v); break;
        case kChannel_Opacity: self->alpha = Min(Max(v, 0.0f), 1.0f); break;
        case kChannel_FocalLength: self->focalLength = v; break;
        case kChannel_VerticalAperture: self->verticalAperture = v; break;
        case kChannel_HorizontalAperture: self->horizontalAperture = v; break;
        case kChannel_ColorRed: self->color.x = v; break;
        case kChannel_ColorGreen: self->color.y = v; break;
        case kChannel_ColorBlue: self->color.z = v; break;
        }
    }
    if (self->type == kCommand_Actor && self->linkParent) {
        Mtx44 bone;
        CActor__GetBoneModelMatrix(self->linkParent->actor, self->linkBone, &bone);
        Vec3f pos = bone.Transform(self->linkOffset);
        self->pos = self->linkParent->actor->ts->mtx.Transform(pos);
    }
}

// Builds the world matrix: scale, rotation and position, then the parent, then the matrix of the whole cutscene.
void CutsceneCommand__UpdateMatrix(CutsceneCommand* self)
{
    self->world = *CutsceneCommand__GetRotationMatrix(self);
    self->world.SetPos(self->pos);
    self->world.PreScale(self->scale);
    if (self->parent) self->world.Mul(self->world, self->parent->world);
    self->world.Mul(self->world, self->player->base);
}

static inline Vec3f SetRotated(Vec3f& out, const Vec3f& v, const Mtx44& m)
{
    out.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
            v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
            v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]);
    return out;
}

// Direction of a directional light from its rotation.
void CutsceneCommand__UpdateLightDirection(CutsceneCommand* self)
{
    CutsceneCommand__UpdateMatrix(self);
    if (!gCutsceneLightAxisReady) {
        gCutsceneLightAxis.Set(0.0f, 0.0f, -1.0f);
        gCutsceneLightAxisReady = 1;
    }
    SetRotated(self->pos, gCutsceneLightAxis, self->world);
}

// Links an actor command to a bone of the actor of another command; parent 0 ends the link.
void CutsceneCommand__LinkToBone(CutsceneCommand* self, CutsceneCommand* parent, U8 bone, const Vec3f* offset)
{
    self->linkParent = parent;
    self->linkBone = bone;
    self->linkOffset = *offset;
}

// Reads the path of the camera; 0 when there is no such path.
int CutsceneCommand__ReadPath(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_Path)) return 0;
    int found = 0;
    if (self->type == kCommand_Camera) found = PathCamera__SetPath(self->pathCamera, self->stringValue);
    if (!found) return 0;
    return 1;
}

}

#undef READ_SWITCH
