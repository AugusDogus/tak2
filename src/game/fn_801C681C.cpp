#include "port/types.h"
extern "C" char* lbl_804056A8;           // script blob cursor
// Is the current record's type (+4) 2?
extern "C" int fn_801C681C(void)
{
    return *(S32*)(lbl_804056A8 + 4) == 2;
}
