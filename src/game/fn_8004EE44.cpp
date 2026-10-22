#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Screen { char d[0x198]; virtual ~Screen(); };
struct Screens {
    char pad[0x88];
    GP(Screen) s88;
    char pad2[0x98 - 0x8c];
    GP(Screen) s98;
    GP(Screen) s9c;
    GP(Screen) sa0;
    GP(Screen) sa4;
    GP(Screen) sa8;
    GP(Screen) sac;
    GP(Screen) sb0;
    GP(Screen) sb4;
    GP(Screen) sb8;
    GP(Screen) sbc;
};
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
}
#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }
#define SCREENS F(Screens*, lbl_80404EDC, 0xdc)

// Delete all front-end screens.
extern "C" void fn_8004EE44(void) {
    SAFE_DELETE(SCREENS->s88);
    SAFE_DELETE(SCREENS->s98);
    SAFE_DELETE(SCREENS->s9c);
    SAFE_DELETE(SCREENS->sa0);
    SAFE_DELETE(SCREENS->sa4);
    SAFE_DELETE(SCREENS->sa8);
    SAFE_DELETE(SCREENS->sac);
    SAFE_DELETE(SCREENS->sb0);
    SAFE_DELETE(SCREENS->sb4);
    SAFE_DELETE(SCREENS->sb8);
    SAFE_DELETE(SCREENS->sbc);
}
