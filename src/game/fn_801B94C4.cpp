#include "port/types.h"
extern "C" int gFileError;
extern "C" int fn_801B94C4(S32* s) {
    gFileError = 0;
    return s[2];
}
