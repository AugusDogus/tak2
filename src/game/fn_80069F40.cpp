#include "math/vec.h"
extern "C" {
extern char* lbl_8040577C;
extern char lbl_803D3C58[];
extern char lbl_803E0300[];
void fn_801CEB18(char*, char*);
void fn_801B20C4(Vec3f);
}
// Set gravity and register the two global tables (owns its literals).
extern "C" int fn_80069F40(void)
{
    Vec3f c(0.0f, -9.81f, 0.0f);
    fn_801B20C4(c);
    fn_801CEB18(lbl_8040577C, lbl_803D3C58);
    fn_801CEB18(lbl_8040577C, lbl_803E0300);
    return 1;
}
