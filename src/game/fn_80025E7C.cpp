extern "C" { extern char* gCameraMgr; int CameraList_Find(char* p, int n); void fn_8010329C(void); }
extern "C" void Camera__UserCamEnd(void) { CameraList_Find(gCameraMgr + 0x70, 0xd); fn_8010329C(); }
