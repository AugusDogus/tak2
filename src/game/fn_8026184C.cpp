#include "port/types.h"
extern "C" {
int fn_8025EFF4(void*, int);
void fn_8026249C(int);
void fn_8019C03C(int);
void fn_80313BF8(int);
}
extern "C" int fn_8026184C(char* o, int flag)
{
    if (!fn_8025EFF4(o, flag)) return 0;
    fn_8026249C(*(S32*)(o + 8));
    if (flag == 0) {
        fn_8019C03C(0);
        fn_80313BF8(0);
    } else {
        fn_8019C03C(1);
        fn_80313BF8(1);
    }
    return 1;
}
