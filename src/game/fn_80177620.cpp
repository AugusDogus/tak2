// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff: vfill=3 vstk=0 vargs=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
void fn_8017A6A8(char* sub, char* buf, int save);
}
struct Base { char pad[4]; VS8(a) VS8(b) VS8(c) VS1(d) virtual int Sync(char* buf, int save); };
#define FIELDS(X) \
    X(S32, 0x944, 0x0) X(S32, 0x948, 0x4) X(F32, 0x94c, 0x8) X(F32, 0x950, 0xc) X(S32, 0x954, 0x10) \
    X(S32, 0x95c, 0x14) X(S32, 0x998, 0x1c) X(F32, 0x99c, 0x20) X(F32, 0x9a0, 0x24) X(F32, 0x9a4, 0x28) \
    X(F32, 0x9b4, 0x2c) X(F32, 0x9d0, 0x30) X(F32, 0x9d4, 0x34) X(F32, 0x9ec, 0x38) X(F32, 0x9f0, 0x3c) \
    X(F32, 0xa00, 0x40) X(S32, 0xa04, 0x44) X(S32, 0xa08, 0x48) X(F32, 0xa18, 0x4c) X(F32, 0xa28, 0x50) \
    X(F32, 0xa2c, 0x54) X(S32, 0xa4c, 0x58) X(F32, 0xa54, 0x5c) X(F32, 0xa58, 0x60) X(Vec3f, 0xbe0, 0x64) \
    X(Vec3f, 0xbec, 0x70) X(F32, 0x934, 0x18)
// Checkpoint sync of the ride state: the base class syncs first (virtual slot 25), then the state's own fields are
// written to the buffer (save != 0) or read back from it, and the sub-object at +0xa5c syncs at buf + 0x7c.
extern "C" int fn_80177620(char* s, char* buf, int save)
{
    int r = ((Base*)s)->Sync(buf, save);
    if (save) {
#define X(T, so, bo) F(T, buf, bo) = F(T, s, so);
        FIELDS(X)
#undef X
    } else {
#define X(T, so, bo) F(T, s, so) = F(T, buf, bo);
        FIELDS(X)
#undef X
    }
    fn_8017A6A8(s + 0xa5c, buf + 0x7c, save);
    return r;
}
