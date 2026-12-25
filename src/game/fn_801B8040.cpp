// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "port/types.h"
struct Entry { S32 type, size, flags; };
struct Archive { U32 flags; S32 mode; char pad8[0x18]; S32 inMemory; S32 f24; };
extern "C" {
extern GP(Archive) lbl_804055E0; extern S32 lbl_804055E4; extern S32 lbl_804055F4;
Entry* fn_801B81A8(void*, int, int);
void fn_801B8450(void*, void*);
void* fn_801B8528(Archive*, void*);
Entry* fn_801B82E0(Archive*, void*, int);
void fn_801B8EDC(void*);
}
// Find or open the stream entry `name` in the pool (or in `owner`), honouring the lookup mode.
extern "C" Entry* fn_801B8040(Archive* owner, void* name, int b, int flags) {
    int forced = 0; Archive* o = owner; int mode;
    char key[0x80];
    Entry* e;
    if (o && o->inMemory) forced = 1;
    if (!o || o->mode == 3) mode = lbl_804055F4; else mode = o->mode;
    if (forced) mode = 2;
    if (mode == 0) {
        Entry* r = fn_801B81A8(name, b, flags);
        if (r) return r;
    }
    fn_801B8450(name, key);
    void* found;
    if (owner) {
        found = fn_801B8528(owner, key);
    } else {
        found = 0;
        for (int i = 0; i < lbl_804055E4 && !found; i++) {
            o = &lbl_804055E0[i];
            if (!(o->flags & 0x1000)) found = fn_801B8528(o, key);
        }
    }
    if (!found) {
        if (mode == 1) {
            Entry* r = fn_801B81A8(name, b, flags);
            if (r) return r;
        }
        return 0;
    }
    e = fn_801B82E0(o, found, b);
    if (e) {
        e->flags = flags;
        fn_801B8EDC(name);
    }
    return e;
}
