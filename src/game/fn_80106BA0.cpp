// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0x92100000,0x920000a0=2,0x920000a4=8,0x920000a8=4,0x920000ac=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0x92100000,0x920000a0=4,0x920000a4=4,0x920000a8=4,0x920000ac=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0x92100000,0x920000a0=4,0x920000a4=4,0x920000a8=4,0x920000ac=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0,0x920000a0=0,0x920000a4=0,0x920000a8=4,0x920000ac=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0x92100000,0x920000a0=4,0x920000a4=4,0x920000a8=4,0x920000ac=1 PPC_RET=fn_801BB95C=0
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);   // called unprototyped-style (crclr cr1eq) in the original
void* memmove(void*, const void*, unsigned int);
}
struct Shot { char pad[4]; VS1(a) virtual void Start(); };
struct Request { U32 kind; GP(Shot) shot; F32 t; U32 wc; U32 w10; S32 state; S32 id; };   // 0x1c bytes
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 zero;
    int Insert(int i, const T& v) {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)new char[newSize];
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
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
struct Mgr { char pad[0x98]; S32 serial; Array<Request> list; };
extern "C" int fn_80106E28(Mgr*, Request*, float, float);
// Adds a camera request (kind, shot) with the two blend parameters to the manager: the request gets the next
// serial number, its timing is filled in by fn_80106E28, the shot is started and the request appended to
// the list. Returns the serial number.
extern "C" int fn_80106BA0(Mgr* o, U32 kind, Shot* shot, float a, float b)
{
    Request e;
    e.state = 0;
    e.t = 0.0f;
    e.kind = kind;
    e.shot = shot;
    e.id = o->serial++;
    fn_80106E28(o, &e, a, b);
    shot->Start();
    o->list.Add(e);
    return e.id;
}
