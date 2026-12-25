#ifndef GAME_LODBOUNDS_H
#define GAME_LODBOUNDS_H
// World bounds of an instance, from its effect or from the sphere of its nearest model.
#include "game/model.h"

inline void Instance::UpdateBounds() {
    if (state & kInstanceEffect) {
        effect->UpdateBounds(this);
    } else {
        Model* m = Lod(0.0f);
        if (m) {
            center = mtx.Transform(m->center);
            box.lo = center - radius;
            box.hi = center + radius;
        }
    }
}

// The same with the radius taken from the model and scaled.
inline void Instance::UpdateBounds(float scale) {
    if (state & kInstanceEffect) {
        effect->UpdateBoundsScaled(this, scale);
    } else {
        Model* m = Lod(0.0f);
        if (m) {
            center = mtx.Transform(m->center);
            radius = m->radius * scale;
            box.lo = center - radius;
            box.hi = center + radius;
        }
    }
}

#endif
