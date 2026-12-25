#include "port/types.h"
struct Node { GP(Node) next; GP(char) data; U16 key; };
struct Mgr { char pad[0x34]; GP(Node) cur; U16 key; };
extern "C" Mgr lbl_803D6D58;
// Take the current node: its data, 0 at the end.
inline char* Take()
{
    Node* c = lbl_803D6D58.cur;
    if (c) {
        char* d = c->data;
        lbl_803D6D58.cur = c->next;
        return d;
    }
    return 0;
}
// Continue from node p: next node with the current key; its data, 0 at the end.
extern "C" char* fn_802733C0(Node* p)
{
    lbl_803D6D58.cur = p;
    while (lbl_803D6D58.cur && lbl_803D6D58.cur->key != lbl_803D6D58.key)
        lbl_803D6D58.cur = lbl_803D6D58.cur->next;
    if (lbl_803D6D58.cur) return Take();
    return 0;
}
