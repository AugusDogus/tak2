#include "port/types.h"
extern "C" {
extern char lbl_8037A914[];              // trailing characters to strip
int fn_80190E70(const char*);            // strlen
int fn_801C4394(int, const char*);       // char in set
}
// Strip trailing blanks/line ends.
extern "C" void fn_801C43FC(char* s)
{
    int n = fn_80190E70(s);
    char* p = (char*)(n + (unsigned)s);
    while (n > 0 && fn_801C4394((signed char)p[-1], lbl_8037A914)) {
        *--p = 0;
        n--;
    }
}
