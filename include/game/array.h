#ifndef GAME_ARRAY_H
#define GAME_ARRAY_H
// Growable array (reconstructed from inlined code in Level__EnvActorGoToSet, AnmlTmpl__CreateCollLayerList).
// Layout: data, count, capacity, grow step, clear-on-free flag, +0x14 unknown.
// Portable: elements that are pointers must be written GP(X) (Array<GP(char)>, not Array<char*>); in the host build allocation goes through the game's allocator.
#include "game/alloc.h"
#include "port/types.h"

#ifdef TAK2_HOST
#include <string.h>
#define ARR_NEW(T, n) PORT_NEW_ARR(T, n)
#define ARR_DEL(p) PORT_DELETE(p)
#else
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);   // called unprototyped-style (crclr cr1eq) in the original
void* memmove(void*, const void*, unsigned int);
}
#define ARR_NEW(T, n) new T[n]
#define ARR_DEL(p) delete p
#endif

template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;

    Array(int n) {
        data = ARR_NEW(T, n);
        grow = n;
        f14 = 0;
        count = 0;
        cap = n;
        clearOnFree = 0;
    }
    ~Array() {
        if (clearOnFree && data) memset(data, 0, cap * 4);
        count = 0;
        if (data) ARR_DEL(data);
    }
    void Clear() {
        if (clearOnFree && data) memset(data, 0, cap * 4);
        count = 0;
    }
    void Insert(int i, const T& v) {
        if (count == cap) {
            int oldSize = count * 4;
            int newSize = (count + grow) * 4;
            T* nd = (T*)ARR_NEW(char, newSize);
            if (!nd) return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) ARR_DEL(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * 4);
        d[i] = v;
        count++;
    }
    void Add(const T& v) { Insert(count, v); }
};
#endif
