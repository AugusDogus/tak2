#include "port/types.h"
extern "C" {
extern const char lbl_8037C8B8[];
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_80190C20(const char* a, const char* b);   // strcmp
char* fn_801D5A28(const char* name);
void fn_802AB564(void* o, int ch, char* v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to the global object named by the name argument (0 for an empty/default name).
extern "C" void fn_801DFCBC(char* o, int ch)
{
    int own;
    char* r;
    char* name = fn_802AB73C(o, ch, &own);
    if (name == 0 || fn_80190C20(name, lbl_8037C8B8) == 0) {
        r = 0;
    } else {
        r = fn_801D5A28(name);
        if (own) fn_801BBA44(name);
    }
    fn_802AB564(o, ch, r);
}
