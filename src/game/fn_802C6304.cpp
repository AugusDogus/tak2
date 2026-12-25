#include "port/types.h"
extern "C" {
extern char lbl_803DAFC0[];              // global A
extern char lbl_803DAFCC[];              // global B
int fn_802C5638(char*);                 // A ctor
int fn_802C5660(char*);                 // B ctor
void fn_802C5674(char*, int);            // B dtor
void DebugWindowGroup__Destroy(void*, int);            // node dtor
}
struct Node { char pad[0x10]; GP(Node) prev; GP(Node) next; };
struct List {
    GP(Node) head;
    GP(Node) tail;
    S32 owns;
    S32 count;
    List() { head = 0; tail = 0; owns = 0; count = 0; }
    ~List() {
        if (owns && head) {
            do {
                Node* n = head;
                head = n->next;
                if (tail == n) tail = n->prev;
                else n->next->prev = n->prev;
                if (owns) {
                    if (n) DebugWindowGroup__Destroy(n, 3);
                } else {
                    n->prev = 0;
                    n->next = 0;
                }
                count--;
            } while (head);
        }
    }
};
extern "C" List lbl_803DAFD8;            // node list
inline void* operator new(unsigned, void* p) { return p; }
// Static initialisation (init != 0) / destruction of the TU's globals, priority 0xffff.
extern "C" void DebugSession__ConstructOrDestroyStatics(int init, int prio)
{
    if (prio != 0xffff) return;
    if (init) {
        fn_802C5638(lbl_803DAFC0);
        fn_802C5660(lbl_803DAFCC);
        new (&lbl_803DAFD8) List;
    } else {
        lbl_803DAFD8.~List();
        fn_802C5674(lbl_803DAFCC, 2);
    }
}
