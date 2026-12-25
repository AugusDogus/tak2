#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "game/vtab.h"
extern "C" {
void* fn_801BF5C4(char*, int, int);
int fn_801BFBC8(void*, void*, int);
void fn_801BF510(void*, int);
void fn_801B52F8(void*, char*);
}
struct O { S32 x; };
struct E { S32 a; F32 b, c; };
struct T {
    VS8(a) VS2(b) virtual void V10(); VS2(c) virtual void V13(void* f, E* e, int a, int b);   // +0x70
};
struct S : T {
    GP(E) grid; S32 n1, n2; GP(GP(O)) p1; GP(GP(O)) p2; GP(char) var;
    void Clear() {
        int i;
        for (i = 0; i < n1; i++) delete p1[i];
        if (p1) delete[] p1;
        p1 = 0; n1 = 0;
        for (i = 0; i < n2; i++) delete p2[i];
        if (p2) delete[] p2;
        p2 = 0; n2 = 0;
        if (grid) { delete[] grid; grid = 0; }
    }
    int Load(char* name) {
        int i;
        Clear();
        fn_801B52F8(this, name);
        void* f = fn_801BF5C4(var, 0, 0);
        if (!f) {
            n2 = 0; n1 = 0;
        } else {
            int ver;
            int len;
            fn_801BFBC8(f, &ver, 4);
            fn_801BFBC8(f, &n1, 4);
            fn_801BFBC8(f, &n2, 4);
            p1 = (GP(O)*)new char[n1 * 4];
            p2 = (GP(O)*)new char[n2 * 4];
            for (i = 0; i < n1; i++) {
                fn_801BFBC8(f, &len, 4);
                p1[i] = (O*)new char[len];
                fn_801BFBC8(f, p1[i], len);
            }
            for (i = 0; i < n2; i++) {
                fn_801BFBC8(f, &len, 4);
                p2[i] = (O*)new char[len];
                fn_801BFBC8(f, p2[i], len);
            }
            grid = (E*)new char[n1 * n2 * 12];
            fn_801BFBC8(f, &len, 4);
            for (i = 0; i < n1; i++)
                for (int j = 0; j < n2; j++) V13(f, &grid[i * n2 + j], len, ver);
            if (f) fn_801BF510(f, 3);
        }
        V10();
        return 1;
    }
};
extern "C" int fn_801B53E8(S* s, char* name) { return s->Load(name); }
