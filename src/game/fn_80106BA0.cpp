// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0x92100000,0x920000a0=2,0x920000a4=8,0x920000a8=4,0x920000ac=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0x92100000,0x920000a0=4,0x920000a4=4,0x920000a8=4,0x920000ac=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0x92100000,0x920000a0=4,0x920000a4=4,0x920000a8=4,0x920000ac=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0,0x920000a0=0,0x920000a4=0,0x920000a8=4,0x920000ac=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200009c=0x92100000,0x920000a0=4,0x920000a4=4,0x920000a8=4,0x920000ac=1 PPC_RET=fn_801BB95C=0
// ppcdiff-plain: off the request list header is random memory; the runs set it
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80106E28(char* x, char* r, float a, float b);
void* fn_801BB95C(int);                  // new[]
void fn_801BB9E0(void*);                 // delete
void* memcpy(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
void* memmove(void*, const void*, unsigned);
}
struct Shot { char pad[4]; VS1(a) virtual void Start(); };
struct Request { U32 kind; GP(Shot) shot; F32 t; U32 wc; U32 w10; S32 state; S32 id; };   // 0x1c bytes
// Adds a camera request (kind, shot) with the two blend parameters to the manager (o): the request gets the next
// serial number (+0x98), its timing is filled in by fn_80106E28, the shot is started and the request appended to
// the list at +0x9c (data, count, capacity, growth, zero-fill). Returns the serial number.
extern "C" int fn_80106BA0(char* o, U32 kind, Shot* shot, float a, float b)
{
    Request e;
    e.id = F(S32, o, 0x98);
    e.kind = kind;
    e.state = 0;
    e.t = 0.0f;
    F(S32, o, 0x98) = e.id + 1;
    e.shot = shot;
    fn_80106E28(o, (char*)&e, a, b);
    shot->Start();
    char* arr = o + 0x9c;
    S32 idx = F(S32, arr, 4);
    bool add = true;
    if (idx == F(S32, arr, 8)) {
        S32 newBytes = (idx + F(S32, arr, 0xc)) * 0x1c;
        char* nd = (char*)fn_801BB95C(newBytes);
        if (nd == 0) {
            add = false;
        } else {
            if (F(GP(char), arr, 0) != 0) {
                memcpy(nd, F(GP(char), arr, 0), (unsigned)(idx * 0x1c));
                if (F(GP(char), arr, 0) != 0) fn_801BB9E0(F(GP(char), arr, 0));
            }
            S32 zero = F(S32, arr, 0x10);
            F(GP(char), arr, 0) = nd;
            F(S32, arr, 8) = F(S32, arr, 8) + F(S32, arr, 0xc);
            if (zero != 0) memset(nd + idx * 0x1c, 0, (unsigned)(newBytes - idx * 0x1c));
        }
    }
    if (add) {
        char* d = F(GP(char), arr, 0);
        S32 tail = F(S32, arr, 4) - idx;
        if (tail != 0) memmove(d + idx * 0x1c + 0x1c, d + idx * 0x1c, (unsigned)(tail * 0x1c));
        *(Request*)(d + idx * 0x1c) = e;
        F(S32, arr, 4) = F(S32, arr, 4) + 1;
    }
    return e.id;
}
