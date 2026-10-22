#include "port/types.h"
struct TokenDef {
    GP(const char) name;
    S32 kind;
    S32 type;                   // 0 int, 1 float, 2 string
};
extern "C" {
extern TokenDef lbl_80373BB4[];         // token kinds
extern S32 lbl_80404E68;                // number of token kinds
}

// Name of a token kind (0 if unknown).
extern "C" const char* fn_8003A928(char*, int kind) {
    int i;
    for (i = 0; i < lbl_80404E68; i++)
        if (kind == lbl_80373BB4[i].kind) break;
    if (i == lbl_80404E68) return 0;
    return lbl_80373BB4[i].name;
}
