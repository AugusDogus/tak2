// CameraLOD: level of detail of a point from its distance to the nearest camera.
#include "game/functions.h"
#include "game/camera.h"
#include "game/variables.h"
#include "math/geom.h"
#include "math/mtx.h"

enum {
    kLodComputed = -1,          // CameraLOD::level
    kLodFar = 4,                // beyond FARCAMERA
    kLodBehind = 5              // behind the camera
};

extern "C" {
GP(CameraLOD) gActorLod = 0;
}

// Names of levels that nothing uses.
static char lodOff[] = "Off";
static char lodHigh[] = "High";
static char lodMedium[] = "Medium";
static char lodLow[] = "Low";
static char lodAbsent[] = "Absent";

CameraLOD::CameraLOD()
{
    for (int i = 0; i < 4; i++) cameras[i] = 0;
    cameraCount = 0;
    LODScale = 100.0f;
    F32* values = &ONCAMERA;
    for (int i = 0; i < 6; i++) values[i] = 0.0f;
    level = kLodComputed;
}

// Nothing uses this one and the game does not have its code: only its constants, which are those of the first, tell of it.
CameraLOD::CameraLOD(CCameraMgr* camera, const char* name)
{
    for (int i = 0; i < 4; i++) cameras[i] = 0;
    cameraCount = 0;
    LODScale = 100.0f;
    F32* values = &ONCAMERA;
    for (int i = 0; i < 6; i++) values[i] = 0.0f;
    level = kLodComputed;
    CameraLOD__Initialize(this, camera, name);
}

extern "C" {

// name: .var file with the distances
void CameraLOD__Initialize(CameraLOD* self, CCameraMgr* camera, const char* name)
{
    CameraLOD__SetCamera(self, 0, camera);
    CameraLOD__LoadSettings(self, name);
}

// Also counts the cameras, up to the last one that is set.
void CameraLOD__SetCamera(CameraLOD* self, int index, CCameraMgr* camera)
{
    self->cameras[index] = camera;
    self->cameraCount = 4;
    while (self->cameraCount > 0 && !self->cameras[self->cameraCount - 1]) self->cameraCount--;
}

void CameraLOD__LoadSettings(CameraLOD* self, const char* name)
{
    self->behind = -0.1f;
    CmdCon__SetContextScriptPath(gConsole, name, name);
    CConsole__BindFloat(1.0f, gConsole, name, "LODScale", &self->LODScale, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, name, "ONCAMERA", &self->ONCAMERA, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, name, "NEARCAMERA", &self->NEARCAMERA, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, name, "MEDIUMCAMERA", &self->MEDIUMCAMERA, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, name, "FARCAMERA", &self->FARCAMERA, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, name, "OFFCAMERA", &self->OFFCAMERA, 0, 0, -1, 0);
    CConsole__ExecVarFile(gConsole, name);
    // The six values from ONCAMERA to behind are right before their squares.
    F32* square = self->squared;
    for (int i = 0; i < 6; i++) {
        float value = square[-6] * self->LODScale;
        square[-6] = value;
        *square++ = value * value;
    }
}

// Level of the point p for one camera: 0 to 3 up to the four distances ONCAMERA to FARCAMERA, 4 beyond, 5 behind the camera.
int CameraLOD__ComputeLevelForCamera(CameraLOD* self, const Vec3f& p, const Mtx44& view)
{
    if (self->level != kLodComputed) return self->level;
    Vec3f v = view.Transform(p);
    if (-v.Z() < self->behind) return kLodBehind;
    float distSq = LenSq(v);
    F32* limit = self->squared;
    for (int i = 0; i < 4; i++) {
        if (distSq < *limit++) return i;
    }
    return kLodFar;
}
}

int CameraLOD::ComputeLevel(const Vec3f& p)
{
    int best = kLodBehind;
    for (int i = 0; i < cameraCount; i++) {
        CCameraMgr* camera = cameras[i];
        if (camera) {
            int l = CameraLOD__ComputeLevelForCamera(this, p, camera->view);
            if (l < best) best = l;
        }
    }
    return best;
}

// Squared distance; 3.39e38 without a camera.
float CameraLOD::GetNearestCameraDistance(const Vec3f* p)
{
    float best = 3.39e+38f;
    for (int i = 0; i < cameraCount; i++) {
        CCameraMgr* camera = cameras[i];
        if (camera) {
            float distSq = LenSq(camera->view.Transform(*p));
            if (distSq < best) best = distSq;
        }
    }
    return best;
}
