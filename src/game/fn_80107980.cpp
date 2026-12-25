#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
struct Path;
int strcpy(char*, const char*);    // strcpy
char* GetPathMgr(void);                 // path manager
int fn_8026C1CC(char*, const char*);     // group id by name
Path* PathManager__FindPath(char*, const char*, int);   // path by name in a group
int fn_8026C43C(char*, Path*);           // group of a path
Path* PathManager__FindNearestPath(char*, Vec3f*, int);   // in a2=3   nearest path of a group mask
}
struct Path {
    char pad[0x14];
    VS1(a)
    virtual Vec3f At(float t);           // 1
    VS1(b)
    virtual float Nearest(Vec3f* p);     // 3
};
struct Obj { char pad[0x28]; Vec3f pos; Vec3f Pos() { return pos; } };
// Camera rail lookup: the point on the rail named by cfg (+8; lead distance +0xc) nearest to the target's
// position (obj +0x28). The rail groups "A<name>" and "<name>" are searched; a hit on an "A" rail switches to its
// "B" twin (same name with a B prefix) when that exists. Without a rail the position itself is returned.
extern "C" Vec3f fn_80107980(char* cfg, char* obj)
{
    char name[0x68];
    char* mgr = GetPathMgr();
    Path* alt = 0;
    strcpy(name + 1, F(GP(char), cfg, 8));
    name[0] = 'A';
    int idA = fn_8026C1CC(mgr, name);
    name[0] = 'B';
    int idB = fn_8026C1CC(mgr, name);
    int idN = fn_8026C1CC(mgr, F(GP(char), cfg, 8));
    Vec3f p = ((Obj*)obj)->Pos();
    Vec3f q = p;
    Path* path = PathManager__FindNearestPath(mgr, &q, idA | idN);
    if (path == 0) return p;
    if (fn_8026C43C(mgr, path) == idA) {
        strcpy(name, F(GP(char), path, 4));
        name[0] = 'B';
        alt = PathManager__FindPath(mgr, name, idB);
    }
    if (alt == 0) alt = path;
    q = p;
    float t = alt->Nearest(&q);
    return alt->At(t + F(F32, cfg, 0xc));
}
