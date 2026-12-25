// out a1=3 in a4=3
#include "port/types.h"
#include "math/vec.h"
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
    S32 count;
    S32 cap;
    S32 grow;
    S32 zero;
    void Clear()
    {
        if (zero && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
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
            if (zero) memset((char*)nd + oldSize, 0, newSize - oldSize);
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
};
struct Obj;
struct Src { S32 id; virtual Vec3f Get(Obj* obj, float t); };
struct Entry { S32 key; GP(Src) src; F32 weight; char pad[0x10]; };
struct Obj { char pad[0x9c]; GP(Entry) entries; S32 count; };
// Blends the contributions of an object's sources (table obj+0x9c, 0x1c-byte entries {key, source, weight}, count
// obj+0xa0) that carry `key`: sum(source value * weight), topped up with `base` when the weights stay under 1
// and normalised when they reach it. When `list` is given it is emptied and each source value is appended.
extern "C" Vec3f fn_8010744C(Obj* obj, int key, Vec3f base, float t, Array<Vec3f>* list)
{
    float w = 0.0f;
    Vec3f sum(0.0f, 0.0f, 0.0f);
    if (list) list->Clear();
    for (int i = obj->count - 1; i >= 0; i--) {
        Entry* e = &obj->entries[i];
        if (e->key == key) {
            Vec3f v = e->src->Get(obj, t);
            w += e->weight;
            sum += v * e->weight;
            if (list) list->Add(v);
        }
    }
    if (!(w >= 1.0f)) return sum + base * (1.0f - w);
    return sum * (1.0f / w);
}
