// Animation tracks: values of the curves at a time, and the track of a bone. Times are in ticks, 10 for each frame.
#define OWNS_802ABEEC
#include "game/functions.h"
#include "game/animation.h"
#include "math/quat.h"

extern "C" {

// The value between a key and the next one.
float fn_802ABF28(AnimCurve* curve, unsigned time, int key) {
    AnimKey* keys = curve->keys;
    float t = ((float)time - (float)keys[key].time) / ((float)keys[key + 1].time - (float)keys[key].time);
    float a = (float)keys[key].value * curve->scale;
    float b = (float)keys[key + 1].value * curve->scale;
    return t * (b - a) + a;
}

// The value of a curve. The search starts at the key that the last call found.
float fn_802ABFF8(AnimCurve* curve, unsigned time) {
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
                return fn_802ABF28(curve, time, i);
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
            return fn_802ABF28(curve, time, i);
        }
    }
    return (float)curve->keys[0].value * curve->scale;
}

// Samples all curves of a track; components without a curve keep their default. Returns whether the track has a position.
int AnimationTrack__Sample(AnimSample* out, AnimationTrack* track, int time, int mirrored) {
    unsigned mask = track->mask;
    AnimCurve* curve = track->curves;
    *out = lbl_803D6AE4;
    int moves = 0;
    if (mask & kTrackPosition) {
        moves = 1;
        if (mask & 0x001) out->pos.x = fn_802ABFF8(curve++, time);
        if (mask & 0x002) out->pos.y = fn_802ABFF8(curve++, time);
        if (mask & 0x004) out->pos.z = fn_802ABFF8(curve++, time);
    }
    if (mask & kTrackScale) {
        if (mask & 0x008) out->scale.x = fn_802ABFF8(curve++, time);
        if (mask & 0x010) out->scale.y = fn_802ABFF8(curve++, time);
        if (mask & 0x020) out->scale.z = fn_802ABFF8(curve++, time);
    }
    if (mask & 0x040) out->rot[0] = fn_802ABFF8(curve++, time);
    Quat* rot = (Quat*)out->rot;    // only y and z are written through it: the code depends on that
    if (mask & 0x080) rot->y = fn_802ABFF8(curve++, time);
    if (mask & 0x100) rot->z = fn_802ABFF8(curve++, time);
    if (mask & 0x200) out->rot[3] = fn_802ABFF8(curve, time);
    if (mirrored) {
        out->rot[0] = -out->rot[0];
        out->rot[3] = -out->rot[3];
        out->pos.x = -out->pos.x;
    }
    fn_8020F15C(rot);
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
