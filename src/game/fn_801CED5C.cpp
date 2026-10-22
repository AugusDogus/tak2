#include "port/types.h"
extern "C" {
void fn_801BF868(int f);
void fn_801BF510(int f, int flags);
}
// Close the file held at +0 (flush, then close) and clear it.
extern "C" void fn_801CED5C(char* o)
{
    if (PORT_F(S32, o, 0)) {
        fn_801BF868(PORT_F(S32, o, 0));
        if (PORT_F(S32, o, 0)) fn_801BF510(PORT_F(S32, o, 0), 3);
        PORT_F(S32, o, 0) = 0;
    }
}
