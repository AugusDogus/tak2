#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gEvents[];
extern float lbl_80406F8C;
extern const float lbl_80354A70[];
void fn_80119448(char*);
int fn_8011E6B0(char*, int);
void CEventDispatcher_Send(char*, int, int, char*, int);
void MathUtil__OffsetPointXZByAngle(float, float, Vec3f*, Vec3f*);
}
// Pickup: give the item to the owner (inventory at +0x5bfc); on success announce it and push the
// owner 2 units along its heading (the 2.0 constant stays extern: lbl_80354A70 carries trailing data).
extern "C" void fn_8007CEFC(char* o, void* a, void* b, int item)
{
    char* p = F(char*, o, 0x374);
    fn_80119448(p);
    if (item && fn_8011E6B0(p + 0x5bfc, item)) {
        F(int, p, 0x6744) = item;
        CEventDispatcher_Send(gEvents, 0x100cc, item, o, 0);
        Vec3f c = F(Vec3f, p, 0x34);
        MathUtil__OffsetPointXZByAngle(F(float, p, 0x36c) * lbl_80406F8C, lbl_80354A70[0], &F(Vec3f, p, 0x34), &c);
    }
}
