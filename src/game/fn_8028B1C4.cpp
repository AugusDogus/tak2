#include "port/types.h"
struct Node { GP(Node) next; U32 flags; char pad[0x38 - 8]; S32 id; char rest[0x5c - 0x3c]; };
struct List { GP(Node) head; GP(Node) tail; S32 count; };
extern "C" {
void SList__Remove(List* l, Node* p);      // unlink
void SList__PushFront(List* l, Node* p);      // append
int fn_8028B01C(int id);
void fn_802BA81C(void* p);
void SceneLights__RebuildCache(void);
}
struct Mgr {
    S32 count;
    GP(Node) records;
    List free;
    List used;
    List done;
};
extern "C" Mgr lbl_803D6224;
extern "C" void fn_8028B1C4(void)
{
    Node* n = lbl_803D6224.used.head;
    while (n) {
        Node* c = n;
        n = n->next;
        if (c->flags & 4) fn_8028B01C(c->id);
    }
    while (lbl_803D6224.done.head) {
        Node* n = lbl_803D6224.done.head;
        SList__Remove(&lbl_803D6224.done, n);
        SList__PushFront(&lbl_803D6224.used, n);
        fn_802BA81C((char*)n + 4);
    }
    SceneLights__RebuildCache();
}
