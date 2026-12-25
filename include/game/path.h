#ifndef GAME_PATH_H
#define GAME_PATH_H
// Paths of a level (splines that actors, cameras, water and particles follow), their manager, and stand-alone curves.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"


// Record of a path in a level file (table of type kChunkPaths).
struct PathData {
    char name[0x40];
    S32 pointCount;                 // 0x40
    S32 unk_044;
    Vec3f points[1];                // 0x48, knots with two handles after each: 3 * segments + 1 points
};
OFFSET_CHECK(PathData, points, 0x48);

// Table of all paths in a level file.
struct PathDataTable {
    U16 count;
    S16 flags;
    GP(PathData) items[1];          // 0x04
};

// Path::flags
enum PathFlags {
    kPathOwnsName = 1,
    kPathClosed = 2,
    kPathOwnsPoints = 4,
    kPathOwnsSegments = 8,
    kPathOwnsHandles = 0x10
};

// Base of all paths. Distances run along the path, from 0 to length. Descriptive name.
// The vtable pointer is at 0x14.
class Path {
public:
    S32 disabled;                   // 0x00, set by the script function DisableSplinePath
    GP(char) name;                  // 0x04
    F32 length;                     // 0x08
    U32 flags;                      // 0x0C, PathFlags
    S32 measureHeight;              // 0x10, 0: Path__DistanceSquared ignores the difference in height

    Path(const char* name);                                                         // 0x8026BA3C
    virtual ~Path();                                                                // slot 0, 0x8026BAB8
    virtual Vec3f EvaluateAtDistance(float distance) = 0;                           // slot 1
    virtual Vec3f GetTangentAtDistance(float distance) = 0;                         // slot 2
    virtual float GetNearestDistance(Vec3f p) = 0;                                  // slot 3, distance along the path of the point nearest to p
    // As slot 3, but only knots closer than limit on the given axis (0 x, 1 y, 2 z) are considered.
    virtual float GetNearestDistanceInRange(Vec3f p, float limit, int axis) = 0;    // slot 4
    virtual float GetDistanceSquaredAt(Vec3f p) = 0;                                // slot 5, squared distance from p to the path
};
SIZE_CHECK(Path, 0x18);
OFFSET_CHECK(Path, measureHeight, 0x10);

typedef Path PathObject;

// Straight piece between two knots of a SplinePath.
struct PathSegment {
    GP(Vec3f) from;
    GP(Vec3f) to;
    Vec3f dir;                      // 0x08, unit vector
    F32 length;                     // 0x14
    F32 start;                      // 0x18, distance along the path of from

    PathSegment() {}
};
SIZE_CHECK(PathSegment, 0x1C);

// Polyline through the knots, with the results of the last queries cached. Descriptive name.
class SplinePath : public Path {
public:
    S32 pointCount;                 // 0x18
    GP(Vec3f) points;               // 0x1C
    S32 segmentCount;               // 0x20
    GP(PathSegment) segments;       // 0x24
    F32 heightAboveGround;          // 0x28, mean height of the knots, above 1e37 until SplinePath__GetHeightAboveGround has measured it
    F32 lowestAboveGround;          // 0x2C, set to 1e38; its function is not in the game, the name is a guess
    Vec3f cachedPoint;              // 0x30, the last point asked for, or the last result of EvaluateAtDistance
    F32 cachedDistanceSquared;      // 0x3C, from cachedPoint to the path
    F32 cachedDistance;             // 0x40, along the path
    F32 cachedSegmentT;             // 0x44, 0 to 1 within the nearest segment
    S32 cachedPrevSegment;          // 0x48, the two segments around the nearest knot
    S32 cachedNextSegment;          // 0x4C
    S32 cachedSegment;              // 0x50, segment of cachedDistance, but the searches for the nearest point do not set it

    // Takes every step-th of the count points. Closed when the ends are equal, unless forceOpen is set.
    SplinePath(const char* name, Vec3f* points, int count, int step, int forceOpen);        // 0x8026C97C
    SplinePath(const char* name, Vec3f* points, int count);                         // not in the game
    virtual ~SplinePath();                                                          // slot 0, 0x8026CDC0
    virtual Vec3f EvaluateAtDistance(float distance);                               // slot 1, 0x8026CE50
    virtual Vec3f GetTangentAtDistance(float distance);                             // slot 2, 0x8026CF70
    virtual float GetNearestDistance(Vec3f p);                                      // slot 3, 0x8026D014
    virtual float GetNearestDistanceInRange(Vec3f p, float limit, int axis);        // slot 4, 0x8026D28C
    virtual float GetDistanceSquaredAt(Vec3f p);                                    // slot 5, 0x8026D4E4
    virtual void GetSegmentBounds(S32* first, S32* next, float distance);           // slot 6, 0x8026D590
    virtual void DebugDraw();                                                       // slot 7, 0x8026E448

    PathSegment& Segment(int i) { return segments[i]; }
};
SIZE_CHECK(SplinePath, 0x54);
OFFSET_CHECK(SplinePath, pointCount, 0x18);
OFFSET_CHECK(SplinePath, segments, 0x24);
OFFSET_CHECK(SplinePath, cachedPoint, 0x30);
OFFSET_CHECK(SplinePath, cachedDistance, 0x40);
OFFSET_CHECK(SplinePath, cachedSegment, 0x50);

