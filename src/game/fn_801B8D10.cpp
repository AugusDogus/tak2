#include "port/types.h"
extern "C" { extern S32 gFileError; S32* FileHandle__AllocSlot(); int FileHandle__OpenPath(S32*, int, S32*, int); }
extern "C" S32* FileHandle__Open(int name, S32* err, int mode) {
    S32* e = FileHandle__AllocSlot();
    if (!e) {
        if (err) *err = gFileError;
    } else {
        if (FileHandle__OpenPath(e, name, err, mode)) return e;
    }
    return 0;
}
