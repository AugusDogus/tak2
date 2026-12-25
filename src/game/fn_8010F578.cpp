// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=2,0x92005be8=8,0x92005bec=4,0x92005bf0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=4,0x92005be8=4,0x92005bec=4,0x92005bf0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=4,0x92005be8=4,0x92005bec=4,0x92005bf0=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0,0x92005be4=0,0x92005be8=0,0x92005bec=4,0x92005bf0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=4,0x92005be8=4,0x92005bec=4,0x92005bf0=1 PPC_RET=fn_801BB95C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=2,0x92005be8=8,0x92005bec=4,0x92005bf0=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=3,0x92005be8=8,0x92005bec=4,0x92005bf0=1,0x92100000=0x92200000,0x92100004=0x92210000,0x92100008=0x92220000,0x9220000c=0x92700000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=3,0x92005be8=8,0x92005bec=4,0x92005bf0=0,0x92100000=0x92200000,0x92100004=0x92210000,0x92100008=0x92220000,0x9221000c=0x92700000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=3,0x92005be8=8,0x92005bec=4,0x92005bf0=1,0x92100000=0x92200000,0x92100004=0x92210000,0x92100008=0x92220000,0x9222000c=0x92700000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=3,0x92005be8=8,0x92005bec=4,0x92005bf0=1,0x92100000=0x92200000,0x92100004=0x92210000,0x92100008=0x92220000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=0,0x92005be8=8,0x92005bec=4,0x92005bf0=1
// ppcdiff-plain: off the stack count is random memory; the runs set it
#include "port/types.h"
#include "game/alloc.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow;
    S32 clear;
    T& operator[](int i) { return data[i]; }
    int Count() const { return count; }
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clear) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
    void Remove(int i)
    {
        if (i < 0) i = count - 1;
        else if (i >= count) return;
        T* e = data + i;
        int j = i + 1;
        int n = count - j;
        if (n > 0) memmove(e, e + 1, n * sizeof(T));
        count--;
        if (clear) memset(data + count, 0, sizeof(T));
    }
};
struct Entry {
    F32 back, height, dist;
    GP(void) owner;
};
struct Player {
    char p0[0x5be0];
    Array<GP(Entry)> stack;              // +0x5be0
};
extern "C" void fn_8010F578(Player* p, int on, void* owner, float a, float b, float c)
{
    if (on) {
        GP(Entry) e = PORT_NEW(Entry);
        e->back = a;
        if (!(a <= 0.0f)) e->back = -a;
        e->height = b;
        e->dist = c;
        e->owner = owner;
        p->stack.Add(e);
    } else {
        for (int i = 0; i < p->stack.Count(); i++) {
            Entry* e = p->stack[i];
            if (e->owner == owner) {
                p->stack.Remove(i);
                PORT_DELETE(e);
                return;
            }
        }
    }
}
