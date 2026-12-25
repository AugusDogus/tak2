#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
void* CameraList_Find(void*, int);          // camera mode object by id

void fn_80103000(void*, int);
}

// Script (v): fn_80103000(camera 0 mode 13, v).
extern "C" void Camera__UserCamStart(char* a, void* b) {
    void* m = CameraList_Find(gCameraMgr + 0x70, 0xd);
    fn_80103000(m, ts_PopInt(a, b));
}
