// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void Heap_Delete(void*);
void Heap_DeleteArray(void*);
void SceneMgr__DetachInstance(void*, int);
int RenderInstance__FreeInstanceData(void*);
void RenderInstance__ReleaseRuntimeData(void*);
}
extern "C" void SecondaryModelSet__Destroy(void *arg0, int arg1) {
    int i = 0;
    int off;
    void *obj;
    void *vt;
    if (i < PORT_F(S32, arg0, 4)) {
        off = 0;
        do {
            SceneMgr__DetachInstance(PORT_F(GP(char), arg0, 0xC) + off, 0);
            RenderInstance__FreeInstanceData((void*)(off + PORT_F(S32, arg0, 0xC)));
            RenderInstance__ReleaseRuntimeData((void*)(off + PORT_F(S32, arg0, 0xC)));
            Heap_Delete(PORT_F(GP(void), (void*)(off + PORT_F(S32, arg0, 0xC)), 0x94));
            obj = PORT_F(GP(void), (void*)(off + PORT_F(S32, arg0, 0xC)), 0x78);
            if (obj != 0) {
                vt = PORT_F(GP(void), obj, 0);
                (*(void (**)(void*, int))((char*)(vt) + (0xC)))((char*)obj + PORT_F(S16, vt, 8), 3);
            }
            i += 1;
            off += 176;
        } while (i < PORT_F(S32, arg0, 4));
    }
    if (PORT_F(GP(void), arg0, 0xC) != 0) {
        Heap_DeleteArray(PORT_F(GP(void), arg0, 0xC));
    }
    if (arg1 & 1) {
        Heap_Delete(arg0);
    }
}
