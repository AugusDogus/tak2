// The roam state in which the avatar looks through a telescope: first person camera, turned and zoomed with the sticks.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/menu.h"
#include "game/model.h"
#include "game/world.h"
#include "math/geom.h"

extern "C" {
extern Vec3f kUpVector;                              // up vector of the camera

GeneralCamera* FindGeneralCamera(CameraStack* stack, int type) asm("CameraStack__Find");
void SetCameraEye(GeneralCamera* camera, const Vec3f& eye) asm("GeneralCamera__SetEye");
void SetCameraUp(GeneralCamera* camera, const Vec3f& up) asm("GeneralCamera__SetUp");
const Vec3f& GetCameraEye(GeneralCamera* camera) asm("GeneralCamera__GetEye");
const Vec3f& GetCameraUp(GeneralCamera* camera) asm("GeneralCamera__GetUp");
CWorld* GetWorld() asm("CWorld__GetInstance");
float SetFieldOfView(CWorld* world, float degrees) asm("CWorld__SetFieldOfView");     // returns the previous one
Instance* FindInstance(LoadContext* files, const char* name, const char* kind, int searchActors) asm("LoadContext__FindInstanceByName");
CActor* FindSimple(const char* name) asm("CActorMgr__FindSimpleByName");
}

static U32 white = 0xFFFFFFFF;

// Rows, by the keys of the default mapping, and a column of AvatarInputMap::handlers.
enum { INPUT_B = 0, INPUT_A = 4, INPUT_X = 5 };
enum { INPUT_PRESSED = 0 };

// B, A and X leave the telescope, the stick turns it.
static inline void BindInputs(AvatarInputMap& inputs, Functor* leave, StickFunctor* turn)
{
    inputs.handlers[INPUT_B][INPUT_PRESSED] = leave;
    inputs.handlers[INPUT_A][INPUT_PRESSED] = leave;
    inputs.handlers[INPUT_X][INPUT_PRESSED] = leave;
    inputs.stick = turn;
}

AvatarRoamTelescope::AvatarRoamTelescope(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      on_110(this, &AvatarRoamTelescope::On_80004BDC),
      on_120(this, &AvatarRoamTelescope::On_80004C00)
{
    BindInputs(inputs, &on_110, &on_120);
}

AvatarRoamTelescope::~AvatarRoamTelescope() {}

static inline float Pitch(const Vec3f& v) { float y = v.y; return Atan2(y, LenXZ(v)); }

// Name of the instance or actor at which a telescope looks first.
static inline const char* LinkedInstance(CActor* telescope) { return ((CDevice*)telescope)->linkedInstance; }

// Puts the camera on the telescope and aims it at the instance or actor that the telescope names, or else along the
// view of the player. Four mirrored quads, one for each quarter of the screen, make up the overlay.
void AvatarRoamTelescope::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    telescope = avatar->usedDevice;
    HintTable__Show(&gGame->hints, 0, 0.0f, 0);

    avatar->camera->SetMode(kGeneralCam);
    GeneralCamera* camera = FindGeneralCamera(&avatar->camera->stack, kGeneralCam);
    savedUp = GetCameraUp(camera);
    static Vec3f eyeOffset(0.0f, 2.0f, 0.0f);
    SetCameraEye(camera, telescope->pos + eyeOffset);
    SetCameraUp(camera, kUpVector);

    Instance* lookAt = 0;
    if (strlen(LinkedInstance(telescope)))
        lookAt = FindInstance(&gDataPath, LinkedInstance(telescope), 0, 0);
    if (!lookAt) {
        CActor* actor = FindSimple(LinkedInstance(telescope));
        if (actor) lookAt = actor->ts;
    }
    if (lookAt) {
        direction = lookAt->mtx.Pos() - GetCameraEye(camera);
    } else {
        CCameraMgr* view = avatar->camera;
        float heading = Atan2(-view->rot.m[6], -view->rot.m[8]);
        direction.Set(sinf(heading), 0.0f, cosf(heading));
    }
    GeneralCamera__SetDir(camera, direction);
    zoom = 25.0f;
    savedFov = SetFieldOfView(GetWorld(), zoom);
    restYaw = Yaw(direction);
    restPitch = Pitch(direction);
    yaw = restYaw;
    pitch = restPitch;
    EffectHandle__SelectTextureSet((int)gWorld->hud->hudTextures);

    static Vec3f overlayCorners[4][4] = {
        { Vec3f(0.0f, 0.0f, 0.0f), Vec3f(0.5f, 0.0f, 0.0f), Vec3f(0.5f, 0.5f, 0.0f), Vec3f(0.0f, 0.5f, 0.0f) },
        { Vec3f(1.0f, 0.0f, 0.0f), Vec3f(0.5f, 0.0f, 0.0f), Vec3f(0.5f, 0.5f, 0.0f), Vec3f(1.0f, 0.5f, 0.0f) },
        { Vec3f(1.0f, 1.0f, 0.0f), Vec3f(0.5f, 1.0f, 0.0f), Vec3f(0.5f, 0.5f, 0.0f), Vec3f(1.0f, 0.5f, 0.0f) },
        { Vec3f(0.0f, 1.0f, 0.0f), Vec3f(0.5f, 1.0f, 0.0f), Vec3f(0.5f, 0.5f, 0.0f), Vec3f(0.0f, 0.5f, 0.0f) },
    };
    static Vec2f overlayUv[4] = { Vec2f(-0.35f, 0.0f), Vec2f(1.0f, 0.0f), Vec2f(1.0f, 1.0f), Vec2f(-0.35f, 1.0f) };
    int texture = Sprite__GetTextureIndex(0x13);
    for (int i = 0; i < 4; i++)
        overlay[i] = EffectHandle__Create(texture, 0, 0xFFFE, 0x20, overlayCorners[i], overlayUv, (Color*)&white, -1);
}

