#include "port/types.h"
extern "C" { extern GP(char) lbl_804055D4; int fn_80190E70(const char*); int fn_8018E650(char*, const char*, ...); }
struct S { char pad[0x18]; GP(char) var;
    void Name(char* name) {
        for (char* p = name; *p; p++) {
            if (*p == '.') { *p = 0; break; }
        }
        if (var) delete var;
        var = new char[fn_80190E70(name) + fn_80190E70(lbl_804055D4) + 5];
        fn_8018E650(var, "%s%s.var", lbl_804055D4, name);
    }
};
extern "C" void fn_801B52F8(S* s, char* name) { s->Name(name); }
