#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 gCollision;
extern const char lbl_8037B0A8[];
extern const F32 lbl_8037B1C8[];
char* dblFindSection(int id, const char* name, int h, int z);
void fn_80281F80(int p, char* e);
int fn_8021CF54(int g, int a, int b);
}
// Commit the item under construction (+0x15c): binds it to resource h, clears the entry's flag bit, appends it to the list at +0x114.
extern "C" void fn_801CD090(char* o, int h)
{
    F(int, F(char*, o, 0x15c), 0xc) = h;
    char* e = dblFindSection(0x68, lbl_8037B0A8, F(int, F(char*, o, 0x15c), 0xc), 0);
    F(unsigned, e, 0x14) &= ~0x40000000;
    fn_80281F80(F(int, F(char*, F(char*, o, 0x15c), 8), 0x88), e);
    int g = gCollision;
    F(unsigned, F(char*, F(char*, o, 0x15c), 8), 0x84) |= 4;
    F(int, F(char*, o, 0x15c), 0x10) = fn_8021CF54(g, F(int, F(char*, F(char*, o, 0x15c), 8), 0x8c), F(int, F(char*, o, 0x15c), 0xc));
    F(float, F(char*, o, 0x15c), 0x1c) = lbl_8037B1C8[0];
    char* l = o + 0x114;
    char* it = F(char*, o, 0x15c);
    if (F(char*, l, 0) == 0) {
        F(char*, l, 4) = it;
        F(char*, l, 0) = it;
        F(char*, it, 4) = 0;
        F(char*, it, 0) = 0;
    } else {
        F(char*, it, 4) = 0;
        F(char*, it, 0) = F(char*, l, 4);
        F(char*, F(char*, l, 4), 4) = it;
        F(char*, l, 4) = it;
    }
    F(int, l, 0xc) = F(int, l, 0xc) + 1;
    F(int, o, 0x15c) = 0;
    F(int, o, 0x154) = 1;
}