void AvatarRoamTelescope::End()
{
    SetCameraUp(FindGeneralCamera(&avatar->camera->stack, kGeneralCam), savedUp);
    SetFieldOfView(GetWorld(), savedFov);
    avatar->camera->SetMode(kFollowCam);
    FollowCamera__Reset(&gWorld->followCameras[avatar->playerIndex]);
    for (int i = 0; i < 4; i++) {
        if (overlay[i]) EffectHandle__Release((int)overlay[i]);
        overlay[i] = 0;
    }
}

// Offset of an angle from the rest angle.
static inline float OffsetFrom(float rest, float angle) { return WrapPi(angle - rest); }
// The rest angle plus an offset of at most 45 degrees to either side.
static inline float LimitedAngle(float rest, float offset)
{
    float limited = Max(offset, Rad(-45.0f));
    limited = Min(limited, Rad(45.0f));
    return WrapPi(rest + limited);
}

extern "C" {
// Button handler: back to the standard state.
void AvatarRoamTelescope__OnLeave(AvatarRoamTelescope* self) { AvatarModeRoam__StartStandard(self->mode); }

// Stick handler: turns the view up to 45 degrees away from the rest direction, 5 to 30 degrees per second depending on
// the zoom. The other stick changes the zoom, a field of view of 5 to 40 degrees.
void AvatarRoamTelescope__OnStick(AvatarRoamTelescope* self, float x, float y)
{
    float zoomX, zoomY;
    AvatarInput__GetCStick(self->avatar->input, &zoomX, &zoomY);
    zoomX = 0.0f;
    if (Avatar__AreInputAxesNearZero(x, y) && Avatar__AreInputAxesNearZero(zoomX, zoomY)) return;

    float slowest = Rad(5.0f);
    float speed = (Rad(30.0f) - slowest) * (self->zoom - 5.0f) * (1.0f / 35.0f) + slowest;
    self->yaw += speed * -x * gTime.dt;
    self->pitch += speed * -y * gTime.dt;
    self->yaw = LimitedAngle(self->restYaw, OffsetFrom(self->restYaw, self->yaw));
    self->pitch = LimitedAngle(self->restPitch, OffsetFrom(self->restPitch, self->pitch));

    Vec3f direction;
    direction.Set(sinf(self->yaw), sinf(self->pitch), cosf(self->yaw));
    GeneralCamera__SetDir(FindGeneralCamera(&self->avatar->camera->stack, kGeneralCam), direction);

    self->zoom -= zoomY;
    self->zoom = Max(self->zoom, 5.0f);
    self->zoom = Min(self->zoom, 40.0f);
    SetFieldOfView(GetWorld(), self->zoom);
}
}
