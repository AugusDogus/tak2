#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj { char pad[0x28]; VS2(a) virtual void Gone(); };
struct Sub { char pad[4]; VS4(a) virtual int Q(); };
struct Arr { GP(GP(char)) data; S32 count; };
extern "C" {
int fn_802C4FC8(void*);
int fn_802C5024(void*);
void fn_80266FD0(void*, void*, int);
int fn_802C502C(void*, void*, void*, void*, int);
int fn_80265CC4(void*, void*);
void fn_80265D7C(void*, void*, void*);
void fn_80267088(void*, void*);
}
static inline char* ToObj(char* e) { return e ? e - 0x2c : 0; }
extern "C" void fn_80266CB4(char* o, void* x, char* y, void* z)
{
    if (!F(char*, o, 0x17c))
        return;
    if (!fn_802C4FC8(F(char*, o, 0x17c)))
        return;
    int j = 1;
    fn_80266FD0(o, y, fn_802C5024(F(char*, o, 0x17c)));
    F(int, F(char*, y, 0x10), 4) = fn_802C502C(F(char*, o, 0x17c), x, F(char*, F(char*, y, 0x10), 0), F(char*, y, 0x18), 1);
    Arr* A = F(Arr*, y, 0x14);
    char* cur = 0;
    if (A->count > 0)
        cur = ToObj(A->data[0]);
    for (int i = 0; i < F(Arr*, y, 0x10)->count; ) {
        char* tgt = ToObj(F(Arr*, y, 0x10)->data[i]);
        i++;
        char* node = tgt + 0x2c;
        if (cur && F(int, cur, 0x2c) < F(int, tgt, 0x2c)) {
            do {
                ((Obj*)cur)->Gone();
                int jj = j;
                j++;
                char* nx = 0;
                if (jj < F(Arr*, y, 0x14)->count)
                    nx = ToObj(F(Arr*, y, 0x14)->data[jj]);
                cur = nx;
            } while (cur && F(int, cur, 0x2c) < F(int, tgt, 0x2c));
        }
        int m = fn_80265CC4(tgt, z);
        int has = F(int, tgt, 0x20) != 0;
        if (((Sub*)node)->Q() == 0)
            ((Obj*)tgt)->Gone();
        else if (m != 0 && !has)
            fn_80265D7C(tgt, o, z);
        if (cur && F(int, cur, 0x2c) == F(int, tgt, 0x2c)) {
            int jj = j;
            j++;
            char* nx = 0;
            if (jj < F(Arr*, y, 0x14)->count)
                nx = ToObj(F(Arr*, y, 0x14)->data[jj]);
            cur = nx;
        }
    }
    while (cur) {
        ((Obj*)cur)->Gone();
        int jj = j;
        j++;
        char* nx = 0;
        if (jj < F(Arr*, y, 0x14)->count)
            nx = ToObj(F(Arr*, y, 0x14)->data[jj]);
        cur = nx;
    }
    fn_80267088(o, y);
}
