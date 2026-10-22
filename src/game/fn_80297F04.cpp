#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Blk { GP(Blk) next; GP(Blk) prev; GP(char) data; U32 size; U32 used; };
struct Ar { GP(Blk) head; GP(Blk) tail; S32 pad; S32 count; };
extern "C" {
extern GP(Ar) lbl_8040586C;
extern S32 lbl_80406024;
extern F32 lbl_803D578C[8];
extern char lbl_803D62B4[];
extern const F32 lbl_80383D0C[], lbl_80383D10[];
void* fn_801BA0CC(int, int);
void fn_801BADE8(void);
void fn_80297EB0(void);
void fn_802B8E6C(int, int, int, void*);
void fn_802B8D7C(int);
void fn_802B8F4C(int, int, int, void*);
void fn_802B8EDC(int, int, int, void*);
}
static inline char* Alloc(Ar* a, unsigned sz)
{
    char* r = 0;
    Blk* b = a->head;
    if (b) {
        do {
            if (b->size - b->used >= sz) {
                char* base = b->data;
                unsigned u = b->used;
                b->used = u + sz;
                r = base + u;
            } else
                r = 0;
            if (!r)
                b = b->next;
        } while (b && !r);
    }
    if (!r) {
        Blk* nb = new Blk;
        int zero = 0;
        unsigned sz0 = 0x8000;
        nb->data = (char*)fn_801BA0CC(sz0, 0x20);
        fn_801BADE8();
        nb->size = sz0;
        nb->used = zero;
        fn_801BADE8();
        unsigned u = nb->used;
        if (nb->size - u >= sz) {
            char* base = nb->data;
            nb->used = u + sz;
            r = base + u;
        }
        if (!a->head) {
            a->tail = nb;
            a->head = nb;
            nb->prev = 0;
            nb->next = 0;
        } else {
            nb->next = a->head;
            nb->prev = 0;
            a->head->prev = nb;
            a->head = nb;
        }
        a->count++;
    }
    return r;
}
extern "C" void fn_80297F04(S32* o)
{
    if (lbl_80406024 == 0) {
        float a = lbl_80383D0C[0];
        float b = lbl_80383D10[0];
        lbl_803D578C[0] = a;
        lbl_803D578C[1] = a;
        lbl_803D578C[2] = b;
        lbl_80406024 = 1;
        lbl_803D578C[3] = a;
        lbl_803D578C[4] = b;
        lbl_803D578C[5] = b;
        lbl_803D578C[6] = a;
        lbl_803D578C[7] = b;
    }
    fn_80297EB0();
    Ar* ar = lbl_8040586C;
    char* pa = Alloc(ar, 0x2580);
    F(F32*, lbl_803D62B4, 0x478) = lbl_803D578C;
    F(char*, lbl_803D62B4, 0x474) = pa;
    ar = lbl_8040586C;
    char* pb = Alloc(ar, 0x320);
    F(char*, lbl_803D62B4, 0x47c) = pb;
    fn_802B8E6C(3, 1, 0, F(char*, lbl_803D62B4, 0x474));
    fn_802B8D7C(0);
    fn_802B8F4C(2, 1, 0, F(char*, lbl_803D62B4, 0x478));
    fn_802B8D7C(3);
    fn_802B8EDC(4, 0, 0, F(char*, lbl_803D62B4, 0x47c));
    fn_802B8D7C(1);
    *o = 0;
}
