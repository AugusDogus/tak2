#include "port/types.h"
#include "game/array.h"
extern "C" {
extern GP(char) lbl_80405778;
extern S32 lbl_803C5D1C[];   // { value, mask }
int fn_80190E70(const char* s);   // strlen
int fn_80190EDC(const char* a, const char* b, int n);   // strncmp
}
// Add to arr every global object (both lists) whose flags match the marker and whose name starts with `name`; returns how many.
extern "C" int fn_801D5B38(Array<GP(char)>* arr, const char* name)
{
    int count = 0;
    int n = fn_80190E70(name);
    char* g = lbl_80405778;
    char* it = PORT_F(char*, g, 0x2c);
    if (it) do {
        char* o = PORT_F(char*, it, 0);
        if ((PORT_F(S32, o, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0] && fn_80190EDC(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name, n) == 0) {
            count++;
            char* te = o;
            arr->Add(te);
        }
        g = lbl_80405778;
        if (it) it = PORT_F(char*, it, 0x14);
        else it = PORT_F(char*, g, 0x2c);
    } while (it);
    g = lbl_80405778;
    it = PORT_F(char*, g, 0x20);
    if (it) do {
        char* o = PORT_F(char*, it, 0);
        if ((PORT_F(S32, o, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0] && fn_80190EDC(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name, n) == 0) {
            count++;
            char* te = o;
            arr->Add(te);
        }
        g = lbl_80405778;
        if (it) it = PORT_F(char*, it, 0x14);
        else it = PORT_F(char*, g, 0x20);
    } while (it);
    return count;
}
