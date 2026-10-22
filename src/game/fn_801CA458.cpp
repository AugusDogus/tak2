#include "port/types.h"
extern "C" {
extern char lbl_8037B9D8[];   // vtable
extern char lbl_803D5340[];   // global registry
void fn_801CA60C(void* set, void* node);
void fn_801CA6A0(void* registry, void* node);
void fn_801BB9E0(void* p);    // operator delete
}
// Destructor (deleting form when flags & 1): leaves its set, leaves the global registry.
extern "C" void fn_801CA458(char* o, int flags)
{
    PORT_F(void*, o, 0x18) = lbl_8037B9D8;
    if (PORT_F(void*, o, 0x10)) {
        fn_801CA60C(PORT_F(void*, o, 0x10), o);
        PORT_F(S32, o, 0x10) = 0;
    }
    fn_801CA6A0(lbl_803D5340, o);
    if (flags & 1) fn_801BB9E0(o);
}
