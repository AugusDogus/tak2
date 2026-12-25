#include "port/types.h"
extern "C" void fn_802EE140(void*, int);
struct Sub { S32 h; ~Sub() { fn_802EE140(this, 2); } };
// Array elements get the flag 0 where a member gets 2.
struct Elem { S32 h; ~Elem() { fn_802EE140(this, 0); } };
struct N { char pad[0x3c]; Sub sub; GP(N) prev; GP(N) next; };
struct L {
    GP(N) head; GP(N) tail; S32 flag; S32 count;
    void Remove(N* n) {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        if (flag) delete n;
        else { n->prev = 0; n->next = 0; }
        count--;
    }
    ~L() { if (flag) while (head) Remove(head); }
};
struct O;
extern "C" {
extern char lbl_8038B200[];
extern char lbl_8038B220[];
void fn_8029FA4C(int);
int MemFree(void*);
void Heap_DeleteArray(void*);
void fn_802EC928(O*);
}
struct Base { S32 f0, f4; GP(char) vt; ~Base() { vt = lbl_8038B220; } };
struct O : Base {
    S32 ic; GP(void) p10; GP(void) p14; S32 f18; Elem arr[10]; L l;
    ~O() {
        vt = lbl_8038B200;
        if (ic) fn_8029FA4C(0x45);
        if (p10) MemFree(p10);
        if (p14) { Heap_DeleteArray(p14); p14 = 0; }
        fn_802EC928(this);
    }
};
extern "C" void fn_802EC438(O* o, int flags) {
    o->~O();
    if (flags & 1) delete (char*)o;
}
