#include "port/types.h"
struct Scene { char pad[0x90]; GP(void) music; char pad94[0x174 - 0x94]; GP(void) movie; char pad178[0x200 - 0x178]; };
extern "C" {
extern struct Scene lbl_803C5544;       // title-screen scene
void fn_80272B20(void*);
void fn_802B0D28(void*);
void fn_802B7224(void*, int);           // dtor (3 = delete)
}

// Tear down the title-screen scene.
extern "C" void fn_80055A98(void) {
    fn_80272B20(&lbl_803C5544);
    if (lbl_803C5544.movie) {
        fn_802B0D28(lbl_803C5544.movie);
        lbl_803C5544.movie = 0;
    }
    if (lbl_803C5544.music) {
        fn_802B7224(lbl_803C5544.music, 3);
        lbl_803C5544.music = 0;
    }
}
// ppcdiff-run: PPC_POKE=0x803C56B8=0x92600000,0x803C55D4=0x92610000
// ppcdiff-run: PPC_POKE=0x803C56B8=0,0x803C55D4=0
// ppcdiff-run: PPC_POKE=0x803C56B8=0x92600000,0x803C55D4=0
