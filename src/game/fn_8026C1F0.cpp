#include "port/types.h"
struct Id { char pad[0x40]; S32 f40; char pad2[4]; char nm[1]; };
struct Lst { U16 n; S16 pad; GP(Id) ids[1]; };
struct Node { S32 a; S32 b; };
struct O { GP(void) head; };
extern "C" {
extern GP(void) gConsole;
extern S32 lbl_803A8BF8[];
extern S32 lbl_804057D8;
extern S32 lbl_804057D4;
extern S32 lbl_804057D0;
Node* PathManager__FindGroup(O*, Id*);
void PathGroup__AddPath(Node*, Id*, void*);
void* fn_8026E740(void*, Id*, char*, int, int);
int sprintf(char*, const char*, ...);
int VarBool__Create(void*, const char*, const char*, S32*, int, int, int);
int CConsole_BindFloat(float, void*, const char*, const char*, S32*, int, int, int, int);
}
extern "C" void* __builtin_new(unsigned);
extern "C" int fn_8026C1F0(O* o, Lst* l)
{
    int ok = 1;
    if (!l)
        return 0;
    char buf[100];
    int i;
    for (i = 0; i < l->n; i++) {
        Id* id = l->ids[i];
        Node* n = PathManager__FindGroup(o, id);
        if (n) {
            PathGroup__AddPath(n, id, o->head);
            if (n->b == (int)0x80000000)
                o->head = fn_8026E740(__builtin_new(0x78), id, id->nm, id->f40, 0);
        } else {
            sprintf(buf, "No path group registered for %s\n", id);
            ok = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        sprintf(buf, "Path%d", i);
        VarBool__Create(gConsole, "paths", buf, &lbl_803A8BF8[i], 0, -1, 0);
    }
    CConsole_BindFloat(1.0f, gConsole, "paths", "arcLength", &lbl_804057D8, 0, 0, -1, 0);
    VarBool__Create(gConsole, "paths", "drawSplines", &lbl_804057D4, 0, -1, 0);
    VarBool__Create(gConsole, "paths", "drawSegments", &lbl_804057D0, 0, -1, 0);
    return ok;
}
