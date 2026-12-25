#include "port/types.h"
struct M4 {
    F32 m[4][4];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};
struct Src { char pad[0x80]; GP(Src) child; GP(Src) next; char pad88[0x41]; U8 kind; char padca[0x26]; };
struct Node {
    M4 local, world, other;
    GP(Node) parent; S32 c4; GP(Node) child; GP(Node) next;
    GP(void) owner; S32 d4; GP(Src) src;
    U32 flags;
    U8& Byte(int i) { return ((U8*)&flags)[i]; }
};
extern "C" void fn_80283E0C(Node* nodes, Node* n, Node* parent, void* owner, Src* srcs, Src* src, Src* up)
{
    n->local.SetIdentity();
    n->world.SetIdentity();
    n->flags |= 0x400000;
    n->Byte(0) = 0x20;
    n->flags &= ~0x800000;
    n->Byte(3) = 0;
    if (src->kind == 0) n->flags |= 0x200000;
    else n->flags &= ~0x200000;
    n->Byte(2) = src->kind;
    n->src = src;
    n->owner = owner;
    n->parent = parent;
    n->c4 = 0;
    n->child = 0;
    n->next = 0;
    n->d4 = 0;
    if (src->child) {
        n->child = &nodes[src->child - srcs];
        fn_80283E0C(nodes, n->child, n, owner, srcs, src->child, src);
    }
    if (src->next) {
        n->next = &nodes[src->next - srcs];
        fn_80283E0C(nodes, n->next, parent, owner, srcs, src->next, up);
    }
}
