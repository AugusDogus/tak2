struct X { char d[0x60];
    virtual ~X();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void A();
};
struct NBase { char pad[0x34]; struct N* prev; struct N* next; };
struct N : NBase {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void A();
    virtual ~N();
};
struct Ring {
    int* data;
    int count;
    int& Get(int i) {
        Ring* q = this;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
};
struct L { N* head; N* tail; int flag; int count; };
struct O { char pad[0x180]; X* x; char pad1[4]; Ring* ring; char pad2[0x3c]; L list; };
extern "C" {
void fn_802606C8(void*);
int fn_80264BA4(N*);
void fn_80269290(int);
}
extern "C" void fn_8025D5A0(O* o)
{
    if (o->x) {
        o->x->A();
        fn_802606C8(o);
        fn_802606C8((char*)o + 0xcc);
        N* n = o->list.head;
        if (n) do {
            N* next = n->next;
            n->A();
            if (fn_80264BA4(n)) {
                L* l = &o->list;
                if (o->list.head == n) o->list.head = n->next; else n->prev->next = n->next;
                if (l->tail == n) l->tail = n->prev; else n->next->prev = n->prev;
                if (l->flag) {
                    if (n) delete n;
                } else {
                    n->prev = 0;
                    n->next = 0;
                }
                l->count--;
            }
            n = next;
        } while (n);
        int cnt = o->ring->count;
        for (int i = 0; i < cnt; ) {
            int j = i + 1;
            fn_80269290(o->ring->Get(i));
            i = j;
        }
    }
}