// Cubic Bezier spline: two handles per segment. Descriptive name.
class BezierPath : public SplinePath {
public:
    S32 handleCount;                // 0x54
    GP(Vec3f) handles;              // 0x58
    S32 unk_05C;                    // 0, never read
    F32 lastDistance;               // 0x60, argument of the last EvaluateAtDistance, reused by GetDerivativeAtDistance
    F32 lastU;                      // 0x64, parameter within the segment
    GP(Vec3f) lastPoint0;           // 0x68, control points of the segment
    GP(Vec3f) lastPoint1;           // 0x6C
    GP(Vec3f) lastPoint2;           // 0x70
    GP(Vec3f) lastPoint3;           // 0x74

    BezierPath(const char* name, Vec3f* points, int count, int forceOpen);          // 0x8026E740
    // Not in the game.
    BezierPath(const char* name, Vec3f* points, Vec3f* handles, int count);
    BezierPath(const char* name, Vec3f* points, int count);
    virtual ~BezierPath();                                                          // slot 0, 0x8026E894
    virtual Vec3f EvaluateAtDistance(float distance);                               // slot 1, 0x8026EC24
    virtual Vec3f GetTangentAtDistance(float distance);                             // slot 2, 0x8026EEDC
    virtual Vec3f GetDerivativeAtDistance(float distance);                          // slot 8, 0x8026F01C, by the segment parameter
    virtual void DebugDrawCurve(float step);                                        // slot 9, 0x8026F1CC
};
SIZE_CHECK(BezierPath, 0x78);
OFFSET_CHECK(BezierPath, handles, 0x58);
OFFSET_CHECK(BezierPath, lastPoint3, 0x74);

// Path beside a part of another one: its segments are scaled so that distances are those of the track. Descriptive name.
class TrackPath : public BezierPath {
public:
    GP(SplinePath) track;           // 0x78
    S32 firstTrackPoint;            // 0x7C, knots of the track nearest to the two ends
    S32 lastTrackPoint;             // 0x80

    TrackPath(const char* name, Vec3f* points, int count, SplinePath* track);       // 0x8026E58C
    virtual ~TrackPath();                                                           // slot 0, 0x8026E710
};
SIZE_CHECK(TrackPath, 0x84);

// Path that keeps a copy of its original points, so that CopiedBezierPath__Transform can place it with a matrix. Descriptive name.
class CopiedBezierPath : public BezierPath {
public:
    GP(Vec3f) sourceHandles;        // 0x78
    GP(Vec3f) sourcePoints;         // 0x7C

    CopiedBezierPath(const char* name, Vec3f* points, int count, int forceOpen);    // 0x8026F3D0
    virtual ~CopiedBezierPath();                                                    // slot 0, 0x8026F4FC
};
SIZE_CHECK(CopiedBezierPath, 0x80);

// Entry of PathGroup::paths.
struct PathNode {
    GP(Path) path;
    GP(PathNode) next;
};

// PathGroup::kind, the class of the paths in the group
enum PathKind {
    kPathKindTrack = 0,
    kPathKindBezier = 1,
    kPathKindCopied = 2
};

// Paths whose names start with the name of the group. From the string "No path group registered for %s".
struct PathGroup {
    GP(char) name;
    U32 mask;                       // 0x04, one bit per group, for the mask argument of the searches
    S32 kind;                       // 0x08, PathKind
    GP(PathNode) paths;             // 0x0C

    PathGroup(const char* name, unsigned mask, int kind);                           // 0x8026C6A0
    ~PathGroup();                                                                   // 0x8026C708
};
SIZE_CHECK(PathGroup, 0x10);

// Owner of all paths of a level. Descriptive name.
class PathManager {
public:
    enum { kMaxGroups = 32, kAllGroups = -1, kCircuitGroup = 0x80000000 };

    GP(BezierPath) circuit;         // 0x00, the last path of the group "CIRCUIT", the track of the TrackPaths
    S32 unk_004;                    // 0, never read; so are the last three
    GP(PathGroup) groups[32];       // 0x08
    S32 unk_088;                    // -1, never read
    S32 unk_08C;
    S32 unk_090;
    S32 unk_094;

    PathManager();                  // 0x8026BEE0
    virtual ~PathManager();         // slot 0, 0x8026BF70
};
SIZE_CHECK(PathManager, 0x9C);
OFFSET_CHECK(PathManager, unk_088, 0x88);

// Bezier segment with its four control points, evaluated by BezierCurve__Evaluate.
struct BezierCurve {
    Vec3f p[4];
};

// Animation curve of (time, value) keys in a level file (table of type kChunkKeyCurves).
struct KeyCurveKey {
    F32 time, value;
    F32 time1, value1;              // 0x08, control points towards the next key
    F32 time2, value2;              // 0x10
};
struct KeyCurve {
    char name[0x10];                // compared by CutsceneCommand__ReadCurve
    S32 lastKey;                    // 0x10, number of keys - 1
    F32 startTime;                  // 0x14
    F32 endTime;                    // 0x18
    KeyCurveKey keys[1];            // 0x1C
};
OFFSET_CHECK(KeyCurve, keys, 0x1C);

// Reads a KeyCurve in increasing time, see KeyCurveReader__Evaluate.
struct KeyCurveReader {
    GP(KeyCurve) curve;
    GP(KeyCurveKey) key;            // 0x04, start of the current segment
    F32 times[10];                  // 0x08, time at u = 0, 1/9 .. 1 of the segment
    S32 timeIndex;                  // 0x30
    S32 timesValid;                 // 0x34

    KeyCurveKey* NextKey() { return key + 1; }
};
SIZE_CHECK(KeyCurveReader, 0x38);

extern "C" {
extern GP(PathManager) gPathMgr;
extern S32 gPathProfilerSection;            // profiler section of the path queries
extern GP(PathDataTable) gLevelPaths;  // paths of the level, for PathManager__LoadPaths
}

#endif
