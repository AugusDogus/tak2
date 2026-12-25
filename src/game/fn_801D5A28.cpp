#include "port/types.h"
struct Node { GP(char) obj; char pad[0x10]; GP(Node) next; };
struct List {
    GP(Node) head;
    char pad[8];
    // The node after n; the first one when n is null.
    Node* Next(Node* n) {
        if (n) return n->next;
        return head;
    }
};
struct Globals { char pad[0x20]; List second; List first; };
extern "C" {
extern GP(Globals) gActorMgr;
extern S32 kClass_Simple[];   // { value, mask }
int strcasecmp(const char* a, const char* b);   // strcmp
}
// Find the object called name among the global objects (two lists, +0x2c then +0x20) whose flags match the marker.
extern "C" char* fn_801D5A28(const char* name)
{
    Node* n;
    for (n = gActorMgr->first.Next(0); n; n = gActorMgr->first.Next(n)) {
        char* o = n->obj;
        if ((PORT_F(S32, o, 0) & kClass_Simple[1]) == kClass_Simple[0] && strcasecmp(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name) == 0) return o;
    }
    for (n = gActorMgr->second.Next(0); n; n = gActorMgr->second.Next(n)) {
        char* o = n->obj;
        if ((PORT_F(S32, o, 0) & kClass_Simple[1]) == kClass_Simple[0] && strcasecmp(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name) == 0) return o;
    }
    return 0;
}
