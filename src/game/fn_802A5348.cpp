// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* fn_801C0258(const char*);
void* dblLoad(const char*, void*, int);
char* dblFindSection(int, const char*, void*, void*);
void fn_801C0230(char*, const char*);
void fn_802A5430(void*, int, char*);
void* fn_80273E4C(const char*, void*);
struct ScriptThread { char pad[4]; U8 flags; char pad2[0x18 - 5]; GP(void) source; };
struct AnimScript { char pad[0xf0]; GP(ScriptThread) threads[1]; };
}
extern "C" int AnimScript__LoadThread(AnimScript* s, int idx, const char* name, int type, int start)
{
    char* code = fn_801C0258(name);
    if (code == 0) {
        void* file = dblLoad(name, 0, 0);
        if (file == 0) return 0;
        code = dblFindSection(type, "1000", file, 0);
        fn_801C0230(code, name);
    }
    if (code != 0) {
        if (start == 0) return 1;
        int unused;
        fn_802A5430(s, idx, code);
        s->threads[idx]->source = fn_80273E4C(name, &unused);
        if ((unsigned)idx <= 2)
            s->threads[idx]->flags |= 2;
        return 1;
    }
    return 0;
}
