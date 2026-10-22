// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern struct Lst* lbl_803D70A0;
extern char lbl_803D7078[];
void fn_802A0BC8(int);
void fn_802A0B44(int);
void fn_802A179C(void*, int);
void fn_801BAC74(void*);
void* memset(void*, int, unsigned int);
}
struct Nd { Nd* prev; Nd* next; };
struct Arr { char** data; int count; };
struct Lst { Nd* head; Nd* tail; int own; int count; Nd* freeh; int p14; Arr* arr; };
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
extern "C" void fn_802A0880(void)
{
    fn_802A0BC8(0);
    fn_802A0B44(0);
    Lst* l = lbl_803D70A0;
    if (l) {
        char* fl = (char*)l + 0x10;
        if (l->head) {
            int z = 0;
            do {
                Nd* n = l->head;
                l->head = n->next;
                if (l->tail == n)
                    l->tail = n->prev;
                else
                    n->next->prev = n->prev;
                n->prev = (Nd*)z;
                n->next = (Nd*)z;
                l->count--;
                if (n) {
                    fn_802A179C(n, 2);
                    n->prev = l->freeh;
                    l->freeh = n;
                }
            } while (l->head);
        }
        CLEAR(fl)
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
                        fn_802A179C(n, 3);
                } else {
                    n->next = 0;
                    n->prev = 0;
                }
                l->count--;
            } while (l->head);
        }
        delete l;
    }
    char* g = lbl_803D7078;
    void* p = F(void*, g, 0x18);
    F(int, g, 0x28) = 0;
    if (p)
        fn_801BAC74(p);
    memset(g, 0, 0xa8);
}
