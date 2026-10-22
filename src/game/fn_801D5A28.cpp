// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" {
extern GP(char) lbl_80405778;
extern S32 lbl_803C5D1C[];   // { value, mask }
int fn_80190C20(const char* a, const char* b);   // strcmp
}
// Find the object called name among the global objects (two lists, +0x2c then +0x20) whose flags match the marker.
extern "C" char* fn_801D5A28(const char* name)
{
    char* g = lbl_80405778;
    char* n = PORT_F(char*, g, 0x2c);
    if (n) do {
        char* o = PORT_F(char*, n, 0);
        if ((PORT_F(S32, o, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0] && fn_80190C20(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name) == 0) return o;
        g = lbl_80405778;
        if (n) n = PORT_F(char*, n, 0x14);
        else n = PORT_F(char*, g, 0x2c);
    } while (n);
    n = PORT_F(char*, g, 0x20);
    if (n) do {
        char* o = PORT_F(char*, n, 0);
        if ((PORT_F(S32, o, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0] && fn_80190C20(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name) == 0) return o;
        g = lbl_80405778;
        if (n) n = PORT_F(char*, n, 0x14);
        else n = PORT_F(char*, g, 0x20);
    } while (n);
    return 0;
}
