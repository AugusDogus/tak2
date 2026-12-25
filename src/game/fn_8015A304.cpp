#include "port/types.h"
#include "game/vtab.h"
struct O { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS7(d) virtual S32 F(char*, int, int); };
struct V { char pad[4]; VS8(a) VS8(b) virtual S32 G(char*, int, int); };
extern "C" U32 lbl_803C5D4C[];
extern "C" S32 lbl_80407070;
extern "C" S32 lbl_80407084;
extern "C" int fn_8015A304(V* p, char* o, int a, S32* r1, S32* r2) {
    if ((PORT_F(U32, o, 0) & lbl_803C5D4C[1]) == lbl_803C5D4C[0]) return 0;
    if (PORT_F(S32, o, 0x1fc) == 0xb0 && PORT_F(S32, p, 0x19c)) {
        if (PORT_F(S32, o, 0x5c8) != lbl_80407070) {
            PORT_F(S32, o, 0x510) = 1;
            PORT_F(S32, o, 0x508) = 1;
            *r1 = ((O*)o)->F(PORT_F(GP(char), p, 0), a, 0);
            PORT_F(S32, o, 0x510) = 0;
            *r2 = p->G(o, a, 1);
        } else {
            *r1 = lbl_80407084;
            *r2 = p->G(o, a, 0);
        }
        return 1;
    }
    return 0;
}
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=0x803C5D4C=7,0x803C5D50=0xff,0x93000000=6,0x930001fc=0xb0,a1+0x19c=1,0x930005c8=5,0x80407070=6
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=0x803C5D4C=7,0x803C5D50=0xff,0x93000000=6,0x930001fc=0xb0,a1+0x19c=1,0x930005c8=6,0x80407070=6
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=0x803C5D4C=7,0x803C5D50=0xff,0x93000000=7
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=0x803C5D4C=7,0x803C5D50=0xff,0x93000000=6,0x930001fc=0xb1
// ppcdiff-run: PPC_ARGS=a2=0x93000000 PPC_POKE=0x803C5D4C=7,0x803C5D50=0xff,0x93000000=6,0x930001fc=0xb0,a1+0x19c=0
