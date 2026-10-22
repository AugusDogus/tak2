#include "port/types.h"
struct Node { GP(Node) next; GP(char) data; U16 key; };
struct Mgr { char pad[0x34]; GP(Node) cur; U16 key; };
extern "C" Mgr lbl_803D6D58;
// Continue from node p: next node with the current key; its data, 0 at the end.
extern "C" char* fn_802733C0(Node* p)
{
    Mgr* m = &lbl_803D6D58;
    m->cur = p;
    if (!p) return 0;
    while (m->cur->key != m->key) {
        m->cur = m->cur->next;
        if (!m->cur) return 0;
    }
    Node* c = lbl_803D6D58.cur;
    if (!c) return 0;
    lbl_803D6D58.cur = c->next;
    return c->data;
}
