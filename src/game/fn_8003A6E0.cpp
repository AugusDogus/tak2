#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TokenDef {
    GP(const char) name;
    S32 kind;
    S32 type;                   // 0 int, 1 float, 2 string
};
extern "C" {
extern TokenDef lbl_80373BB4[];         // token kinds
extern S32 lbl_80404E68;                // number of token kinds
}
extern "C" {
char* fn_80190DEC(char*, const char*);  // strcpy
int fn_80190E70(const char*);           // strlen
}
static inline int ReadInt(char* p) {
    int a = *F(S32*, p, 0x20);
    F(S32*, p, 0x20)++;
    int b;
    unsigned char* s = (unsigned char*)&a;
    unsigned char* d = (unsigned char*)&b;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return b;
}
static inline float ReadFloat(char* p) {
    float a = *F(F32*, p, 0x20);
    F(F32*, p, 0x20)++;
    float b;
    unsigned char* s = (unsigned char*)&a;
    unsigned char* d = (unsigned char*)&b;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return b;
}

// Read the next token of the compiled script (little-endian words): its kind, then its value
// (int, float, or a string padded to 4 bytes). 0 at an unknown kind.
extern "C" int fn_8003A6E0(char* p, int) {
    F(int, p, 0x198) = ReadInt(p);
    int i;
    for (i = 0; i < lbl_80404E68; i++)
        if (lbl_80373BB4[i].kind == F(int, p, 0x198)) break;
    if (i == lbl_80404E68) return 0;
    fn_80190DEC(p + 0x134, lbl_80373BB4[i].name);
    int type = lbl_80373BB4[i].type;
    switch (type) {
    case 0:
        F(int, p, 0x19c) = type;
        F(int, p, 0x1a0) = ReadInt(p);
        break;
    case 1:
        F(int, p, 0x19c) = type;
        F(float, p, 0x1a4) = ReadFloat(p);
        break;
    case 2:
        F(int, p, 0x19c) = type;
        fn_80190DEC(p + 0x1a8, F(char*, p, 0x20));
        F(char*, p, 0x20) += (fn_80190E70(p + 0x1a8) + 4) & ~3;
        break;
    default:
        return 0;
    }
    return 1;
}
