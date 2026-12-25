#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj { virtual ~Obj(); };
extern "C" {
extern char lbl_80373448[];             // HUD vtable
extern char lbl_80379288[];             // base vtable
void fn_80055840(void*, int);
void fn_800554B4(void*, int);
void fn_80054A0C(void*, int);
void Heap_Delete(void*);                // operator delete
}

// HUD destructor.
extern "C" void fn_80052D04(char* h, int flag) {
    F(char*, h, 0xa8) = lbl_80373448;
    delete F(Obj*, h, 0x110);
    fn_80055840(h + 0x549c, 2);
    fn_800554B4(h + 0x516c, 2);
    fn_80054A0C(h + 0x15c, 2);
    F(char*, h, 0xa8) = lbl_80379288;
    if (flag & 1) Heap_Delete(h);
}
