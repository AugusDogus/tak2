#include "port/types.h"
#include "game/alloc.h"
extern "C" { extern char lbl_80382128[]; void fn_8026956C(void* o); void SoundGroup__Destroy(void* o, int a); }
template <class T> struct Array {
    GP(T) data;
    S32 count;
    T& operator[](int i) { return data[i]; }
    ~Array() { if (data) PORT_DELETE(data); }
};
template <class T> struct Pool {
    GP(T) head;
    S32 n;
    GP(Array<GP(T)>) blocks;
    S32 used;
    ~Pool()
    {
        if (blocks) {
            int c = blocks->count;
            for (int i = 0; i < c; i++) delete[] (T*)(*blocks)[i];
            delete blocks;
            blocks = 0;
        }
    }
};
struct Node { char d[0x5c]; };
struct Base {
    char pad[0x64];
    GP(char) vt;
};
struct O : Base {
    Pool<Node> pool;
};
extern "C" void fn_802697B0(O* o, int a) {
    o->vt = lbl_80382128;
    fn_8026956C(o);
    o->pool.~Pool<Node>();
    SoundGroup__Destroy(o, a);
}
