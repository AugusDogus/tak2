// Paths along cubic Bezier curves, and those that take their distances from a part of another path, the track.
#include "game/functions.h"
#include "math/geom.h"
#include "game/path.h"

// IsZero of math/vec.h with the second number in memory, which the code of EvaluateAtDistance needs.
static inline bool IsZeroRef(float f, const float& ref)
{
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}

TrackPath::TrackPath(const char* name, Vec3f* points, int count, SplinePath* along) : BezierPath(name, points, count, 0)
{
    track = along;
    firstTrackPoint = SplinePath__FindNearestControlPoint(along, this->points[0]);
    lastTrackPoint = SplinePath__FindNearestControlPoint(track, this->points[pointCount - 1]);
    float end = track->segments[lastTrackPoint].start;
    float begin = track->segments[firstTrackPoint].start;
    float span = end - begin;
    int i;
    for (i = 0; i < segmentCount; i++) {
        PathSegment* segment = &segments[i];
        segment->length = segment->length / length * span;
    }
    float start = begin;
    for (i = 0; i < segmentCount; i++) {
        PathSegment* segment = &segments[i];
        segment->start = start;
        start += segment->length;
    }
    segments[segmentCount - 1].length = end - segments[segmentCount - 1].start;
    length = span;
}

TrackPath::~TrackPath() {}

// The points are a knot, its two handles, the next knot and so on.
BezierPath::BezierPath(const char* name, Vec3f* from, int count, int forceOpen) : SplinePath(name, from, count, 3, forceOpen)
{
    handleCount = (count - 1) / 3 * 2;
    handles = new Vec3f[handleCount];
    flags |= kPathOwnsHandles;
    for (int i = 0; i < handleCount; i += 2) {
        handles[i] = from[i / 2 * 3 + 1];
        handles[i + 1] = from[i / 2 * 3 + 2];
    }
    lastDistance = 3.39e38f;
    lastU = 0.0f;
    unk_05C = 0;
    lastPoint0 = 0;
    lastPoint1 = 0;
    lastPoint2 = 0;
    lastPoint3 = 0;
}

// Two constructors that the game does not use, only their constants are left: this code is a guess.
BezierPath::BezierPath(const char* name, Vec3f* knots, Vec3f* knotHandles, int count) : SplinePath(name, knots, count)
{
    handleCount = (count - 1) * 2;
    handles = knotHandles;
    lastDistance = 3.39e38f;
    lastU = 0.0f;
    unk_05C = 0;
    lastPoint0 = 0;
    lastPoint1 = 0;
    lastPoint2 = 0;
    lastPoint3 = 0;
}

BezierPath::BezierPath(const char* name, Vec3f* knots, int count) : SplinePath(name, knots, count)
{
    handleCount = 0;
    handles = 0;
    lastDistance = 3.39e38f;
    lastU = 0.0f;
    unk_05C = 0;
    lastPoint0 = 0;
    lastPoint1 = 0;
    lastPoint2 = 0;
    lastPoint3 = 0;
}

BezierPath::~BezierPath()
{
    if (flags & kPathOwnsHandles) {
        if (handles) delete[] handles;
    }
}

// Measures the segments along the curve, with ten chords each. Without this call the lengths are those between the knots.
extern "C" void BezierPath__MeasureSegments(BezierPath* self)
{
    self->length = 0.0f;
    for (int i = 0; i < self->segmentCount; i++) {
        self->segments[i].length = 0.0f;
        Vec3f* p0 = &self->points[i];
        Vec3f* p1 = &self->handles[i * 2];
        Vec3f* p2 = &self->handles[i * 2 + 1];
        Vec3f* p3 = &self->points[i + 1];
        if (i + 1 >= self->pointCount) p3 = &self->points[0];
        Vec3f prev = *p0;
        float u = 0.1f;
        for (int k = 0; k < 9; k++) {
            float v = 1.0f - u;
            float u2 = u * u;
            float u3 = u * u2;
            float v2 = v * v;
            float v3 = v * v2;
            Vec3f point = *p0 * v3 + *p1 * (3.0f * u * v2) + *p2 * (3.0f * u2 * v) + *p3 * u3;
            self->segments[i].length += (point - prev).Length();
            prev = point;
            u += 0.1f;
        }
        self->segments[i].length += (*p3 - prev).Length();
        self->segments[i].start = self->length;
        self->length += self->segments[i].length;
    }
}

Vec3f BezierPath::EvaluateAtDistance(float distance)
{
    Profiler__Start(gPathProfilerSection);
    distance = SplinePath__WrapDistance(this, distance);
    int i = SplinePath__FindSegment(this, distance);
    float u;
    if (!IsZeroRef(segments[i].length, 1.0f)) u = (distance - segments[i].start) / segments[i].length;
    else u = 1.0f;
    float v = 1.0f - u;
    float v2 = v * v, u2 = u * u;
    float w0 = v * v2;
    float w1 = 3.0f * u * v2;
    float w2 = 3.0f * u2 * v;
    float w3 = u * u2;
    Vec3f* p0 = &points[i];
    Vec3f* p1 = &handles[i * 2];
    Vec3f* p2 = &handles[i * 2 + 1];
    Vec3f* p3 = &points[i + 1];
    if (Path__IsClosed(this) && i == pointCount - 1) p3 = &points[0];
    Vec3f point;
    point = *p0 * w0 + *p1 * w1 + *p2 * w2 + *p3 * w3;
    lastDistance = distance;
    lastU = u;
    lastPoint0 = p0;
    lastPoint1 = p1;
    lastPoint2 = p2;
    lastPoint3 = p3;
    Profiler__Stop(gPathProfilerSection);
    return point;
}

Vec3f BezierPath::GetTangentAtDistance(float distance)
{
    Vec3f dir = GetDerivativeAtDistance(distance);
    dir.Normalize();
    return dir;
}

Vec3f BezierPath::GetDerivativeAtDistance(float distance)
{
    if (lastDistance != distance) EvaluateAtDistance(distance);
    Profiler__Start(gPathProfilerSection);
    float u = lastU;
    float v = 1.0f - u;
    float a = v * v * 3.0f;
    v *= 6.0f;
    float b = u * v;
    float c = u * u * 3.0f;
    Vec3f derivative = *lastPoint0 * -a + *lastPoint1 * (a - b) + *lastPoint2 * (b - c) + *lastPoint3 * c;
    Profiler__Stop(gPathProfilerSection);
    return derivative;
}

// Draws a segment as eight lines. The game does not use this function, only its constants are left: this code is a guess.
void BezierPath__DroppedDrawSegment(BezierPath* self, int segment)
{
    PathSegment* s = &self->segments[segment];
    Vec3f from = *s->from;
    for (float u = 0.125f; u <= 1.0f; u += 0.125f) {
        Vec3f to = self->EvaluateAtDistance(s->start + s->length * u);
        DebugDraw__Line_801BDA74(from, to, kDebugYellow);
        from = to;
    }
}

// Draws the curve as lines of the length step.
void BezierPath::DebugDrawCurve(float step)
{
    int count = (int)ceilf(CPath__GetLength(this) / step);
    for (int i = 0; i < count; i++) {
        Vec3f from = EvaluateAtDistance((float)i * step);
        float end = (float)(i + 1) * step;
        Vec3f to = EvaluateAtDistance(end);
        if (end > CPath__GetLength(this)) {
            if (Path__IsClosed(this)) to = EvaluateAtDistance(0.0f);
            else to = EvaluateAtDistance(CPath__GetLength(this));
        }
        DebugDraw__Line_801BDA74(from, to, kDebugYellow);
    }
}
