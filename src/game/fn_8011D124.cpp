#include "port/types.h"
struct T5 { S32 w[5]; };
struct O { GP(char) name; S32 useAlt; T5 a; T5 b; GP(T5) cur; T5 c; T5 d; char pad5c[0x18]; GP(T5) target; char pad78[0x28]; S32 xa0; GP(S32) xa4; };
extern "C" GP(char) gConsole;
extern "C" int CConsole_ExecVarFile(char*, char*);
extern "C" int fn_801C1D78(char*, char*);
extern "C" void fn_8011D124(O* p)
{
    if (p->name) {
        CConsole_ExecVarFile(gConsole, p->name);
        fn_801C1D78(gConsole, p->name);
    }
    p->b = p->a;
    p->cur = &p->a;
    if (p->useAlt) p->target = &p->c;
    else p->target = &p->d;
    p->xa4 = &p->xa0;
}
