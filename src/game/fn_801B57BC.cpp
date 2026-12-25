#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803795D8[], lbl_803795F0[];     // error formats "Cannot save table <%s>." / "Error creating '%s' for output."
void* File_Open(char*, int, int);
int File_Write(void*, void*, int);
void File_Close(void*, int);
void fn_801B52F8(void*, char*);
int sprintf(char*, const char*, ...);
int strlen(char*);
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
            sprintf(buf, lbl_803795D8, V8());
            return 0;
        }
        fn_801B52F8(this, name);
        void* f = File_Open(var, 1, 0);
        if (!f) {
            sprintf(buf, lbl_803795F0, var);
            return 0;
        }
        int ver;
        int i;
        int len;
        ver = V9();
        File_Write(f, &ver, 4);
        File_Write(f, &n1, 4);
        File_Write(f, &n2, 4);
        for (i = 0; i < n1; i++) {
            len = strlen((char*)p1[i]) + 1;
            File_Write(f, &len, 4);
            File_Write(f, p1[i], len);
        }
        for (i = 0; i < n2; i++) {
            len = strlen((char*)p2[i]) + 1;
            File_Write(f, &len, 4);
            File_Write(f, p2[i], len);
        }
        len = 12;
        File_Write(f, &len, 4);
        for (i = 0; i < n1; i++)
            for (int j = 0; j < n2; j++) File_Write(f, &grid[i * n2 + j], 12);
        if (f) File_Close(f, 3);
        return 1;
    }
};
extern "C" int fn_801B57BC(S* s, char* name) { return s->Save(name); }
