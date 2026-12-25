#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/alloc.h"

extern "C" {
extern char lbl_80345524[];   // "%d"-style suffix format
extern char lbl_803D5340[];   // message dispatcher
char* fn_802AB73C(void*, void*, S32*);
int fn_802AB650(void*, void*);
int fn_8018E650(char*, const char*, ...);     // sprintf
int fn_80190E70(const char*);                 // strlen
char* fn_80190DEC(char*, const char*);        // strcpy
char* fn_80190CB4(char*, const char*);        // strcat
char* fn_801BA0CC(int, int);                  // aligned alloc
}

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
    S32 clearOnFree;
    S32 f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int c, int g, int clr = 0)
    {
        data = PORT_NEW_ARR(T, c);
        count = 0;
        cap = c;
        grow = g;
        clearOnFree = clr;
        f14 = 0;
    }
    ~Array()
    {
        if (data) PORT_DELETE(data);
    }
    void Clear()
    {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
    T& operator[](int i) { return data[i]; }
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
};
extern "C" int fn_801D5B38(Array<GP(char)>*, const char*);   // find objects by name
extern "C" void fn_801CA81C(void*, int, int, void*, void*);

// Send message 0x2000c to every object named <arg0><arg1 as number>.
extern "C" void fn_8000568C(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    char num[16];
    int id = fn_802AB650(a, b);
    void* from = F(void*, a, 0xc8);
    fn_8018E650(num, lbl_80345524, id);
    int len = fn_80190E70(name);
    len += fn_80190E70(num);
    char* full = fn_801BA0CC(len + 1, 8);
    fn_80190DEC(full, name);
    fn_80190CB4(full, num);
    Array<GP(char)>* objs = new Array<GP(char)>(8, 8);
    int n = fn_801D5B38(objs, full);
    for (int i = 0; i < n; i++) fn_801CA81C(lbl_803D5340, 0x2000c, 0, from, (*objs)[i]);
    if (own && name) delete[] name;
    if (full) delete[] full;
    if (objs) {
        objs->Clear();
        delete objs;
    }
}
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=0 PPC_RET=fn_802AB73C=0x92600000,fn_801D5B38=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0,fn_801D5B38=0
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0x92600000,fn_801D5B38=3,fn_801BA0CC=0
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0x92600000,fn_801D5B38=1 PPC_SEEDSTUB=1
