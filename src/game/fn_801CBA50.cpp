// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
char* fn_80274F60(int id, const char* name, void* h, int z);
char* fn_801CBB68(void* self, char* tbl, const char* name);
int fn_80190C20(const char* a, const char* b);   // strcmp
}
struct Node { GP(char) obj; char pad[0x10]; GP(Node) next; };
struct Globals {
    char pad[0x14];
    GP(Node) first;
    // The node after n; the first one when n is null.
    Node* Next(Node* n) {
        if (n) return n->next;
        return first;
    }
};
extern "C" GP(Globals) lbl_80405778;
// Look up the entry called `name` in this object's table, then in its children's tables, and finally (when deep is set) among the global objects.
extern "C" char* fn_801CBA50(char* o, const char* name, const char* kind, int deep)
{
    char* t = fn_80274F60(0x60, kind, PORT_F(char*, o, 0x10), 0);
    if (t) {
        char* r = fn_801CBB68(o, t, name);
        if (r) return r;
    }
    for (char* c = PORT_F(char*, o, 0x114); c; c = PORT_F(char*, c, 4)) {
        t = fn_80274F60(0x60, kind, PORT_F(char*, c, 0xc), 0);
        if (t) {
            char* r = fn_801CBB68(o, t, name);
            if (r) return r;
        }
    }
    if (deep) {
        for (Node* n = lbl_80405778->first; n; n = lbl_80405778->Next(n)) {
            if (fn_80190C20(name, PORT_F(char*, PORT_F(char*, n->obj, 0x80), 0x94) + 0x20) == 0) return PORT_F(char*, n->obj, 0x80);
        }
    }
    return 0;
}
