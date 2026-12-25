#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803811D0[];
void fn_8023DE2C(void*, int);
}
struct NdB { char pad[8]; virtual ~NdB(); };
struct Nd : NdB { Nd* prev; Nd* next; };
struct L { Nd* head; Nd* tail; int own; int count; };
struct Arr { char** data; int count; };
#define CLEAR(p) \
    { \
        Arr* a = F(Arr*, p, 8); \
        if (a) { \
            int cnt = a->count; \
            if (cnt > 0) { \
                int n = cnt; \
                int off = 0; \
                do { \
                    char* e = *(char**)((int)F(Arr*, p, 8)->data + off); \
                    if (e) \
                        delete[] e; \
                    off += 4; \
                } while (--n); \
            } \
            Arr* b = F(Arr*, p, 8); \
            if (b) { \
                if (b->data) \
                    delete b->data; \
                delete b; \
            } \
            F(Arr*, p, 8) = 0; \
        } \
    }
extern "C" void ProtagonistGroup__Destroy(char* o, int flag)
{
    char* p = o + 0x4c;
    CLEAR(p)
    L* l = (L*)(o + 0x3c);
    char* q = o + 0x30;
    char* r = o + 0x24;
    char* p2 = o + 4;
    if (l->own && l->head) {
        do {
            Nd* n = l->head;
            l->head = n->next;
            if (l->tail == n)
                l->tail = n->prev;
            else
                n->next->prev = n->prev;
            if (l->own) {
                if (n)
                    delete n;
            } else {
                n->prev = 0;
                n->next = 0;
            }
            l->count--;
        } while (l->head);
    }
    F(char*, q, 8) = lbl_803811D0;
    fn_8023DE2C(q, 2);
    F(char*, r, 8) = lbl_803811D0;
    fn_8023DE2C(r, 2);
    CLEAR(p2)
    if (flag & 1)
        delete o;
}
