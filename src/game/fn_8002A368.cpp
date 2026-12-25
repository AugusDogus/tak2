#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopString(void*, void*, S32*);
int fn_80214620(void*, int);             // camera mode switch
char* CameraList_Find(void*, int);           // camera mode object
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset
int GetPathMgr(void);

int PathManager__FindPath(int, const char*, int);
int fn_8020E6CC(void*, void*);
int fn_8026F560(int, void*);
}
struct Mtx44 { F32 m[16]; };
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct CamMode {
    char pad[0xc];
    virtual void v0();
    virtual void GetMatrix(Mtx44* out);   // +0x10
};

// Script (curve): set the named curve's transform from the player camera's look-at matrix.
extern "C" void DreamTower__MoveSplineToCamera(char* a, void* b) {
    int own = 0;
    char* name = ts_PopString(a, b, &own);
    int c = PathManager__FindPath(GetPathMgr(), name, -1);
    char* p = ((Globals*)gWorld)->Get(0);
    Mtx44 M, N;
    ((CamMode*)CameraList_Find(F(char*, p, 0x5bc4) + 0x70, 6))->GetMatrix(&M);
    fn_8020E6CC(&M, &N);
    fn_8026F560(c, &N);
}
