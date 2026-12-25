// Animation tracks: values of the curves at a time, and the track of a bone. Times are in ticks, 10 for each frame.
#include "game/functions.h"
#include "game/animation.h"
#include "math/quat.h"

AnimSample gDefaultAnimSample(Vec3f(0.0f, 0.0f, 0.0f), Vec3f(1.0f, 1.0f, 1.0f), Vec3f(0.0f, 0.0f, 0.0f), 1.0f);

extern "C" {

// The value between a key and the next one.
float AnimCurve__Interpolate(AnimCurve* curve, unsigned time, int key) {
    AnimKey* keys = curve->keys;
    float t = ((float)time - (float)keys[key].time) / ((float)keys[key + 1].time - (float)keys[key].time);
    float a = (float)keys[key].value * curve->scale;
    float b = (float)keys[key + 1].value * curve->scale;
    return t * (b - a) + a;
}

// The value of a curve. The search starts at the key that the last call found.
float AnimCurve__Evaluate(AnimCurve* curve, unsigned time) {
    if (!curve->keys) return curve->scale;
    if (time >= curve->keys[curve->count - 1].time) return (float)curve->keys[curve->count - 1].value * curve->scale;
    if (time <= curve->keys[0].time) return (float)curve->keys[0].value * curve->scale;
    if (time >= curve->keys[curve->current].time) {
        for (int i = curve->current; i < curve->count - 1; i++) {
            if (time == curve->keys[i].time) {
                curve->current = i;
                return (float)curve->keys[i].value * curve->scale;
            }
            if (time == curve->keys[i + 1].time) {
                curve->current = i + 1;
                return (float)curve->keys[i + 1].value * curve->scale;
            }
            if (time < curve->keys[i + 1].time) {
                curve->current = i;
                return AnimCurve__Interpolate(curve, time, i);
            }
        }
        return (float)curve->keys[curve->count - 1].value * curve->scale;
    }
    for (int i = curve->current - 1; i >= 0; i--) {
        if (time == curve->keys[i].time) {
            curve->current = i;
            return (float)curve->keys[i].value * curve->scale;
        }
        if (time == curve->keys[i + 1].time) {
            curve->current = i + 1;
            return (float)curve->keys[i + 1].value * curve->scale;
        }
        if (time > curve->keys[i].time) {
            curve->current = i;
            return AnimCurve__Interpolate(curve, time, i);
        }
    }
    return (float)curve->keys[0].value * curve->scale;
}

// Samples all curves of a track; components without a curve keep their default. Returns whether the track has a position.
int AnimationTrack__Sample(AnimSample* out, AnimationTrack* track, int time, int mirrored) {
    unsigned mask = track->mask;
    AnimCurve* curve = track->curves;
    *out = gDefaultAnimSample;
    int moves = 0;
    if (mask & kTrackPosition) {
        moves = 1;
        if (mask & 0x001) out->pos.x = AnimCurve__Evaluate(curve++, time);
        if (mask & 0x002) out->pos.y = AnimCurve__Evaluate(curve++, time);
        if (mask & 0x004) out->pos.z = AnimCurve__Evaluate(curve++, time);
    }
    if (mask & kTrackScale) {
        if (mask & 0x008) out->scale.x = AnimCurve__Evaluate(curve++, time);
        if (mask & 0x010) out->scale.y = AnimCurve__Evaluate(curve++, time);
        if (mask & 0x020) out->scale.z = AnimCurve__Evaluate(curve++, time);
    }
    if (mask & 0x040) out->rot[0] = AnimCurve__Evaluate(curve++, time);
    Quat* rot = (Quat*)out->rot;
    if (mask & 0x080) rot->y = AnimCurve__Evaluate(curve++, time);
    if (mask & 0x100) rot->z = AnimCurve__Evaluate(curve++, time);
    if (mask & 0x200) out->rot[3] = AnimCurve__Evaluate(curve, time);
    if (mirrored) {
        out->rot[0] = -out->rot[0];
        out->rot[3] = -out->rot[3];
        out->pos.x = -out->pos.x;
    }
    Quat__Normalize(rot);
    return moves;
}

// The track that moves the bone of this name, 0 if there is none. Compares 15 characters.
AnimationTrack* AnimationData__FindTrack(Animation* animation, const char* bone) {
    AnimationTrack* tracks = animation->tracks;
    for (int i = 0; i < animation->trackCount; i++) {
        if (strncasecmp(tracks[i].joint->name, bone, 15) == 0) return &tracks[i];
    }
    return 0;
}

}
