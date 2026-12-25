#include "port/types.h"
extern "C" {
void fn_802FDF9C(char* b, char* c);
void Water__JoinPath(char* a, char* b, char* buf);
int fn_801C211C(int g, char* b, char* buf);
int CConsole_ExecVarFile(int g, char* b);
int fn_801C1D78(int g, char* b);
extern S32 gConsole;
}
struct C { char pad[0xc]; char a, b, c, d, e, f; };
extern "C" int Water__ExecutePoolScript(char* a, char* b, C* c) {
    char buf[0x100];
    fn_802FDF9C(b, (char*)c);
    Water__JoinPath(a, b, buf);
    fn_801C211C(gConsole, b, buf);
    int r = CConsole_ExecVarFile(gConsole, b);
    fn_801C1D78(gConsole, b);
    c->d = 1;
    c->a = 1;
    c->e = 0;
    c->f = 0;
    c->b = 0;
    return r;
}
