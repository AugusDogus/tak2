#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Scr {
    char data[0x198];
    virtual void v0();
};
typedef void (Scr::*Action)();
extern "C" {
extern GP(Scr) lbl_80404E9C;               // list of memory card screens
extern S32 lbl_80405F20;                // current task
extern Action lbl_8034D08C[];           // default action
void fn_801BC1C4(void);                 // end task
}

// Memory card task body: run the pending action of every screen owned by this task (the
// default action when none is set).
extern "C" void fn_8004671C(void) {
    for (Scr* s = lbl_80404E9C; s; s = F(Scr*, s, 0x46654)) {
        if (F(int, s, 0x4665c) == lbl_80405F20) {
            if (!F(Action, s, 0x46660)) F(Action, s, 0x46660) = lbl_8034D08C[0];
            (s->*F(Action, s, 0x46660))();
        }
    }
    fn_801BC1C4();
}
