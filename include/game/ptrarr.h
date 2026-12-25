#ifndef GAME_PTRARR_H
#define GAME_PTRARR_H
// Pointer array inlines (data +0, count +4, capacity +8, growth +0xc, clear-new-slots flag +0x10), as expanded by g++ 2.95 in the
// scene code: ArrAdd appends (growing with memcpy/memset), Wrap normalises a ring index. Needs the F() field macro and port/types.h.
extern "C" {
void* Heap_NewArray(int);     // new[]
void Heap_Delete(void*);    // delete
#ifndef TAK2_HOST   // the host build takes them from <string.h> (gm.h)
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
#endif
}
// Appends v at the end (growing by +0xc slots); false when the allocation fails.
static inline bool ArrAdd(char* a, char* v) {
    int n = F(int, a, 4);
    if (n == F(int, a, 8)) {
        int oldb = n * 4;
        int newb = (n + F(int, a, 0xc)) * 4;
        char* nd = (char*)Heap_NewArray(newb);
        if (nd == 0) return false;
        if (F(char*, a, 0) != 0) {
            memcpy(nd, F(char*, a, 0), oldb);
            if (F(char*, a, 0) != 0) Heap_Delete(F(char*, a, 0));
        }
        int cap = F(int, a, 8) + F(int, a, 0xc);
        int clr = F(int, a, 0x10);
        F(char*, a, 0) = nd;
        F(int, a, 8) = cap;
        if (clr != 0) memset(nd + oldb, 0, newb - oldb);
    }
    char* data = F(char*, a, 0);
    int at = n * 4;
    int rest = F(int, a, 4) - n;
    if (rest != 0) memmove(data + at + 4, data + at, rest * 4);
    F(char*, data, at) = v;
    F(int, a, 4) = F(int, a, 4) + 1;
    return true;
}
static inline int Wrap(int i, int n) {
    if (i < 0) { do { i += n; } while (i < 0); }
    if (i >= n) { do { i -= n; } while (i >= n); }
    return i;
}
#endif
