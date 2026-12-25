// The base of all paths, the groups that paths are sorted into by the start of their name, and the manager of the paths of a level.
#include "game/functions.h"
#include "math/geom.h"
#include "game/path.h"
#include "game/string.h"
#include "game/variables.h"

// Profiler section of the path queries, -1 for none
S32 gPathProfilerSection = -1;
// Paths of the level, for PathManager__LoadPaths
GP(PathDataTable) gLevelPaths = 0;

// Bounds of the knots of all paths created so far, and the square around them; gPathsSquareOffset moves the middle of the shorter side to
// that of the longer one. Nothing else in the game reads these.
F32 gPathsMaxX = -1e38f;
F32 gPathsMinX = 1e38f;
F32 gPathsMaxZ = -1e38f;
F32 gPathsMinZ = 1e38f;
F32 gPathsSquareEnd = -1e38f;       // end of the longer side
F32 gPathsSquareStart = 1e38f;      // start of the longer side
Vec3f gPathsSquareOffset(0.0f, 0.0f, 0.0f);

// Switches of PathManager__DebugDraw, in the console section "paths"
static S32 gDrawPathSegments = 0;       // drawSegments
static S32 gDrawPathSplines = 0;        // drawSplines
static F32 gPathArcLength = 0.25f;      // arcLength, step of drawSplines
static S32 gDrawPathGroups[PathManager::kMaxGroups] = {     // Path0 .. Path31: draw this group
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};
static GP(char) gDrawOnlyPaths[1] = { 0 };      // names of the only paths to draw, no limit if the first is 0; never set

GP(PathManager) gPathMgr;
// No code uses these; their owner is a guess, the next units are copied_bezier_path and models.
static S32 sUnusedPath1, sUnusedPath2, sUnusedPath3;

// ---- Path ----

Path::Path(const char* pathName)
{
    name = new char[strlen(pathName) + 1];
    strcpy(name, pathName);
    flags = kPathOwnsName;
    length = 0.0f;
    disabled = 0;
    measureHeight = 0;
}

Path::~Path()
{
    if (name) {
        if (flags & kPathOwnsName) delete[] name;
    }
}

extern "C" {
float CPath__GetLength(Path* self) { return self->length; }

// Nonzero if the end of the path is joined to its start.
int Path__IsClosed(Path* self) { return ((S32)self->flags >> 1) & 1; }

void Path__SetMeasureHeight(Path* self, int measureHeight) { self->measureHeight = measureHeight; }

float Path__DistanceSquared(Path* self, const Vec3f* a, const Vec3f* b)
{
    Vec3f d;
    Vec3f& r = d;
    d.x = b->x - a->x;
    r.y = b->y - a->y;
    r.z = b->z - a->z;
    if (!self->measureHeight) r.y = 0.0f;
    float y = r.y;
    float z = r.z;
    return d.x * d.x + y * y + z * z;
}

// Squared distance from p to the segment a..b. `along` receives the place on the segment that is nearest to p, 0 at a and 1 at b;
// it is not limited to that range.
float Path__DistanceSquaredToSegment(Path* self, const Vec3f* p, const Vec3f* a, const Vec3f* b, F32* along)
{
    Vec3f ab = *b - *a;
    Vec3f& side = ab;
    const float zero = 0.0f;
    Vec3f ap = *p - *a;
    if (!self->measureHeight) {
        side.y = zero;
        ap.y = zero;
    }
    float num = Dot(ap, ab);
    float den = LenSq(ab);
    float t;
    if (Abs(den) < 0.0000001f) t = zero;
    else t = num / den;
    if (t < 0.0f) {
        if (along) *along = t;
        return LenSq(ap);
    }
    if (t > 1.0f) {
        Vec3f bp = *p - *b;
        if (!self->measureHeight) SetY(bp, 0.0f);
        if (along) *along = t;
        return LenSq(bp);
    }
    Vec3f nearest = ab * t + *a;
    Vec3f d = *p - nearest;
    if (!self->measureHeight) d.y = 0.0f;
    if (along) *along = t;
    return LenSq(d);
}
}

// Compares two names without regard to case up to the end of the shorter one: 0 if one starts with the other.
extern "C" int Path__ComparePrefix(const char* a, const char* b)
{
    while (*a && *b) {
        if (ToLower(*a) != ToLower(*b)) return *b - *a;
        a++;
        b++;
    }
    return 0;
}

