#include "port/types.h"
extern "C" {
extern S32 gFileError;
void* fn_801B8B68(int); int fn_801B92D8(void*, S32*, int); int fn_801B7C98(int, int, int, int);
}
extern "C" int FileHandle__OpenPath(S32* s, int name, S32* err, int flags) {
    int ok;
    if (flags & 1) {
        void* path = fn_801B8B68(name);
        ok = fn_801B92D8(path, &s[1], flags);
        if (ok) s[0] = 2;
    } else {
        int h = fn_801B7C98(0, name, 0, flags);
        ok = 0;
        s[1] = h;
        if (h) { ok = 1; s[0] = 1; }
    }
    if (ok) return 1;
    if (err) *err = gFileError;
    return 0;
}
