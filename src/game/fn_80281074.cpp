#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80405808;
int fn_8028146C(void* n, int a);
void fn_802814FC(void* n, int a);
void fn_80280F24(void* n, int flags);
}
// Releases the id from the first list node that holds it and destroys the node when it becomes empty.
extern "C" void fn_80281074(int a)
{
    char* n = lbl_80405808;
    if (n) do {
        if (fn_8028146C(n, a)) {
            fn_802814FC(n, a);
            if (PORT_F(S32, n, 0x18) > 0) break;
            if (n == lbl_80405808) PORT_F(S32, (char*)&lbl_80405808, 0) = PORT_F(S32, n, 4);
            if (n) fn_80280F24(n, 3);
            break;
        }
        n = PORT_F(char*, n, 4);
    } while (n);
}
