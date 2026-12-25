#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, int*);
char* CameraList_Find(void*, int);           // camera mode object by id

extern float lbl_803473C8[];
extern char lbl_803473AC[], lbl_803473BC[];
void ts_SetVarFloat(void*, int, const char*, float);
void fn_80104B8C(void*, float, float);
}

// Script (object, a, b, c): store a and b as the object's script variables (when nonzero) and
// fn_80104B8C(camera 0 mode 13, a, c).
extern "C" void Camera__UserCamFrontChangeProperties(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    if (x != -1000.0f) ts_SetVarFloat(F(void*, o, 0x80), 3, lbl_803473AC, x);
    if (y != -1000.0f) ts_SetVarFloat(F(void*, o, 0x80), 3, lbl_803473BC, y);
    fn_80104B8C(CameraList_Find(gCameraMgr + 0x70, 0xd), x, z);
}
