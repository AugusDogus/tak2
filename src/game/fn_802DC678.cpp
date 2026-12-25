#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
#include "game/vtab.h"
struct Mover { char p0[0xc]; GP(Mover) prev; GP(Mover) next; };
struct Wind { char p0[0x10]; GP(Wind) prev; GP(Wind) next; };
struct FieldBase { virtual ~FieldBase(); };
struct Field : FieldBase { virtual ~Field(); char p4[0x3b0 - 4]; GP(Field) prev; GP(Field) next; };
template <class T> struct List {
    GP(T) head;
    GP(T) tail;
    S32 owns;
    S32 count;
    void Remove(T* n)
    {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        count--;
    }
    void DeleteHead()
    {
        T* n = head;
        head = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        if (owns) delete n;
        else {
            n->prev = 0;
            n->next = 0;
        }
        count--;
    }
    ~List()
    {
        if (owns) {
            while (head) DeleteHead();
        }
    }
};
struct Water {
    S32 f0;
    List<Field> fields;
    List<Mover> movers;
    List<Wind> winds;
    ~Water();
};
inline Water::~Water()
{
    Mover* m = movers.head;
    while (m) {
        Mover* next = m->next;
        movers.Remove(m);
        delete m;
        m = next;
    }
    Wind* w = winds.head;
    while (w) {
        Wind* next = w->next;
        winds.Remove(w);
        delete w;
        w = next;
    }
    Field* f = fields.head;
    while (f) {
        Field* cur = f;
        f = f->next;
        fields.Remove(cur);
        delete cur;
    }
}
extern "C" void fn_802DC678(Water* o, int flags)
{
    o->~Water();
    if (flags & 1) delete (void*)o;
}
