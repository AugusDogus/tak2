// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500144=0x92600000,0x92600004=4,0x92600008=4,0x9260000c=4,0x92600010=1,0x92600000=0x92700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500144=0x92600000,0x92600004=4,0x92600008=4,0x9260000c=4,0x92600010=0,0x92600000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500144=0x92600000,0x92600004=2,0x92600008=4,0x92600000=0x92700000
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void* memcpy(void*, const void*, U32);
void* memmove(void*, const void*, U32);
void* memset(void*, int, U32);
void* fn_801BB95C(unsigned int);
void fn_801BB9E0(void*);
}
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clear;
    void Insert(int at, const T& v)
    {
        if (count == cap) {
            unsigned oldSize = count * sizeof(T);
            unsigned newSize = (count + grow) * sizeof(T);
            T* p = (T*)fn_801BB95C(newSize);
            if (p == 0) return;
            if (data) {
                memcpy(p, data, oldSize);
                if (data) fn_801BB9E0(data);
            }
            data = p;
            cap = cap + grow;
            if (clear) memset((char*)p + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* slot = d + at;
        int tail = count - at;
        if (tail) memmove(slot + 1, slot, tail * sizeof(T));
        d[at] = v;
        count++;
    }
    void Add(const T& v) { Insert(count, v); }
};
extern "C" void fn_80300244(char* pool, S32 actor)
{
    Array<S32>* actors = PORT_F(GP(Array<S32>), pool, 0x144);
    S32 a = actor;
    actors->Add(a);
}
