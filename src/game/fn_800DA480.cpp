#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memmove(void*, const void*, unsigned);
extern "C" void* memset(void*, int, unsigned);
#endif
struct E { GP(char) o; char r[0x14]; };
template <class T> struct Array {
    GP(T) data; S32 count; S32 cap; S32 grow; S32 clearOnFree;
    int Count() const { return count; }
    T& operator[](int i) { return data[i]; }
    void Remove(int k, int n = 1) {
        if (k < 0) k = count - 1;
        else if (k >= count) return;
        T* d = data + k;
        int tail = count - (k + n);
        if (tail > 0) memmove(d, d + n, tail * sizeof(T));
        count -= n;
        if (clearOnFree) memset(data + count, 0, n * sizeof(T));
    }
};
struct Group { S32 f0; Array<E> members; };
extern "C" void fn_800DA480(Group* p, char* o) {
  for (int i = 0; i < p->members.Count(); i++)
    if (p->members[i].o == o) { p->members.Remove(i); return; }
}
