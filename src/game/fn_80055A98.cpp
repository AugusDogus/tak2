#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Scene { char d[0x200]; };
extern "C" {
extern struct Scene lbl_803C5544;       // title-screen scene
void fn_80272B20(void*);
void fn_802B0D28(void*);
void fn_802B7224(void*, int);           // dtor (3 = delete)
}

// Tear down the title-screen scene.
extern "C" void fn_80055A98(void) {
    Scene* s = &lbl_803C5544;
    fn_80272B20(s);
    if (F(void*, s, 0x174)) {
        fn_802B0D28(F(void*, s, 0x174));
        F(void*, s, 0x174) = 0;
    }
    if (F(void*, s, 0x90)) {
        fn_802B7224(F(void*, s, 0x90), 3);
        F(void*, s, 0x90) = 0;
    }
}
// ppcdiff-run: PPC_POKE=0x803C56B8=0x92600000,0x803C55D4=0x92610000
// ppcdiff-run: PPC_POKE=0x803C56B8=0,0x803C55D4=0
// ppcdiff-run: PPC_POKE=0x803C56B8=0x92600000,0x803C55D4=0
