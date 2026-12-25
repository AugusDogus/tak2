extern "C" {
extern char* gCameraMgr;              // camera
float ts_PopFloat(void*, void*);
char* CameraList_Find(void*, int);          // camera mode object by id
void fn_800FED0C(void*, int);
void fn_800FE91C(void*, int, float);
}

// Script (f): adjust camera mode 0xa with f, then fn_800FED0C(mode, 1).
extern "C" void Camera__SetFollowCamFocusHeight(char* a, void* b) {
    float f = ts_PopFloat(a, b);
    char* c = CameraList_Find(gCameraMgr + 0x70, 0xa);
    fn_800FE91C(c, 0, f);
    fn_800FED0C(c, 1);
}
