#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#include "game/array.h"
extern "C" {
int fn_80190E70(const char* s);   // strlen
int fn_80190EDC(const char* a, const char* b, int n);   // strncmp
char* fn_80274F60(int id, const char* kind, void* h, int z);
int fn_801CBDF4(void* self, Array<GP(char)>* arr, char* tbl, const char* name, int n);
}
struct Actor { char p0[0x80]; GP(char) model; };
struct Node { GP(Actor) actor; char p4[0x10]; GP(Node) next; };
struct World {
    char p0[0x14];
    GP(Node) first;                      // +0x14
    Node* Next(Node* n) { if (n) return n->next; return first; }
};
extern "C" GP(World) lbl_80405778;
// Collect into arr every entry whose name starts with `name` from the tables of this object and its children and, when deep is set, from the global objects. Returns the count.
extern "C" int fn_801CBBE8(char* o, Array<GP(char)>* arr, const char* name, const char* kind, int deep)
{
    int n = fn_80190E70(name);
    int count = 0;
    char* t = fn_80274F60(0x60, kind, PORT_F(char*, o, 0x10), 0);
    if (t) count = fn_801CBDF4(o, arr, t, name, n);
    for (char* c = PORT_F(char*, o, 0x114); c; c = PORT_F(char*, c, 4)) {
        t = fn_80274F60(0x60, kind, PORT_F(char*, c, 0xc), 0);
        if (t) count += fn_801CBDF4(o, arr, t, name, n);
    }
    if (deep) {
        for (Node* x = lbl_80405778->Next(0); x; x = lbl_80405778->Next(x)) {
            if (fn_80190EDC(name, PORT_F(char*, x->actor->model, 0x94) + 0x20, n) == 0) {
                count++;
                char* te = x->actor->model;
                arr->Add(te);
            }
        }
    }
    return count;
}
