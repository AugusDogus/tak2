#ifndef GAME_INLINE_CLOCK_H
#define GAME_INLINE_CLOCK_H
// Clock::Tick, which needs the settings of the renderer.
#include "game/engine.h"
#include "game/gfx.h"

inline void Clock::Tick() {
    now = Timer__GetMilliseconds();
    if (now < last) last = now;
    delta = now - last;
    last = now;
    if (delta > maxDelta) delta = maxDelta;
    switch (mode) {
    case kPaused:
        stepMs = 0;
        if (singleStep) {
            stepMs = (U32)(gRenderSettings.frameRetraces * 16.666668f);
            singleStep = 0;
        }
        break;
    case kSlow: stepMs = delta >> steps; break;
    case kFast: stepMs = delta << steps; break;
    default: stepMs = delta; break;
    }
    prevMs = ms;
    ms += stepMs;
    dt = stepMs * 0.001f;
    prevTime = time;
    time += dt;
    smoothDt = smoothNew * dt + smoothOld * smoothDt;
    prevSmoothTime = smoothTime;
    smoothTime += smoothDt;
    frame++;
}

#endif
