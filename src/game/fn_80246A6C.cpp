#include "port/types.h"
extern "C" {
void ProtagonistGroup__RemoveAllSubgroups(void* o);
void fn_8023E12C(void* p);
}
// Runs the base step and refreshes the two members.
extern "C" void fn_80246A6C(char* o)
{
    ProtagonistGroup__RemoveAllSubgroups(o);
    fn_8023E12C(o + 0x24);
    fn_8023E12C(o + 0x30);
}
