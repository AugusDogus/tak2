#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Item { S32 level; S32 index; U16 cost[3]; S16 pade; S32 unlocked; S32 found; S32 type; S32 id; GP(char) name; S32 pad24; };
struct World { char pad[8]; GP(char) name; char pad2[0x34 - 0xc]; };
extern "C" {
extern Item lbl_8039A5CC[];
extern World lbl_80399440[];
void fn_80063FCC(char*, const char*, char*);
int fn_80063A14(char*, int);
int fn_801C09A4(const char*, int, float, float);
void fn_80063B5C(char*, int, int);
void fn_80061500(char*);
}
// Two recipe-mixing commands of the alchemy screen; one unit so the shared literals ("alchemy_mix",
// "You do not have enough ingredients...") are pooled once, as in the original (.rodata 0x803518A0-0x80351A04).
// Mix the selected recipe: already mixed, card not found yet (names its world), not enough
// ingredients, or mix it (sound, then fn_80063B5C).
extern "C" void fn_80063D84(char* p)
{
    int sel = F(int, p, 0x1a8);
    if (lbl_8039A5CC[sel].unlocked) {
        fn_80063FCC(p, "This recipe has already been mixed.", 0);
    } else if (!lbl_8039A5CC[sel].found) {
        fn_80063FCC(p, "You must find this card in the \"%s\" world to learn the recipe before you can mix it.", lbl_80399440[lbl_8039A5CC[sel].level].name);
    } else if (fn_80063A14(p, sel)) {
        fn_801C09A4("alchemy_mix", 0, 1.0f, 0.0f);
        fn_80063B5C(p, F(int, p, 0x1a8), 1);
    } else {
        fn_80063FCC(p, "You do not have enough ingredients to mix this recipe.", 0);
    }
}

// Mix by ingredients: find the recipe whose costs equal the chosen counts and mix it, or say why
// not (owns its literals).
extern "C" void fn_80063E74(char* p)
{
    int found = -1;
    for (int i = 0; i < 30; i++) {
        if (F(int, p, 0x1c0) == lbl_8039A5CC[i].cost[0] && F(int, p, 0x1bc) == lbl_8039A5CC[i].cost[1] &&
            F(int, p, 0x1b8) == lbl_8039A5CC[i].cost[2]) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        fn_80063FCC(p, "There is no recipe card that matches your recipe.", 0);
    } else if (lbl_8039A5CC[found].unlocked) {
        fn_80063FCC(p, "This recipe has already been mixed on card \"%s\".", lbl_8039A5CC[found].name);
    } else if (fn_80063A14(p, found)) {
        fn_801C09A4("alchemy_mix", 0, 1.0f, 0.0f);
        fn_80063B5C(p, found, 1);
        fn_80061500(p);
        fn_80063FCC(p, "You just mixed the recipe for card \"%s\".", lbl_8039A5CC[found].name);
    } else {
        fn_80063FCC(p, "You do not have enough ingredients to mix this recipe.", 0);
    }
}
