#ifndef GAME_ARRAY_H
#define GAME_ARRAY_H
#include "port/types.h"
#include "game/check.h"
#include "game/heap.h"

#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);   // the original calls it without a prototype (crclr cr1eq)
void* memmove(void*, const void*, unsigned int);
}
#endif
#define ARR_NEW(T, n) PORT_NEW_ARR(T, n)
#define ARR_DEL(p) PORT_DELETE(p)

// Growable array (descriptive name). Elements are moved as raw bytes; element constructors and destructors do not run.
// An index passed to At, Get or Slot wraps around at both ends.
// Elements that are pointers are written GP(X), so that the host build keeps them in guest memory.
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;           // elements added when the array is full
    S32 clearOnFree;    // unused elements are kept zero
    S32 f14;            // 1 in a few arrays whose holder owns the elements; no reader is known

#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array() {}
    Array(int n)
    {
        data = ARR_NEW(T, n);
        count = 0;
        cap = n;
        grow = n;
        clearOnFree = 0;
        f14 = 0;
    }
    Array(int c, int g)
    {
        data = ARR_NEW(T, c);
        cap = c;
        count = 0;
        grow = g;
        clearOnFree = 0;
        f14 = 0;
    }
    Array(int c, int g, int clear)
    {
        if (c) data = ARR_NEW(T, c);
        else data = 0;
        grow = g;
        count = 0;
        cap = c;
        f14 = 0;
        clearOnFree = clear;
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
    }
    ~Array() { if (data) ARR_DEL(data); }

    int Count() const { return count; }
    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }
    int Wrap(int i) const
    {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return i;
    }
    T& At(int i)
    {
        i = Wrap(i);
        return (*this)[i];
    }
    // The same element as At, but the loops are part of this function: one inline level less.
    T& Get(int i)
    {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return data[i];
    }
    T* Slot(int i)
    {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return data + i;
    }
    void Clear()
    {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
    void Free()
    {
        if (data) ARR_DEL(data);
        count = 0;
        cap = 0;
        data = 0;
    }
    // Inserts before element i; 0 if the array is full and cannot grow.
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)ARR_NEW(char, newSize);
            if (!nd) return 0;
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
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
    // Removes element i, the last one if i is negative; 0 if there is no such element.
    int RemoveAt(int i)
    {
        if (i < 0) i = count - 1;
        else if (i >= count) return 0;
        T* p = data + i;
        int next = i + 1;
        int tail = count - next;
        if (tail > 0) memmove(p, p + 1, tail * sizeof(T));
        count--;
        if (clearOnFree) memset(data + count, 0, sizeof(T));
        return 1;
    }
};
typedef Array<S32> ArrayS32;
SIZE_CHECK(ArrayS32, 0x18);
OFFSET_CHECK(ArrayS32, f14, 0x14);
#endif
