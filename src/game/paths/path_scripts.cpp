// Script natives that find the paths of the level and points on them. Scripts hold a path as its address.
#define OWNS_8000FE0C
#include "game/functions.h"
#include "game/path.h"
#include "game/script.h"

extern "C" {
PathManager* GetPathManager() asm("GetPathMgr");
int GetGroupMask(PathManager* paths, const char* group) asm("PathManager__GetGroupMask");
Path* FindPath(PathManager* paths, const char* name, int groupMask) asm("PathManager__FindPath");
Path* FindNearestPath(PathManager* paths, Vec3f* pos, int groupMask) asm("PathManager__FindNearestPath");
}

extern "C" {
// Arguments: the name of the path, that of its group, and a number that is not used.
void GetSplinePath(ts_Actor* ts, int thread) {
    int owned;      // of the second string only, but it decides about both
    char* name = ts_PopString(ts, thread, &owned);
    char* group = ts_PopString(ts, thread, &owned);
    ts_PopInt(ts, thread);
    PathManager* paths = GetPathManager();
    Path* path = FindPath(paths, name, GetGroupMask(GetPathManager(), group));
    if (owned) {
        if (name) delete[] name;
        if (group) delete[] group;
    }
    ts_PushInt(ts, thread, (int)path);
}

void DisableSplinePath(ts_Actor* ts, int thread) {
    Path* path = (Path*)ts_PopInt(ts, thread);
    path->disabled = ts_PopInt(ts, thread) ? 1 : 0;
}

// The path of a group that is nearest to a point.
void GetNearestPath(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    int owned;
    char* group = ts_PopString(ts, thread, &owned);
    Vec3f pos(x, y, z);
    PathManager* paths = GetPathManager();
    ts_PushInt(ts, thread, (int)FindNearestPath(paths, &pos, GetGroupMask(GetPathManager(), group)));
    if (owned && group) delete[] group;
}

// The place on a path that is nearest to a point: 0 at its start, 1 at its end.
void GetPathTNearestPoint(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    float distance = path->GetNearestDistance(Vec3f(x, y, z));
    ts_PushFloat(ts, thread, distance / CPath__GetLength(path));
}

void GetPathDistanceFromT(ts_Actor* ts, int thread) {
    float t = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, t * CPath__GetLength((Path*)ts_PopInt(ts, thread)));
}

void GetPathPointFromDistance(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    Vec3f point = path->EvaluateAtDistance(distance);
    Vec3f* p = &point;
    float x = p->x, y = p->y, z = p->z;
    ts_PushFloat(ts, thread, x);
    ts_PushFloat(ts, thread, y);
    ts_PushFloat(ts, thread, z);
}

// For a path A<name><number> the path B<name>, or the path itself if there is none.
void GetBPathForAPath(ts_Actor* ts, int thread) {
    Path* path = (Path*)ts_PopInt(ts, thread);
    Path* other = 0;
    if (path->name[0] == 'A') {
        char name[100];
        strncpy(name, path->name, 99);
        name[99] = 0;
        int last = strlen(name) - 1;
        while ((U8)(name[last] - '0') <= 9) name[last--] = 0;
        name[0] = 'B';
        other = FindPath(GetPathManager(), name, PathManager::kAllGroups);
    }
    if (!other) other = path;
    ts_PushInt(ts, thread, (int)other);
}
}
