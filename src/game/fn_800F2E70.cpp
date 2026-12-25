#include "port/types.h"
struct Widget { char pad[0x198]; virtual ~Widget(); };
struct Entry { S32 used; S32 pad; GP(Widget) w; };
struct Hud {
    Entry e[13];
    char pad[0x10];
    GP(Widget) ac;
    GP(Widget) b0;
    GP(Widget) b4;
    GP(Widget) b8;
    GP(Widget) bc;
    GP(Widget) c0;
    GP(Widget) c4;
};
extern "C" {
extern GP(Hud) lbl_804050EC;             // the icon HUD
}
#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }
// Tear down the icon HUD: its five fixed widgets (the last two each with a companion that is deleted but not
// cleared) and the widget of every used entry are deleted, and the global pointer cleared.
extern "C" void fn_800F2E70(void)
{
    SAFE_DELETE(lbl_804050EC->bc);
    SAFE_DELETE(lbl_804050EC->b8);
    SAFE_DELETE(lbl_804050EC->b4);
    if (lbl_804050EC->ac) {
        delete lbl_804050EC->ac;
        lbl_804050EC->ac = 0;
        if (lbl_804050EC->c0) delete lbl_804050EC->c0;
    }
    if (lbl_804050EC->b0) {
        delete lbl_804050EC->b0;
        lbl_804050EC->b0 = 0;
        if (lbl_804050EC->c4) delete lbl_804050EC->c4;
    }
    for (int i = 0; i < 13; i++) {
        if (lbl_804050EC->e[i].used != 0) {
            if (lbl_804050EC->e[i].w) delete lbl_804050EC->e[i].w;
            lbl_804050EC->e[i].w = 0;
        }
    }
    lbl_804050EC = 0;
}
