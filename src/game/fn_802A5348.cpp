// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801C0258=0 PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* fn_801C0258(const char*);
void* fn_80273AA0(const char*, void*, int);
char* fn_80274F60(int, const char*, void*, void*);
void fn_801C0230(char*, const char*);
void fn_802A5430(void*, int, char*);
void* fn_80273E4C(const char*, void*);
struct ScriptThread { char pad[4]; U8 flags; char pad2[0x18 - 5]; GP(void) source; };
struct AnimScript { char pad[0xf0]; GP(ScriptThread) threads[1]; };
}
extern "C" int fn_802A5348(AnimScript* s, int idx, const char* name, int type, int start)
{
    char* code = fn_801C0258(name);
    if (code == 0) {
        void* file = fn_80273AA0(name, 0, 0);
        if (file == 0) return 0;
        code = fn_80274F60(type, "1000", file, 0);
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
