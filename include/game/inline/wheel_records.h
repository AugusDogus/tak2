#ifndef GAME_INLINE_WHEEL_RECORDS_H
#define GAME_INLINE_WHEEL_RECORDS_H
// Inline members of the tyre records and of the wheel.
#include "game/wheel_surfaces.h"

inline const char* WheelSurfaceRecord::GetTypeName() { return "WhlSurf"; }
inline int WheelSurfaceRecord::GetVersion() { return 1; }
inline const char* WheelParticleRecord::GetTypeName() { return "WhlPart"; }
inline int WheelParticleRecord::GetVersion() { return 1; }
#ifdef UNIT_COPIES       // see game/unit.h
// The file calls the first one, which calls the copy of the second.
extern "C" inline void Wheel__UpdateMaterial(Wheel* wheel) { wheel->UpdateMaterial(); }
// Finds the surface under a wheel; -1 while the wheel is in the air. Without ground the last one is kept.
inline void Wheel::UpdateMaterial()
{
    if (ground) material = ground->GetSurfaceType(hitPos, -hitNormal, hitPart);
    if (state & 8) material = -1;
}
#endif

#endif
