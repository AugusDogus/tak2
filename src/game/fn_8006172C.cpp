#include "port/types.h"
struct Cond { S32 unlocked; S32 found; S32 type; S32 id; };
struct Item { S32 level; S32 index; S32 pad8; S32 padc; S32 unlocked; S32 found; S32 type; S32 id; char pad[0x28 - 0x20]; };
struct List { char pad[0x1a0]; S32 curLevel; S32 sel; S32 selIndex; S32 count; S32 n; };
extern "C" {
extern Item lbl_8039A5CC[];
extern GP(char) gGame;
int fn_8004E300(int, S32*, S32*);
int fn_8004E460(int);
int CPersistentData_GetInt(void*, int);
void fn_80060A38(int);
}

// Re-evaluate every collectible's unlock condition (by type: level flags, a single check, or a
// flag-store entry) and mark the ones that are now unlocked.
extern "C" void fn_8006172C(List* s)
{
    for (int i = 0; i < s->count; i++) {
        lbl_8039A5CC[i].unlocked = 0;
        int ok = 0;
        int t = lbl_8039A5CC[i].type;
        int a0, b0, a1, b1, a2, b2;
        if (t == 0) {
            if (lbl_8039A5CC[i].id != -1) {
                fn_8004E300(lbl_8039A5CC[i].id, &a0, &b0);
                if (a0) ok = 1;
            }
        } else if (t == 1) {
            if (lbl_8039A5CC[i].id != -1) {
                fn_8004E300(lbl_8039A5CC[i].id, &a1, &b1);
                if (b1) ok = 1;
            }
        } else if (t == 2) {
            if (lbl_8039A5CC[i].id != -1) {
                fn_8004E300(lbl_8039A5CC[i].id, &a2, &b2);
                if (a2 && b2) ok = 1;
            }
        } else if (t == 3) {
            if (fn_8004E460(lbl_8039A5CC[i].id)) ok = 1;
        } else if (t == 4 || t == 5) {
            if (CPersistentData_GetInt(gGame + 0x15c, lbl_8039A5CC[i].id)) ok = 1;
        }
        if (ok) {
            lbl_8039A5CC[i].unlocked = 1;
            fn_80060A38(i);
        }
    }
}
