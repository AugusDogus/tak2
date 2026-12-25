#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
int ts_PopInt(void* o, int ch);
void fn_80284458(char* e, int flag);
}
// Calls fn_80284458 on the entry with the channel value as a flag.
extern "C" void Protagonist__EnableAttachers(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 1);
    int flag = ts_PopInt(o, ch) != 0;
    fn_80284458(e, flag);
}
