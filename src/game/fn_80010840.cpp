#include "port/types.h"
extern "C" {
char* ts_PopActor(void*, void*, int);  // script object argument
char* ts_PopString(void*, void*, S32*);
int ts_PopInt(void*, void*);
int CActor_GetBoneMatrix(void* actor, const char* name, unsigned char* node);
void fn_8023BD50(void* actor, int node, int hidden);
}

// Script (object, node name, on): show (on == 1) or hide a node of the object.
extern "C" void Actor__HideBone(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int own;
    char* name = ts_PopString(a, b, &own);
    int on = ts_PopInt(a, b) == 1;
    unsigned char node;
    CActor_GetBoneMatrix(o, name, &node);
    fn_8023BD50(o, node, !on);
    if (own && name) delete[] name;
}
