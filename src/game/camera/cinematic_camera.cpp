// Camera moved by scripts along straight lines or key tracks. Nothing in the game constructs it.
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/script.h"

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
                Bezier__Evaluate(&self->curve->keys[i - 3], &self->curve->keys[i - 2], &self->curve->keys[i - 1], &self->curve->keys[i], (Vec3f*)&p, 0,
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

extern "C" void CameraTrackArray__Dropped1(CameraTrackArray* self)
{
    self->keys = 0;
    self->count = 0;
    self->times = 0;
    self->length = 0.0f;
}

// Takes over `count` segments and measures them.
extern "C" void CameraTrackArray__Dropped2(CameraTrackArray* self, Vec3f* keys, int count)
{
    self->keys = keys;
    self->count = count;
    self->times = new F32[count];
    self->length = 0.0f;
    for (int i = 0; i < count; i++) {
        self->times[i] = self->length;
        self->length += (keys[i * 3 + 3] - keys[i * 3]).Length();
    }
}

// Destructor of CameraTrackArray.
extern "C" void CameraTrackArray__dtor(CameraTrackArray* self, int flags)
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
            Vec3f* points = self->keys;
            Bezier__Evaluate(&points[i * 3 + 3], &points[i * 3 + 4], &points[i * 3 + 5], &points[i * 3 + 6], point, tangent, s);
            break;
        }
    }
}

// ---- Camera ----

CinematicCamera::CinematicCamera()
{
    eye.Set(0.0f, 0.0f, 0.0f);
    look.Set(0.0f, 0.0f, -1.0f);
    script = 0;
    scriptDone = 0;
    doneMessage = 0;
}

// Functions for its script. The names are retail's, the code is a guess.
extern "C" {
void CinematicCam__MoveTo(CinematicCamera* self, const Vec3f* to, float time)
{
    self->eyeFrom = self->eye;
    self->eyeTo = *to;
    self->eyeTime = time;
    self->eyeLeft = time;
    if (time <= 0.0f) self->eye = *to;
}

void CinematicCam__FocusOn(CinematicCamera* self, const Vec3f* to, float time)
{
    self->lookFrom = self->look;
    self->lookTo = *to;
    self->lookTime = time;
    self->lookLeft = time;
    if (time <= 0.0f) self->look = *to;
}

void CinematicCam__MoveAlong(CinematicCamera* self, const CameraTrackArray* track, float time)
{
    self->eyeTrack = *track;
    self->eyeTime = time;
    self->eyeLeft = time;
    if (time <= 0.0f) self->eye = track->keys[track->count * 3];
}

void CinematicCam__LookAlong(CinematicCamera* self, const CameraTrackArray* track, float time)
{
    self->lookTrack = *track;
    self->lookTime = time;
    self->lookLeft = time;
    if (time <= 0.0f) self->look = track->keys[track->count * 3];
}

void CinematicCam__MovePlayback(CinematicCamera* self, CameraEaseCurve* curve, int loop)
{
    self->eyeEase.curve = curve;
    self->eyeEase.loop = loop;
}

void CinematicCam__LookPlayback(CinematicCamera* self, CameraEaseCurve* curve, int loop)
{
    self->lookEase.curve = curve;
    self->lookEase.loop = loop;
}

void CinematicCam__EndScript(CinematicCamera* self) { self->scriptDone = 1; }

#define NATIVE(function) ts_RegisterNative((void*)function, #function, 0)
void CinematicCam__Dropped1()
{
    NATIVE(CinematicCam__MoveTo);
    NATIVE(CinematicCam__FocusOn);
    NATIVE(CinematicCam__MoveAlong);
    NATIVE(CinematicCam__LookAlong);
    NATIVE(CinematicCam__MovePlayback);
    NATIVE(CinematicCam__LookPlayback);
    NATIVE(CinematicCam__EndScript);
}
#undef NATIVE
}

CinematicCamera::~CinematicCamera()
{
    delete (char*)script;
    CameraTrackArray__dtor(&lookTrack, 2);
    CameraTrackArray__dtor(&eyeTrack, 2);
}

// Runs the script, 300 ticks per second, then moves the eye and the look point. The ease curve of the look point is read at the
// time of the eye, and its values are percent.
void CinematicCamera::ComputeMatrix(Mtx44* out)
{
    if (script) {
        if (scriptDone) {
            delete (char*)script;
            script = 0;
            scriptDone = 0;
            if (doneMessage) CEventDispatcher__Send(&gEvents, doneMessage, 0, 0, 0);
        } else {
            ts_Advance(script, TS_THREAD_AI, (U16)(gTime.dt * (float)kScriptTicksPerSecond));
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
