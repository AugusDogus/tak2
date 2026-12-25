extern "C" { extern char* gCameraMgr; int CameraList_Find(char* p, int n); void fn_800051B0(void); }
extern "C" void Camera__StickCamStart(void) { CameraList_Find(gCameraMgr + 0x70, 0x10); fn_800051B0(); }
