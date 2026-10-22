#include "port/types.h"
extern "C" {
extern char lbl_803631B4[];
S32 fn_801450CC(char*);
void fn_8011512C(char*, char*, float, int);
}
extern "C" void fn_80145068(char* p)
{
    fn_8011512C(PORT_F(GP(char), p, 0), lbl_803631B4, (float)fn_801450CC(p), 0);
}
