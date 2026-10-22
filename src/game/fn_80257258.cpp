#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80191044(char*, char*, int);
}
extern "C" int fn_80257258(char* t, char* src, int len, int flag, int mode)
{
    F(char*, F(char*, t, 0xc), F(int, t, 0) * 16) = new char[len + 1];
    if (F(char*, F(char*, t, 0xc), F(int, t, 0) * 16) == 0)
        return 0;
    fn_80191044(F(char*, F(char*, t, 0xc), F(int, t, 0) * 16), src, len);
    F(char, F(char*, F(char*, t, 0xc), F(int, t, 0) * 16), len) = 0;
    if (len > F(int, t, 0x10))
        F(int, t, 0x10) = len;
    {
        int i, v;
        if (flag) {
            i = F(int, t, 0);
            v = 0;
        } else {
            i = F(int, t, 0);
            v = 1;
        }
        F(int, F(char*, t, 0xc), i * 16 + 4) = v;
    }
    switch (mode) {
    case 0:
        F(int, F(char*, t, 0xc), F(int, t, 0) * 16 + 8) = mode;
        F(int, F(char*, t, 0xc), F(int, t, 0) * 16 + 12) = 1;
        break;
    case 1:
        F(int, F(char*, t, 0xc), F(int, t, 0) * 16 + 8) = mode;
        F(int, F(char*, t, 0xc), F(int, t, 0) * 16 + 12) = mode;
        break;
    case 2:
        F(int, F(char*, t, 0xc), F(int, t, 0) * 16 + 8) = flag ^ 1;
        F(int, F(char*, t, 0xc), F(int, t, 0) * 16 + 12) = 0;
        break;
    }
    if (F(int, F(char*, t, 0xc), F(int, t, 0) * 16 + 8))
        F(int, t, 8)++;
    F(int, t, 0)++;
    return 1;
}
