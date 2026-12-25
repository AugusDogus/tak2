#include "port/types.h"
extern "C" { extern GP(char) lbl_804055D4; int strlen(const char*); int sprintf(char*, const char*, ...); }
struct S { char pad[0x18]; GP(char) var;
    void Name(char* name) {
        for (char* p = name; *p; p++) {
            if (*p == '.') { *p = 0; break; }
        }
        if (var) delete var;
        var = new char[strlen(name) + strlen(lbl_804055D4) + 5];
        sprintf(var, "%s%s.var", lbl_804055D4, name);
    }
};
extern "C" void fn_801B52F8(S* s, char* name) { s->Name(name); }
