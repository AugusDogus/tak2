#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;              // game globals
extern GP(char) gGame;              // globals 2
extern GP(char) gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
extern float lbl_80346920[], lbl_80346924[], lbl_80346928[];
char* ts_PopString(void*, void*, S32*);
int strlen(const char*);           // strlen
void StreamQueue__ClearPending(void*);
int fn_802602B8(void*, float);
void fn_8025DC20(void*, const char*, int, float, float);
}

// Script (name): for a non-empty name, restart gSound and play name on it. The name is not
// freed, as in the original.
extern "C" void Game__ChangeMusic(char* a, void* b) {
    int own = 0;
    char* name = ts_PopString(a, b, &own);
    if (strlen(name)) {
        StreamQueue__ClearPending(gSound);
        fn_802602B8(gSound, lbl_80346920[0]);
        fn_8025DC20(gSound, name, 1, lbl_80346924[0], lbl_80346928[0]);
    }
}
