// ppcdiff-run: PPC_CMPVALS=1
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
extern GP(Globals) lbl_80405778;
extern S32 lbl_803C5D1C[];   // { value, mask }
int fn_80190C20(const char* a, const char* b);   // strcmp
}
// Find the object called name among the global objects (two lists, +0x2c then +0x20) whose flags match the marker.
extern "C" char* fn_801D5A28(const char* name)
{
    Node* n;
    for (n = lbl_80405778->first.Next(0); n; n = lbl_80405778->first.Next(n)) {
        char* o = n->obj;
        if ((PORT_F(S32, o, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0] && fn_80190C20(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name) == 0) return o;
    }
    for (n = lbl_80405778->second.Next(0); n; n = lbl_80405778->second.Next(n)) {
        char* o = n->obj;
        if ((PORT_F(S32, o, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0] && fn_80190C20(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name) == 0) return o;
    }
    return 0;
}
