#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
char* CameraList_Find(void*, int);           // camera mode object by id

}

// Script (object): clear flag 0x02000000 (+0x10).
extern "C" void Protagonist__ClearCategoryNoSupport(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(unsigned, o, 0x10) &= ~0x2000000;
}
