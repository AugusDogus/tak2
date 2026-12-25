#include "port/types.h"
struct Obj { char a[0x34]; F32 pos[3]; F32 rot[16]; GP(char) ent; char b[0x3f4 - 0x84]; GP(char) fx; };
extern "C" {
extern GP(char) gShadows;
char* Render__CreateProjectedObject(void* g, int a, void* p, void* r, float f1, float f2, void* e, int b, int c, float f3, float f4, float f5, float f6, float f7);
int fn_802E8454(void* g, char* h, float f);
}
// Creates the effect handle for the object (+0x3f4) and starts it.
extern "C" void fn_8020B538(Obj* o, float a, float b)
{
    o->fx = Render__CreateProjectedObject(gShadows, 0, o->pos, o->rot, a, b, o->ent + 0x8c, 0, 0, 1.0f, 10.0f, 20.0f, 0.5f, 0.05f);
    fn_802E8454(gShadows, o->fx, 0.8f);
}
