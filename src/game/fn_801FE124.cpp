#include "port/types.h"
#include "game/obja0.h"
// Runs the update sequence (slots 10, 9, 6, 7); returns 1.
extern "C" int fn_801FE124(char* o, float f)
{
    ObjA0* a = (ObjA0*)o;
    a->V10();
    a->V9(f);
    Vec3f v = a->GetV();
    a->V7();
    return 1;
}
