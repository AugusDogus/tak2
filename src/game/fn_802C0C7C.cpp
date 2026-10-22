// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
struct Chunk { Chunk* prev; Chunk* next; int arr[0x64]; int cnt; };
struct L { Chunk* head; Chunk* tail; int pad; int count; };
struct G { char pad[0x10]; L l; Chunk* cur; };
extern "C" {
extern GP(G) lbl_8040586C;
void fn_801BADE8(void);
void* memcpy(void*, const void*, ...);
char* fn_801BA0CC(int, int);
}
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
        nc->next = 0;
        nc->prev = 0;
    } else {
        nc->next = l->head;
        nc->prev = 0;
        l->head->prev = nc;
        l->head = nc;
    }
    l->count++;
}
struct D { char pad[0x2c]; GP(char) f2c; S32 f30; char pad2[0x88 - 0x34]; S32 f88; };
struct O { GP(D) d; };
extern "C" void fn_802C0C7C(O* o)
{
    D* d = o->d;
    if (d->f2c == 0 || d->f88 != 0) {
        char* buf = fn_801BA0CC(d->f30, 8);
        if (o->d->f2c) {
            memcpy(buf, o->d->f2c, o->d->f30);
            G* g = lbl_8040586C;
            int x = (int)o->d->f2c;
            if (!g->cur)
                NewChunk(g);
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
        }
        o->d->f2c = buf;
        o->d->f88 = 0;
    }
}
