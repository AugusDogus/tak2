#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a4=0
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct VR { char pad[0x30]; virtual int Q0(S32* buf); VS5(a) virtual void Q6(); virtual void Q7(); };
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
extern TypeId lbl_803C5C7C[];
extern S32 lbl_80405BF0;
extern const F32 lbl_8037F73C[];
void fn_801BCD70(int);
void fn_801BCE44(int);
void fn_802378E0(F32*, F32*);
void fn_8002E788(void*, void*, F32*);
char* fn_8021EC98(void*, void*, void*);
}
struct PList {
    GP(GP(char)) data;
    S32 count, cap, grow, clearOnFree, f14;
    int Add(char* const& v)
    {
        int i = count;
        if (count == cap) {
            int oldSize = count * 4 /* guest pointer size */;
            int newSize = (count + grow) * 4 /* guest pointer size */;
            GP(char)* nd = (GP(char)*)new char[newSize];
            if (!nd)
                return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data)
                    delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree)
                memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(char)* d = data;
        GP(char)* at = d + i;
        int tail = count - i;
        if (tail)
            memmove(at + 1, at, tail * 4 /* guest pointer size */);
        d[i] = v;
        count++;
        return 1;
    }
};
static inline void Hook(char* h, char* p)
{
    F(int, h, 0x30) = 1;
    F(int, h, 0x24) = 0;
    F(int, h, 0x28) = F(int, p, 0x14);
    F(char*, h, 0x20) = p;
    F(char*, p, 0x14) = h;
}
extern "C" void fn_8021D378(char* G, char* p, char* S, char* R)
{
    fn_801BCD70(4);
    int isT = (F(unsigned, R, 0) & lbl_803C5C7C[0].mask) == lbl_803C5C7C[0].value;
    if (isT)
        ((VR*)R)->Q6();
    int c = 0;
    if ((F(int, R, 0x14) & lbl_80405BF0) != 0 || (F(int, R, 0x18) & lbl_80405BF0) != 0)
        c = 1;
    char* g19 = G + 0x1088;
    char* g18 = G + 0x38;
    int buf[20];
    if (c && ((VR*)R)->Q0(buf)) {
        F32* rect = (F32*)((char*)buf + 4);
        if (buf[0] == 1) {
            float a = ((F32*)buf)[8];
            float b = ((F32*)buf)[5];
            float cc = ((F32*)buf)[10];
            float d = ((F32*)buf)[7];
            if (!(a < lbl_8037F73C[0])) {
                rect[0] = b;
                rect[2] = b + a;
            } else {
                rect[0] = b + a;
                rect[2] = b;
            }
            if (!(cc < lbl_8037F73C[0])) {
                rect[1] = d;
                rect[3] = d + cc;
            } else {
                rect[1] = d + cc;
                rect[3] = d;
            }
        } else if (buf[0] == 2)
            fn_802378E0(rect, (F32*)((char*)buf + 0x2c));
        char* node = F(char*, G, 0x10e4);
        PList* list = (PList*)(node + 0x5c);
        if (list->clearOnFree) {
            if (list->data)
                memset(list->data, 0, list->cap * 4);
        }
        list->count = 0;
        int hit;
        if (F(float, node, 8) < rect[0])
            hit = 0;
        else if (F(float, node, 0) > rect[2])
            hit = 0;
        else if (F(float, node, 4) > rect[3])
            hit = 0;
        else
            hit = !(F(float, node, 0xc) < rect[1]);
        if (hit) {
            for (char* it = F(char*, node, 0x10); it; it = F(char*, it, 0x1c))
                list->Add(F(char*, it, 0x14));
            if (F(char*, node, 0x20))
                fn_8002E788(F(char*, node, 0x20), list, rect);
            if (F(char*, node, 0x24))
                fn_8002E788(F(char*, node, 0x24), list, rect);
            if (F(char*, node, 0x28))
                fn_8002E788(F(char*, node, 0x28), list, rect);
            if (F(char*, node, 0x2c))
                fn_8002E788(F(char*, node, 0x2c), list, rect);
        }
        int n = list->count;
        GP(char)* arr = 0;
        if (n)
            arr = list->data;
        for (int i = 0; i < n; i++) {
            char* h = fn_8021EC98(R, arr[i], S);
            if (h) {
                F(char*, h, 0x20) = p;
                F(int, h, 0x28) = F(int, p, 0x14);
                F(int, h, 0x24) = 0;
                F(int, h, 0x30) = 1;
                F(char*, p, 0x14) = h;
            }
        }
    }
    char* h1 = fn_8021EC98(R, g19, S);
    if (h1)
        Hook(h1, p);
    char* h2 = fn_8021EC98(R, g18, S);
    if (h2)
        Hook(h2, p);
    if (isT)
        ((VR*)R)->Q7();
    fn_801BCE44(4);
}
