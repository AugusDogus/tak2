#include "port/types.h"
extern "C" {
char* dblFindSection(int id, const char* name, void* h, int z);
char* Instance__FindInArrayByName(void* self, char* tbl, const char* name);
int strcasecmp(const char* a, const char* b);   // strcmp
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
extern "C" GP(Globals) gActorMgr;
// Look up the entry called `name` in this object's table, then in its children's tables, and finally (when deep is set) among the global objects.
extern "C" char* fn_801CBA50(char* o, const char* name, const char* kind, int deep)
{
    char* t = dblFindSection(0x60, kind, PORT_F(char*, o, 0x10), 0);
    if (t) {
        char* r = Instance__FindInArrayByName(o, t, name);
        if (r) return r;
    }
    for (char* c = PORT_F(char*, o, 0x114); c; c = PORT_F(char*, c, 4)) {
        t = dblFindSection(0x60, kind, PORT_F(char*, c, 0xc), 0);
        if (t) {
            char* r = Instance__FindInArrayByName(o, t, name);
            if (r) return r;
        }
    }
    if (deep) {
        for (Node* n = gActorMgr->first; n; n = gActorMgr->Next(n)) {
            if (strcasecmp(name, PORT_F(char*, PORT_F(char*, n->obj, 0x80), 0x94) + 0x20) == 0) return PORT_F(char*, n->obj, 0x80);
        }
    }
    return 0;
}
