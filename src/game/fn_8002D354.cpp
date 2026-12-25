#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern F32 lbl_80347450[];
char* CameraList_Find(void*, int);           // camera mode object by id
int fn_8000FC28(void* dst, void* src);  // copy constructor (0x110-byte camera setup)
void fn_800FE834(char*, void*, float);
}
struct CamSetup { char d[0x110]; F32 blend; char pad[0x1c]; };
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: flag the player (+0x1dc |= 2) and blend its camera's mode 10 back over 5 seconds.
// (A copy of the player's camera setup is built and adjusted but not used.)
extern "C" void Avatar__SetTrampBounceCamera(void) {
    char* p = Player0();
    F(unsigned, p, 0x1dc) |= 2;
    char* m = CameraList_Find(F(char*, p, 0x5bc4) + 0x70, 10);
    CamSetup s;
    fn_8000FC28(&s, F(char*, p, 0x438) + 0x10d4);
    s.blend = F(float, m, 0x164);
    fn_800FE834(m, 0, lbl_80347450[0]);
}
