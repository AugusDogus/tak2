// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void* memcpy(void*, const void*, U32);
void* memmove(void*, const void*, U32);
void* memset(void*, int, U32);
void* Heap_NewArray(unsigned int);
void Heap_Delete(void*);
}
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clear;
    void Insert(int at, const T& v)
    {
        if (count == cap) {
            unsigned oldSize = count * sizeof(T);
            unsigned newSize = (count + grow) * sizeof(T);
            T* p = (T*)Heap_NewArray(newSize);
            if (p == 0) return;
            if (data) {
                memcpy(p, data, oldSize);
                if (data) Heap_Delete(data);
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
extern "C" void WaterPool__AddWakeActor(char* pool, S32 actor)
{
    Array<S32>* actors = PORT_F(GP(Array<S32>), pool, 0x144);
    S32 a = actor;
    actors->Add(a);
}
