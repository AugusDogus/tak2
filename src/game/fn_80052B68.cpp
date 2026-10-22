#include "port/types.h"
// Clear the two words at +0xf4/+0xf8 (last first).
extern "C" void fn_80052B68(char* p) {
    int z = 0;
    S32* q = (S32*)(p + 0xf8);
    for (int i = 1; i >= 0; i--) *q-- = z;
}
