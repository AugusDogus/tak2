// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct Vec3f { F32 x, y, z; };
struct Segment { char pad[0x14]; F32 length, start; };
typedef struct Path {
    char pad[8];
    F32 length;
    char pad1[8];
    GP(char) vt;
    S32 pointCount;
    GP(Vec3f) points;
    S32 segmentCount;
    GP(Segment) segments;
    char pad2[0x78 - 0x28];
    GP(struct Path) track;
    S32 first, last;
} Path;
extern char lbl_80382E20[];
void* fn_8026E740(void*, int, int, int, int);
int SplinePath__FindNearestControlPoint(Path*, Vec3f*);
}
// A path that runs along part of another one: its segments get the length and the start distance on the track.
extern "C" Path* TrackPath__Construct(Path* p, int a, int b, int c, Path* track)
{
    fn_8026E740(p, a, b, c, 0);
    p->track = track;
    p->vt = lbl_80382E20;
    Vec3f pt = p->points[0];
    p->first = SplinePath__FindNearestControlPoint(track, &pt);
    pt = p->points[p->pointCount - 1];
    p->last = SplinePath__FindNearestControlPoint(p->track, &pt);
    float end = p->track->segments[p->last].start;
    float begin = p->track->segments[p->first].start;
    float span = end - begin;
    int i;
    for (i = 0; i < p->segmentCount; i++) {
        Segment* s = &p->segments[i];
        s->length = s->length / p->length * span;
    }
    float pos = begin;
    for (i = 0; i < p->segmentCount; i++) {
        Segment* s = &p->segments[i];
        s->start = pos;
        pos += s->length;
    }
    p->segments[p->segmentCount - 1].length = end - p->segments[p->segmentCount - 1].start;
    p->length = span;
    return p;
}
