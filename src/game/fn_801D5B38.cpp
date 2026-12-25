#include "port/types.h"
#include "game/array.h"
extern "C" {
extern GP(char) gActorMgr;
extern S32 kClass_Simple[];   // { value, mask }
int strlen(const char* s);   // strlen
int strncasecmp(const char* a, const char* b, int n);   // strncmp
}
// Add to arr every global object (both lists) whose flags match the marker and whose name starts with `name`; returns how many.
extern "C" int fn_801D5B38(Array<GP(char)>* arr, const char* name)
{
    int count = 0;
    int n = strlen(name);
    char* g = gActorMgr;
    char* it = PORT_F(char*, g, 0x2c);
    if (it) do {
        char* o = PORT_F(char*, it, 0);
        if ((PORT_F(S32, o, 0) & kClass_Simple[1]) == kClass_Simple[0] && strncasecmp(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name, n) == 0) {
            count++;
            char* te = o;
            arr->Add(te);
        }
        g = gActorMgr;
        if (it) it = PORT_F(char*, it, 0x14);
        else it = PORT_F(char*, g, 0x2c);
    } while (it);
    g = gActorMgr;
    it = PORT_F(char*, g, 0x20);
    if (it) do {
        char* o = PORT_F(char*, it, 0);
        if ((PORT_F(S32, o, 0) & kClass_Simple[1]) == kClass_Simple[0] && strncasecmp(PORT_F(char*, PORT_F(char*, o, 0x80), 0x94) + 0x20, name, n) == 0) {
            count++;
            char* te = o;
            arr->Add(te);
        }
        g = gActorMgr;
        if (it) it = PORT_F(char*, it, 0x14);
        else it = PORT_F(char*, g, 0x20);
    } while (it);
    return count;
}
