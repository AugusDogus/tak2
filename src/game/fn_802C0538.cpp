// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct Chunk { Chunk* prev; Chunk* next; int arr[0x64 - 0]; int cnt; };
struct L { Chunk* head; Chunk* tail; int pad; int count; };
struct G { char pad[0x10]; L l; Chunk* cur; };
extern "C" {
extern GP(G) lbl_8040586C;
void fn_801BADE8(void);
}
struct O { char pad[0x3c]; S32 slot[8]; char pad2[0x7c - 0x5c]; S32 ff[8]; };
static inline void NewChunk(G* g)
{
    Chunk* c = new Chunk;
    c->cnt = 0;
    g->cur = c;
    fn_801BADE8();
    L* l = &g->l;
    Chunk* nc = g->cur;
    if (!l->head) {
        l->tail = nc;
        l->head = nc;
        nc->prev = 0;
        nc->next = 0;
    } else {
        nc->next = l->head;
        nc->prev = 0;
        l->head->prev = nc;
        l->head = nc;
    }
    l->count++;
}
extern "C" void fn_802C0538(O* o)
{
    S32* p = o->slot;
    int n = 8;
    do {
        int x = *p;
        if (x) {
            G* g = lbl_8040586C;
            if (!g->cur) NewChunk(g);
            int ok;
            Chunk* c = g->cur;
            if (c->cnt > 99) {
                ok = 0;
            } else {
                c->arr[c->cnt] = x;
                ok = 1;
                c->cnt++;
            }
            if (!ok) {
                NewChunk(g);
                c = g->cur;
                if (c->cnt <= 99) {
                    c->arr[c->cnt] = x;
                    c->cnt++;
                }
            }
            *p = 0;
        }
        p++;
    } while (--n);
    for (int i = 7; i >= 0; i--) o->ff[i] = 0xff;
}