// ---- PathManager ----

PathManager::PathManager()
{
    unk_004 = 0;
    for (int i = 0; i < kMaxGroups; i++) groups[i] = 0;
    circuit = 0;
    PathManager__AddGroup(this, "CIRCUIT", kCircuitGroup, kPathKindBezier);
    unk_088 = -1;
    unk_08C = 0;
    unk_090 = 0;
    unk_094 = 0;
}

PathManager::~PathManager()
{
    for (int i = 0; i < kMaxGroups; i++) {
        PathGroup* group = groups[i];
        if (group) delete group;
    }
    if (circuit) delete circuit;
}

static inline GP(PathGroup)& Slot(GP(PathGroup)* groups, int i) { return groups[i]; }

extern "C" {
// Creates the path manager.
void PathManager__CreateInstance() { gPathMgr = new PathManager; }

PathManager* GetPathMgr() { return gPathMgr; }

void PathManager__DestroyInstance()
{
    if (gPathMgr) delete gPathMgr;
    gPathMgr = 0;
}

// Adds a group for the paths whose names start with `name`. Fails (0) if a group with a bit of `mask` exists, for the kind -1, and
// if all places are taken.
int PathManager__AddGroup(PathManager* self, const char* name, unsigned mask, int kind)
{
    int slot = -1;
    for (int i = 0; i < PathManager::kMaxGroups; i++) {
        if (self->groups[i]) {
            if (self->groups[i]->mask & mask) return 0;
        }
    }
    if (kind == -1) return 0;
    int i = 0;
    int first = 0;
    if (self->groups[first] == 0) slot = 0;
    else {
        do {
            i++;
            if (i >= PathManager::kMaxGroups) break;
            if (self->groups[i] == 0) slot = i;
        } while (self->groups[i] != 0);
    }
    if (slot == -1) return 0;
    Slot(self->groups, slot) = new PathGroup(name, mask, kind);
    return 1;
}

// The first group that the path `name` belongs to.
PathGroup* PathManager__FindGroup(PathManager* self, const char* name)
{
    for (int i = 0; i < PathManager::kMaxGroups; i++) {
        if (self->groups[i]) {
            if (!Path__ComparePrefix(name, self->groups[i]->name)) return self->groups[i];
        }
    }
    return 0;
}

// The mask of a group. The group must exist.
int PathManager__GetGroupMask(PathManager* self, const char* name) { return PathManager__FindGroup(self, name)->mask; }

// Creates the paths of a level and the console variables that show them. Returns 0 if a path has no group; the text for that case is
// made but not printed.
int PathManager__LoadPaths(PathManager* self, PathDataTable* table)
{
    int ok = 1;
    if (!table) return 0;
    char buf[100];
    int i;
    for (i = 0; i < table->count; i++) {
        PathData* data = table->items[i];
        PathGroup* group = PathManager__FindGroup(self, data->name);
        if (group) {
            PathGroup__AddPath(group, data, self->circuit);
            if (group->mask == PathManager::kCircuitGroup) self->circuit = new BezierPath(data->name, data->points, data->pointCount, 0);
        } else {
            sprintf(buf, "No path group registered for %s\n", data->name);
            ok = 0;
        }
    }
    for (i = 0; i < PathManager::kMaxGroups; i++) {
        sprintf(buf, "Path%d", i);
        VarBool__Create(gConsole, "paths", buf, &gDrawPathGroups[i], 0, -1, 0);
    }
    CConsole__BindFloat(1.0f, gConsole, "paths", "arcLength", &gPathArcLength, 0, 0, -1, 0);
    VarBool__Create(gConsole, "paths", "drawSplines", &gDrawPathSplines, 0, -1, 0);
    VarBool__Create(gConsole, "paths", "drawSegments", &gDrawPathSegments, 0, -1, 0);
    return ok;
}

// The path with this name (in any case) in the groups of the mask.
Path* PathManager__FindPath(PathManager* self, const char* name, int groupMask)
{
    for (int i = 0; i < PathManager::kMaxGroups; i++) {
        PathGroup* group = self->groups[i];
        if (group && (groupMask & group->mask)) {
            for (PathNode* node = group->paths; node; node = node->next) {
                if (!strcasecmp(name, node->path->name)) return node->path;
            }
        }
    }
    return 0;
}

// The mask of the group that holds a path, 0 if there is none.
int PathManager__GetMaskOfPath(PathManager* self, Path* path)
{
    if (path) {
        for (int i = 0; i < PathManager::kMaxGroups; i++) {
            if (self->groups[i]) {
                for (PathNode* node = self->groups[i]->paths; node; node = node->next) {
                    if (path == node->path) return self->groups[i]->mask;
                }
            }
        }
    }
    return 0;
}

// The path list of the first group whose first path has a name that starts with `name`.
PathNode* PathManager__FindFirstPath(PathManager* self, const char* name)
{
    for (int i = 0; i < PathManager::kMaxGroups; i++) {
        PathGroup* group = self->groups[i];
        if (group) {
            PathNode* node = group->paths;
            if (node) {
                if (!Path__ComparePrefix(name, node->path->name)) return node;
            }
        }
    }
    return 0;
}

// The path nearest to a point, among those that are not disabled in the groups of the mask.
Path* PathManager__FindNearestPath(PathManager* self, const Vec3f* pos, int groupMask)
{
    float best = 1e38f;
    Path* nearest = 0;
    for (int i = 0; i < PathManager::kMaxGroups; i++) {
        PathGroup* group = self->groups[i];
        if (group && (groupMask & group->mask)) {
            for (PathNode* node = group->paths; node; node = node->next) {
                if (node->path->disabled == 0) {
                    float distance = node->path->GetDistanceAtPoint(*pos);
                    if (distance < best) {
                        nearest = node->path;
                        best = distance;
                    }
                }
            }
        }
    }
    return nearest;
}

// Sets Path::measureHeight of all paths in the groups of the mask.
void PathManager__SetMeasureHeight(PathManager* self, int measureHeight, int groupMask)
{
    for (int i = 0; i < PathManager::kMaxGroups; i++) {
        PathGroup* group = self->groups[i];
        if (group && (groupMask & group->mask)) {
            for (PathNode* node = group->paths; node; node = node->next) Path__SetMeasureHeight(node->path, measureHeight);
        }
    }
}

}

