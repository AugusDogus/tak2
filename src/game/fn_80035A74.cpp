#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034BAE8[];   // ".wav" (shared string)
void fn_800385A8(char*);
int fn_8003A998(char*);
int fn_800384C4(char*, int);
int fn_80038374(char*, int, int, int); // read next token of the given kind
char* fn_80191110(const char*, const char*);   // strstr
char* fn_80190DEC(char*, const char*);         // strcpy
int fn_80038530(char*);
}

// Command type 10: scan ahead for the sound name (a token containing ".wav" after keyword
// 0x35) and store it in the definition; stops at the end of input.
extern "C" int fn_80035A74(char* p) {
    int done = 0;
    int saved = F(int, p, 0x20);
    do {
        fn_800385A8(p);
        if (F(float, p, 0x114) == 3.39e38f) {
            done = 1;
        } else if (fn_8003A998(p) && F(int, p, 0x20c) == 9) {
            fn_800384C4(p, 0x35);
            if (fn_80038374(p, 0x1d, -1, -1) && fn_80191110(p + 0x1a8, lbl_8034BAE8)) {
                done = 1;
                fn_80190DEC(F(char*, p, 0x8) + 0x80, p + 0x1a8);
            }
        }
    } while (!done);
    F(int, p, 0x20) = saved;
    return fn_80038530(p);
}
