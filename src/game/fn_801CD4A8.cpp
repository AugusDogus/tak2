#include "port/types.h"
extern "C" {
void CameraLOD__SetCamera(void* o, int i, int v);
void CameraLOD__LoadSettings(void* o, int id);
}
// Set slot 0 to a, then load the resources for id b.
extern "C" void fn_801CD4A8(void* o, int a, int b)
{
    CameraLOD__SetCamera(o, 0, a);
    CameraLOD__LoadSettings(o, b);
}
