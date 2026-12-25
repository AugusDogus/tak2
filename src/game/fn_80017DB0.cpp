extern "C" { extern char* gCameraMgr; int CameraList_Find(char* p, int n); void fn_800FC350(void); }
extern "C" void Camera__FollowCamReset(void) { CameraList_Find(gCameraMgr + 0x70, 0xa); fn_800FC350(); }
