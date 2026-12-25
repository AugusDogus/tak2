#include "port/types.h"
struct Helper {
    char pad0[0x8c]; S32 timed, timeLeft;                    // +0x8c
    char pad94[0x350 - 0x94]; F32 fadeTime, fadeStart; char pad358[8]; S32 fading;
    bool Expired() { bool r = false; if (timed && timeLeft <= 0) r = true; return r; }
    void Fade(float t) { if (!fading) fadeStart = 0.0f; fadeTime = t; }
};
struct Node { GP(Helper) obj; GP(Node) next; };
struct Creature { char pad0[0xa78]; GP(Node) helpers; };
extern "C" int fn_801BAC74(Node*);
extern "C" void fn_800D2E30(Creature* p, float v)
{
    if (!p->helpers) return;
    do {
        Node* next = p->helpers->next;
        if (p->helpers->obj && !p->helpers->obj->Expired()) p->helpers->obj->Fade(v);
        fn_801BAC74(p->helpers);
        p->helpers = next;
    } while (p->helpers);
}
