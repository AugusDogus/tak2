// Camera moved by scripts along straight lines or key tracks. Nothing in the game constructs it.
#define OWNS_80215320
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/events.h"

extern "C" {
void AdvanceScript(void* thread, int, unsigned short ticks) asm("ts_Advance");

int CameraEase__IsSet(CameraEase* self);
float CameraEase__Evaluate(CameraEase* self, float t);
void Camera__DeleteTrackArray(CameraTrackArray* self, int flags);
int CameraTrackArray__IsSet(CameraTrackArray* self);
void CameraTrackArray__Evaluate(CameraTrackArray* self, Vec3f* point, Vec3f* tangent, float share);
Vec3f Vec3f__Lerp(float t, const Vec3f* from, const Vec3f* to);
}

// Inline in the original, for the destructors below.
inline Camera::~Camera() {}

// ---- Time curve ----

extern "C" int CameraEase__IsSet(CameraEase* self) { return self->curve != 0; }

// Value of the curve at a time. After the last key the value stays, or the curve starts again once when it loops.
extern "C" float CameraEase__Evaluate(CameraEase* self, float t)
{
    Vec3f* last = &self->curve->keys[self->curve->count - 1];
    if (self->loop == 0) {
        if (t >= last->x) return last->y;
    } else if (t > last->x) {
        t -= last->x;
    }
    float value = 0.0f;
    for (int i = 3; i < self->curve->count; i += 3) {
        if (self->curve->keys[i].x >= t) {
            Vec3f* end = &self->curve->keys[i];
            Vec3f* start = &self->curve->keys[i - 3];
            float startTime = start->x;
            float length = end->x - startTime;
            Vec4f p;
            // The time along the Bezier segment is not linear: one step towards the point with the wanted time.
            for (int step = 0; step < 1; step++) {
                Bezier__Evaluate(&self->curve->keys[i - 3], &self->curve->keys[i - 2], &self->curve->keys[i - 1], &self->curve->keys[i], &p, 0,
                            (t - startTime) / length);
                t += t - p.x;
                value = p.Ref().y;
            }
            return value;
        }
    }
    return value;
}

// ---- Key track ----

// Destructor of CameraTrackArray.
extern "C" void Camera__DeleteTrackArray(CameraTrackArray* self, int flags)
{
    F32* times = self->times;
    if (times) delete[] times;
    self->times = 0;
    if (flags & 1) delete self;
}

extern "C" int CameraTrackArray__IsSet(CameraTrackArray* self) { return self->keys != 0; }

// Point and tangent at a share of the length. Three points per segment; the first segment starts at point 3.
extern "C" void CameraTrackArray__Evaluate(CameraTrackArray* self, Vec3f* point, Vec3f* tangent, float share)
{
    float t = self->length * share;
    for (int i = 0; i < self->count; i++) {
        float end = self->times[i];
        if (end > t) {
            float start = self->times[i - 1];
            float length = end - start;
            float s;
            if (Abs(length) < 1e-07f) s = 1.0f;
            else s = (t - start) / length;
            Vec3f* points = (Vec3f*)(char*)self->keys;
            Bezier__Evaluate(&points[i * 3 + 3], &points[i * 3 + 4], &points[i * 3 + 5], &points[i * 3 + 6], point, (int)tangent, s);
            break;
        }
    }
}

// ---- Camera ----

TrackCamera::~TrackCamera()
{
    delete (char*)script;
    Camera__DeleteTrackArray(&lookTrack, 2);
    Camera__DeleteTrackArray(&eyeTrack, 2);
}

// Runs the script, 300 ticks per second, then moves the eye and the look point. The ease curve of the look point is read at the
// time of the eye, and its values are percent.
void TrackCamera::ComputeMatrix(Mtx44* out)
{
    if (script) {
        if (scriptDone) {
            delete (char*)script;
            script = 0;
            scriptDone = 0;
            if (doneMessage) CEventDispatcher__Send((char*)&gEvents, doneMessage, 0, 0, 0);
        } else {
            AdvanceScript(script, 3, (int)(gTime.dt * 300.0f));
        }
    }
    Vec3f up(0.0f, 1.0f, 0.0f);
    if (eyeLeft > 0.0f) {
        eyeLeft -= gTime.dt;
        if (eyeLeft < 0.0f) eyeLeft = 0.0f;
        float share = 1.0f - eyeLeft / eyeTime;
        if (CameraTrackArray__IsSet(&eyeTrack)) {
            if (CameraEase__IsSet(&eyeEase)) share = CameraEase__Evaluate(&eyeEase, eyeTime - eyeLeft) * 0.01f;
            CameraTrackArray__Evaluate(&eyeTrack, &eye, 0, share);
        } else {
            eye = Vec3f__Lerp(share, &eyeFrom, &eyeTo);
        }
    }
    if (lookLeft > 0.0f) {
        lookLeft -= gTime.dt;
        if (lookLeft < 0.0f) lookLeft = 0.0f;
        float share = 1.0f - lookLeft / lookTime;
        if (CameraTrackArray__IsSet(&lookTrack)) {
            if (CameraEase__IsSet(&lookEase)) share = CameraEase__Evaluate(&lookEase, eyeTime - eyeLeft) * 0.01f;
            CameraTrackArray__Evaluate(&lookTrack, &look, 0, share);
        } else {
            look = Vec3f__Lerp(share, &lookFrom, &lookTo);
        }
    }
    Mtx44__LookAt(&eye, &look, &up, out);
}

// Linear interpolation between two points.
extern "C" Vec3f Vec3f__Lerp(float t, const Vec3f* from, const Vec3f* to)
{
    Vec3f d = *to - *from;
    d *= t;
    d += *from;
    return d;
}
