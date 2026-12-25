#ifndef GAME_INLINE_WHEEL_RECORDS_H
#define GAME_INLINE_WHEEL_RECORDS_H
// Inline members of the tyre records and of the wheel.
#include "game/wheel_surfaces.h"

inline const char* WheelSurfaceRecord::GetTypeName() { return "WhlSurf"; }
inline int WheelSurfaceRecord::GetVersion() { return 1; }
inline const char* WheelParticleRecord::GetTypeName() { return "WhlPart"; }
inline int WheelParticleRecord::GetVersion() { return 1; }

#endif
