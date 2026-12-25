#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; };
struct Arr {
    GP(GP(char)) data;
    S32 count;
    ~Arr() { if (data) delete data; }
    GP(char)& operator[](int i) { return data[i]; }
};
extern "C" void SwooshGenerator__Destroy(Nd*, int);
struct Pool {
    GP(Nd) head;
    S32 n;
    GP(Arr) arr;
    void Free(Nd* n) { if (n) { SwooshGenerator__Destroy(n, 2); n->prev = head; head = n; } }
    ~Pool()
    {
        if (arr) {
            int n = arr->count;
            for (int i = 0; i < n; i++) delete[] (*arr)[i];
            delete arr;
            arr = 0;
        }
    }
};
struct List {
    GP(Nd) head;
    GP(Nd) tail;
    S32 own;
    S32 count;
    void Remove(Nd* n)
    {
        if (head == n) head = n->next; else n->prev->next = n->next;
        if (tail == n) tail = n->prev; else n->next->prev = n->prev;
    }
    ~List()
    {
        if (own) {
            while (head) {
                Nd* n = head;
                Remove(n);
                if (own) { if (n) SwooshGenerator__Destroy(n, 3); }
                else { n->prev = 0; n->next = 0; }
                count--;
            }
        }
    }
};
struct PList : List {
    Pool pool;
    ~PList()
    {
        while (head) {
            Nd* n = head;
            Remove(n);
            n->prev = 0; n->next = 0;
            count--;
            pool.Free(n);
        }
    }
};
struct G { S32 c0; char pad[0x14]; GP(void) base18; char pad2[0xc]; GP(PList) list; char pad3[0x7c]; };
extern "C" {
extern G lbl_803D7078;
void SwooshStreak__KillLibraryStreaks(int);
void SwooshStreak__FreeLibraryAssets(int);
int MemFree(void*);
void* memset(void*, int, unsigned int);
}
extern "C" void fn_802A0880(void)
{
    SwooshStreak__KillLibraryStreaks(0);
    SwooshStreak__FreeLibraryAssets(0);
    if (lbl_803D7078.list) delete lbl_803D7078.list;
    lbl_803D7078.list = 0;
    if (lbl_803D7078.base18) MemFree(lbl_803D7078.base18);
    memset(&lbl_803D7078, 0, 0xa8);
}
