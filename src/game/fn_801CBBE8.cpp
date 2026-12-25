#include "port/types.h"
#include "game/array.h"
extern "C" {
int strlen(const char* s);   // strlen
int strncasecmp(const char* a, const char* b, int n);   // strncmp
char* dblFindSection(int id, const char* kind, void* h, int z);
int fn_801CBDF4(void* self, Array<GP(char)>* arr, char* tbl, const char* name, int n);
}
struct Actor { char p0[0x80]; GP(char) model; };
struct Node { GP(Actor) actor; char p4[0x10]; GP(Node) next; };
struct World {
    char p0[0x14];
    GP(Node) first;                      // +0x14
    Node* Next(Node* n) { if (n) return n->next; return first; }
};
extern "C" GP(World) gActorMgr;
// Collect into arr every entry whose name starts with `name` from the tables of this object and its children and, when deep is set, from the global objects. Returns the count.
extern "C" int fn_801CBBE8(char* o, Array<GP(char)>* arr, const char* name, const char* kind, int deep)
{
    int n = strlen(name);
    int count = 0;
    char* t = dblFindSection(0x60, kind, PORT_F(char*, o, 0x10), 0);
    if (t) count = fn_801CBDF4(o, arr, t, name, n);
    for (char* c = PORT_F(char*, o, 0x114); c; c = PORT_F(char*, c, 4)) {
        t = dblFindSection(0x60, kind, PORT_F(char*, c, 0xc), 0);
        if (t) count += fn_801CBDF4(o, arr, t, name, n);
    }
    if (deep) {
        for (Node* x = gActorMgr->Next(0); x; x = gActorMgr->Next(x)) {
            if (strncasecmp(name, PORT_F(char*, x->actor->model, 0x94) + 0x20, n) == 0) {
                count++;
                char* te = x->actor->model;
                arr->Add(te);
            }
        }
    }
    return count;
}
