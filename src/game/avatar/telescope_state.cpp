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
extern Vec3f lbl_803D6148;                              // up vector of the camera
extern S32 lbl_80404CE0;                                // white

// Static locals of Begin with their guards.
extern Vec3f eyeOffset asm("lbl_803BE9AC");
extern S32 eyeOffsetIsSet asm("lbl_80405B44");
extern Vec3f overlayCorners[4][4] asm("lbl_803BE9B8");
extern S32 overlayCornersAreSet asm("lbl_80405B48");
extern Vec2f overlayUv[4] asm("lbl_803BEA78");
extern S32 overlayUvIsSet asm("lbl_80405B4C");

GeneralCamera* FindGeneralCamera(CameraStack* stack, int type) asm("CameraList__Find");
void SetCameraEye(GeneralCamera* camera, const Vec3f& eye) asm("GeneralCamera__SetEye");
void SetCameraUp(GeneralCamera* camera, const Vec3f& up) asm("GeneralCamera__SetUp");
const Vec3f& GetCameraEye(GeneralCamera* camera) asm("GeneralCamera__GetEye");
const Vec3f& GetCameraUp(GeneralCamera* camera) asm("GeneralCamera__GetUp");
CWorld* GetWorld() asm("CWorld__GetInstance");
float SetFieldOfView(CWorld* world, float degrees) asm("CWorld__SetFieldOfView");     // returns the previous one
Instance* FindInstance(LoadContext* files, const char* name, const char* kind, int searchActors) asm("LoadContext__FindInstanceByName");
CActor* FindSimple(const char* name) asm("CActorMgr__FindSimpleByName");
}

extern template struct FunctorA<AvatarRoam_345088>;
extern template struct FunctorB<AvatarRoam_345088>;

// Rows, by the keys of the default mapping, and a column of AvatarInputMap::handlers.
enum { INPUT_B = 0, INPUT_A = 4, INPUT_X = 5 };
enum { INPUT_PRESSED = 0 };

// B, A and X leave the telescope, the stick turns it.
static inline void BindInputs(AvatarInputMap& inputs, Functor* leave, Functor* turn)
{
    inputs.handlers[INPUT_B][INPUT_PRESSED] = leave;
    inputs.handlers[INPUT_A][INPUT_PRESSED] = leave;
    inputs.handlers[INPUT_X][INPUT_PRESSED] = leave;
    inputs.stick = turn;
}

AvatarRoam_345088::AvatarRoam_345088(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      on_110(this, &AvatarRoam_345088::On_80004BDC),
      on_120(this, &AvatarRoam_345088::On_80004C00)
{
    BindInputs(inputs, &on_110, &on_120);
}

AvatarRoam_345088::~AvatarRoam_345088() {}

static inline float Pitch(const Vec3f& v) { float y = v.y; return Atan2(y, LenXZ(v)); }

// Name of the instance or actor at which a telescope looks first.
static inline const char* LinkedInstance(CActor* telescope) { return ((CDevice*)telescope)->linkedInstance; }

// Sets the four corners of a quad and returns the first corner of the next one.
static inline Vec3f* SetQuad(Vec3f* corner, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3)
{
    corner->Set(x0, y0, 0.0f);
    (++corner)->Set(x1, y1, 0.0f);
    (++corner)->Set(x2, y2, 0.0f);
    (++corner)->Set(x3, y3, 0.0f);
    return ++corner;
}

// Puts the camera on the telescope and aims it at the instance or actor that the telescope names, or else along the
// view of the player. Four mirrored quads, one for each quarter of the screen, make up the overlay.
void AvatarRoam_345088::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    target = avatar->unk_64DC;
    CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);

    avatar->camera->SetMode(kGeneralCam);
    GeneralCamera* camera = FindGeneralCamera(&avatar->camera->stack, kGeneralCam);
    eye = GetCameraUp(camera);          // the up vector of the camera, for End
    if (!eyeOffsetIsSet) {
        eyeOffset.Set(0.0f, 2.0f, 0.0f);
        eyeOffsetIsSet = 1;
    }
    SetCameraEye(camera, target->pos + eyeOffset);
    SetCameraUp(camera, lbl_803D6148);

    Instance* lookAt = 0;
    if (strlen(LinkedInstance(target)))
        lookAt = FindInstance(&gDataPath, LinkedInstance(target), 0, 0);
    if (!lookAt) {
        CActor* actor = FindSimple(LinkedInstance(target));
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

    if (!overlayCornersAreSet) {
        Vec3f* corner = overlayCorners[0];
        corner = SetQuad(corner, 0.0f, 0.0f, 0.5f, 0.0f, 0.5f, 0.5f, 0.0f, 0.5f);
        corner = SetQuad(corner, 1.0f, 0.0f, 0.5f, 0.0f, 0.5f, 0.5f, 1.0f, 0.5f);
        corner = SetQuad(corner, 1.0f, 1.0f, 0.5f, 1.0f, 0.5f, 0.5f, 1.0f, 0.5f);
        corner = SetQuad(corner, 0.0f, 1.0f, 0.5f, 1.0f, 0.5f, 0.5f, 0.0f, 0.5f);
        overlayCornersAreSet = 1;
    }
    if (!overlayUvIsSet) {
        Vec2f* uv = overlayUv;
        uv->Set(-0.35f, 0.0f);
        (++uv)->Set(1.0f, 0.0f);
        (++uv)->Set(1.0f, 1.0f);
        (++uv)->Set(-0.35f, 1.0f);
        overlayUvIsSet = 1;
    }
    int texture = Sprite__GetTextureIndex(0x13);
    for (int i = 0; i < 4; i++)
        overlay[i] = (void*)EffectHandle__Create(texture, 0, 0xFFFE, 0x20, overlayCorners[i], overlayUv, &lbl_80404CE0, -1);
}

void AvatarRoam_345088::End()
{
    SetCameraUp(FindGeneralCamera(&avatar->camera->stack, kGeneralCam), eye);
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
void AvatarRoamTelescope__OnLeave(AvatarRoam_345088* self) { AvatarModeRoam__StartStandard(self->mode); }

// Stick handler: turns the view up to 45 degrees away from the rest direction, 5 to 30 degrees per second depending on
// the zoom. The other stick changes the zoom, a field of view of 5 to 40 degrees.
void AvatarRoamTelescope__OnStick(AvatarRoam_345088* self, float x, float y)
{
    float zoomX, zoomY;
    AvatarInput__GetCStick((char*)(AvatarInput*)self->avatar->input, &zoomX, &zoomY);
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

void AvatarRoam_345088::Think() {}
void AvatarRoam_345088::AfterSteps() {}
void AvatarRoam_345088::BeginStep(F32 dt) {}
void AvatarRoam_345088::Step(F32 dt) {}
void AvatarRoam_345088::EndStep(F32 dt) {}
void AvatarRoam_345088::HandleEvent(int id, void* data, CActor* sender) {}

template <> void FunctorB<AvatarRoam_345088>::Call() { (owner->*fn)(); }
template <> void FunctorA<AvatarRoam_345088>::Call() { (owner->*fn)(); }
