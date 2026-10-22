#include "port/types.h"
extern "C" {
extern char lbl_80405F88[4];   // random number generator object
int fn_802AB650(void* o, int ch);
int fn_801CDEFC(void* rng, int a, int b);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to a random integer from fn_801CDEFC between two channel integers.
extern "C" void fn_801E0488(char* o, int ch)
{
    int a = fn_802AB650(o, ch);
    int b = fn_802AB650(o, ch);
    fn_802AB564(o, ch, fn_801CDEFC(lbl_80405F88, b, a));
}
