#include "port/types.h"
struct Node { GP(Node) next; GP(Node) prev; GP(void) voice; };
struct List {
    Node* First() const { return head; }
    GP(Node) head; GP(Node) tail; S32 owned; S32 count;
    void Remove(Node* n)
    {
        if (head == n) head = n->next; else n->prev->next = n->next;
        if (tail == n) tail = n->prev; else n->next->prev = n->prev;
        n->prev = 0; n->next = 0;
        count--;
    }
    void AddHead(Node* n)
    {
        if (!head) {
            tail = n; head = n;
            n->next = 0; n->prev = 0;
        } else {
            n->next = head; n->prev = 0; head->prev = n; head = n;
        }
        count++;
    }
};
struct Mgr { char pad[0x4ec]; List used; List free; };
struct Sample { char pad[8]; U32 rate; char padc[4]; char addr[0x10]; char adpcm[0x28]; char loop[0x10]; };
struct Src { U16 ratioHi, ratioLo, frac; U16 last[4];
    void SetRatio(float r) { U32 v = (U32)(r * 65536.0f); ratioHi = v >> 16; ratioLo = v; }
};
extern "C" {
extern F32 lbl_80405790;
extern S32 lbl_804070D0;
extern S32 lbl_804070DC;
extern S32 lbl_804070E8;
extern Src lbl_803A89F4;
void fn_80262420(void);
void* fn_80310480(int, void (*)(void), void*);
float fn_80262494(void);
int fn_8026B3FC(float f);
void fn_80313C00(void*, int, int, int, int, int, int, int);
void fn_80312C44(void*, void*);
int fn_80312AD8(void*, int);
void fn_80312DF8(void*, Src*);
void fn_80312D54(void*, void*);
void fn_80312F28(void*, void*);
void fn_80312B9C(void*, int);
}
// Takes a free voice and sets it up for sample s; 0 when none is available.
extern "C" Node* fn_80261F80(Mgr* o, Sample* s)
{
    Src src;   // not used
    Node* n = o->free.First();
    if (!n) return 0;
    void* v = fn_80310480(1, fn_80262420, n);
    if (!v) return 0;
    o->free.Remove(n);
    n->voice = v;
    lbl_803A89F4.SetRatio((float)s->rate / lbl_80405790);
    fn_80313C00(v, 1, lbl_804070D0 * fn_8026B3FC(fn_80262494()) / -10000, lbl_804070D0, lbl_804070D0, lbl_804070DC, lbl_804070E8, 0);
    fn_80312C44(v, s->addr);
    fn_80312AD8(v, 1);
    fn_80312DF8(v, &lbl_803A89F4);
    fn_80312D54(v, s->adpcm);
    fn_80312F28(v, s->loop);
    fn_80312B9C(v, 0);
    o->used.AddHead(n);
    return n;
}