// ---- PathGroup ----

PathGroup::PathGroup(const char* groupName, unsigned groupMask, int pathKind)
{
    char* copy = new char[strlen(groupName) + 1];
    strcpy(copy, groupName);
    name = copy;
    mask = groupMask;
    kind = pathKind;
    paths = 0;
}

// Deletes the paths of the group too.
PathGroup::~PathGroup()
{
    if (name) delete[] name;
    PathNode* node = paths;
    while (node) {
        Path* path = node->path;
        PathNode* next = node->next;
        if (path) delete path;
        delete node;
        node = next;
    }
}

extern "C" {
// Creates a path of the kind of the group from its record in the level file.
void PathGroup__AddPath(PathGroup* self, PathData* data, SplinePath* track)
{
    Path* path = 0;
    switch ((unsigned)self->kind) {
    case kPathKindTrack: path = new TrackPath(data->name, data->points, data->pointCount, track); break;
    case kPathKindBezier: path = new BezierPath(data->name, data->points, data->pointCount, 0); break;
    case kPathKindCopied: path = new CopiedBezierPath(data->name, data->points, data->pointCount, 0); break;
    default: break;
    }
    PathNode* node = new PathNode;
    node->path = path;
    node->next = self->paths;
    self->paths = node;
}

// Draws the paths of the groups that are switched on in the console section "paths".
void PathManager__DebugDraw(PathManager* self)
{
    if (gDrawPathSegments || gDrawPathSplines) {
        for (int i = 0; i < PathManager::kMaxGroups; i++) {
            if (self->groups[i] && gDrawPathGroups[i]) {
                for (PathNode* node = self->groups[i]->paths; node; node = node->next) {
                    bool draw = true;
                    if (gDrawOnlyPaths[0]) {
                        draw = false;
                        for (unsigned j = 0; j < sizeof(gDrawOnlyPaths) / sizeof(gDrawOnlyPaths[0]); j++) {
                            if (gDrawOnlyPaths[j] && !strcasecmp(gDrawOnlyPaths[j], node->path->name)) {
                                draw = true;
                                break;
                            }
                        }
                    }
                    if (draw) {
                        if (gDrawPathSegments) ((SplinePath*)node->path)->SplinePath::DebugDraw();
                        if (gDrawPathSplines) ((BezierPath*)node->path)->BezierPath::DebugDrawCurve(gPathArcLength);
                    }
                }
            }
        }
    }
}
}
