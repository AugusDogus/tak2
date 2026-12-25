#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gCameraMgr;              // camera
extern char* gWorld;              // game globals
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
char* CameraList_Find(void*, int);          // camera mode object by id
void fn_80103000(void*, int);
void fn_80103444(void*, int);
void fn_80103520(void*, void*);
void fn_8010329C(void*);
void fn_80066AC8(void*, int);
}

// Script (on, v, object, notify): start (on) or stop camera mode 0xd on the object; with
// notify == 1 also toggle fn_80066AC8.
extern "C" void Camera__CutTarget(char* a, void* b) {
    int on = ts_PopInt(a, b);
    int v = ts_PopInt(a, b);
    char* o = ts_PopActor(a, b, 0);
    int notify = ts_PopInt(a, b) == 1;
    char* c = CameraList_Find(gCameraMgr + 0x70, 0xd);
    if (on) {
        fn_80103000(c, 2);
        fn_80103444(c, v);
        fn_80103520(c, o + 0x34);
        if (notify) fn_80066AC8(gWorld, 0);
    } else {
        fn_8010329C(c);
        if (notify) fn_80066AC8(gWorld, 1);
    }
}
