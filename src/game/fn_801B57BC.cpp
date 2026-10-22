#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190E70=1 PPC_FEWVALS=2
#include "game/vtab.h"
extern "C" {
extern char lbl_803795D8[], lbl_803795F0[];     // error formats "Cannot save table <%s>." / "Error creating '%s' for output."
void* fn_801BF5C4(char*, int, int);
int fn_801BFA14(void*, void*, int);
void fn_801BF510(void*, int);
void fn_801B52F8(void*, char*);
int fn_8018E650(char*, const char*, ...);
int fn_80190E70(char*);
}
struct O { S32 x; };
struct E { S32 a; F32 b, c; };
struct T {
    VS8(a) virtual char* V8(); virtual int V9();
};
struct S : T {
    GP(E) grid; S32 n1, n2; GP(GP(O)) p1; GP(GP(O)) p2; GP(char) var;
    int Save(char* name) {
        char buf[0x68];
        if (!grid) {
            fn_8018E650(buf, lbl_803795D8, V8());
            return 0;
        }
        fn_801B52F8(this, name);
        void* f = fn_801BF5C4(var, 1, 0);
        if (!f) {
            fn_8018E650(buf, lbl_803795F0, var);
            return 0;
        }
        int ver;
        int i;
        int len;
        ver = V9();
        fn_801BFA14(f, &ver, 4);
        fn_801BFA14(f, &n1, 4);
        fn_801BFA14(f, &n2, 4);
        for (i = 0; i < n1; i++) {
            len = fn_80190E70((char*)p1[i]) + 1;
            fn_801BFA14(f, &len, 4);
            fn_801BFA14(f, p1[i], len);
        }
        for (i = 0; i < n2; i++) {
            len = fn_80190E70((char*)p2[i]) + 1;
            fn_801BFA14(f, &len, 4);
            fn_801BFA14(f, p2[i], len);
        }
        len = 12;
        fn_801BFA14(f, &len, 4);
        for (i = 0; i < n1; i++)
            for (int j = 0; j < n2; j++) fn_801BFA14(f, &grid[i * n2 + j], 12);
        if (f) fn_801BF510(f, 3);
        return 1;
    }
};
extern "C" int fn_801B57BC(S* s, char* name) { return s->Save(name); }
