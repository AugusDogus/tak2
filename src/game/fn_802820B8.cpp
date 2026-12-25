// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct SceneNode { GP(char) item; GP(SceneNode) child; GP(SceneNode) next; char pad[8]; U32 flags; };
void fn_802704B8(void*);
int fn_80271F2C(void*, int);
extern S32 lbl_80406014;
void SceneTree__DebugDrawBounds(SceneNode*);
}
static inline int IsVisible(SceneNode* n) { return (n->flags & 0x40000000) == 0; }
static inline int Kind(SceneNode* n) { return n->flags & 3; }
// Walks the tree like SceneTree__Render, with the per-kind action fn_802704B8.
extern "C" void SceneTree__DebugDrawBounds(SceneNode* n)
{
    if (IsVisible(n)) {
        lbl_80406014 = 1;
        switch (Kind(n)) {
        case 0:
            fn_802704B8(n->item + 0x60);
            break;
        case 1:
            lbl_80406014 = fn_80271F2C(n->item, (n->flags >> 29) & 1);
            if (lbl_80406014 == 0) return;
            fn_802704B8(n->item);
            break;
        case 2:
            break;
        }
        if (lbl_80406014 != 0) {
            for (SceneNode* c = n->child; c != 0; c = c->next)
                SceneTree__DebugDrawBounds(c);
        }
    }
}
