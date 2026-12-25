#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_801554D0(char*);
void fn_80086358(char*, int);
void fn_8010F7AC(char*, int);
void fn_80294BF0(char*);                      // release effect
}
struct V3 { F32 x, y, z; };
struct PosProp { char pad[4]; virtual void Set(V3*); };
struct Speed { F32 v; F32 rest[5]; };
struct SpeedProp { char pad[4]; virtual void Set(Speed*); virtual void Get(Speed*); };
struct Pair { U8 a, b; void Set(U8 x, U8 y) { a = x; b = y; } };
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_AFTER=V@93000014:a2+0=0xbf800000 PPC_POKE=0x92000000=0x92100000,0x92106374=2,0x921003ec=0x92200000,0x92200004=0x92210000,0x92210010=0,0x92210014=0x93000014,0x921003f8=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x9300000c,0x920001f8=1,0x92000204=0x92500000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_AFTER=V@93000014:a2+0=0x3f800000 PPC_POKE=0x92000000=0x92100000,0x92106374=3,0x921003ec=0x92200000,0x92200004=0x92210000,0x92210010=0,0x92210014=0x93000014,0x921003f8=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x9300000c,0x920001f8=0,0x92000204=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_AFTER=V@93000014:a2+0=0x3f800000 PPC_POKE=0x92000000=0x92100000,0x92106374=2,0x921003ec=0x92200000,0x92200004=0x92210000,0x92210010=0,0x92210014=0x93000014,0x921003f8=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x9300000c,0x920001f8=1,0x92000204=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_AFTER=V@93000014:a2+0=0xbf800000 PPC_POKE=0x92000000=0x92100000,0x92106374=1,0x921003ec=0x92200000,0x92200004=0x92210000,0x92210010=0,0x92210014=0x93000014,0x921003f8=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x9300000c,0x920001f8=0,0x92000204=0x92500000
// Leave the state: restore the saved body/controller bytes and mode, reset the animation, then re-enable input when the
// body's speed query is below the threshold, clear the pending flag and release the held effect.
static inline void SetMode(char* w, int m) { fn_80086358(w + 0x50, 0x6a); F(S32, w, 0x3a4) = m; }
extern "C" void fn_80161798(char* o) {
    fn_801554D0(o + 0x110);
    F(U8, F(GP(char), o, 0), 0x6330) = F(U8, o, 0x209);
    F(U8, F(GP(char), o, 0), 0x632f) = F(U8, o, 0x208);
    F(Pair, F(GP(char), o, 0xf0), 0x28e0).Set(F(U8, o, 0x20a), F(U8, o, 0x20b));
    if (F(S32, F(GP(char), o, 0), 0x6374) == 2) F(S32, F(GP(char), o, 0), 0x6374) = F(S32, o, 0x224);
    SetMode(F(GP(char), o, 0) + 0x5bfc, 1);
    F(F32, F(GP(char), o, 0xf0), 0x2800) = 0.0f;
    F(GP(PosProp), F(GP(char), o, 0), 0x3f8)->Set(&F(V3, o, 0x1e4));
    Speed v;
    F(GP(SpeedProp), F(GP(char), o, 0), 0x3ec)->Get(&v);
    if (!(v.v >= 0.0f)) fn_8010F7AC(F(GP(char), o, 0), 0);
    if (F(S32, o, 0x1f8)) F(S32, o, 0x1f8) = 0;
    if (F(GP(char), o, 0x204)) {
        fn_80294BF0(F(GP(char), o, 0x204));
        F(GP(char), o, 0x204) = 0;
    }
}
