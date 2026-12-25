extern "C" {
extern char* gCameraMgr;              // camera
float ts_PopFloat(void*, void*);
char* CameraList_Find(void*, int);          // camera mode object by id
void fn_800FED0C(void*, int);
extern float lbl_80346770[];
void fn_800FE714(void*, int, float, float);
}

// Script (f): adjust camera mode 0xa with f, then fn_800FED0C(mode, 1).
extern "C" void Camera__SetFollowCamDist(char* a, void* b) {
    float f = ts_PopFloat(a, b);
    char* c = CameraList_Find(gCameraMgr + 0x70, 0xa);
    fn_800FE714(c, 0, f, lbl_80346770[0]);
    fn_800FED0C(c, 1);
}
