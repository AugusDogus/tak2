#include "port/types.h"
struct M16 {
    F32 f[16];
    M16& operator=(const M16& o) {
        f[0]=o.f[0]; f[1]=o.f[1]; f[2]=o.f[2]; f[3]=o.f[3]; f[4]=o.f[4]; f[5]=o.f[5]; f[6]=o.f[6]; f[7]=o.f[7];
        f[8]=o.f[8]; f[9]=o.f[9]; f[10]=o.f[10]; f[11]=o.f[11]; f[12]=o.f[12]; f[13]=o.f[13]; f[14]=o.f[14]; f[15]=o.f[15];
        return *this;
    }
};
struct O { char pad[0xa4]; S32 ia4; M16 ma8; char pad2[0xf8 - 0xe8]; M16 mf8; M16 m138; };
extern "C" int Matrix__InvertOrthonormal(M16*, M16*);
extern "C" int DynamicBoneChain__SetRootTransform(O* o, int flag, M16* m) {
    o->ia4 = flag;
    if (flag) {
        o->ma8 = *m;
    } else {
        o->mf8 = *m;
        Matrix__InvertOrthonormal(m, &o->m138);
    }
}
