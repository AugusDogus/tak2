// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
struct TexSet {
    char pad[0x24];
    S32 count;
    char pad2[4];
    GP(U16) binds;
    GP(void) other;
};
struct TANode {
    GP(TANode) next;
    char pad[0x10];
    GP(TexSet) texset;
};

void fn_8029F2C0(TexSet*);
void fn_802BF038(int, int);
void fn_802B807C(TANode*);
void fn_801BAC74(void*);
void fn_801BBB44(S32*, void*);
void fn_801BBC00(S32*, void*);
extern S32 lbl_803DAF28[];
extern S32 lbl_803DAF34[];
extern GP(TANode) lbl_803DAF40[];

void fn_802B7FC0(TexSet* set) {
    int i = 0;

    fn_8029F2C0(set);
    while (i < set->count) {
        fn_802BF038(set->binds[i], 1);
        i++;
    }
    TANode* node = lbl_803DAF40[0];
    while (node != 0) {
        TANode* cur = node;
        node = node->next;
        if (cur->texset == set) {
            fn_802B807C(cur);
        }
    }
    fn_801BAC74(set->binds);
    if (set->other != 0) {
        fn_801BAC74(set->other);
    }
    fn_801BBB44(lbl_803DAF34, set);
    fn_801BBC00(lbl_803DAF28, set);
}
}
