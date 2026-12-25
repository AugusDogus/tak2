// The scene tree of a level file: drawing its nodes, the debug view of their boxes, and the pointers of a loaded tree.
#define OWNS_8028201C
#include "game/functions.h"
#include "game/files.h"
#include "game/model.h"

// SceneNode::flags, the low two bits say what the node holds
enum {
    kNodeInstance = 0,
    kNodeGroup = 1,                 // has a box around its children
    kNodeKindMask = 0x3,
    kNodeSky = 0x20000000,          // holds an instance with kInstanceSky
    kNodeHidden = 0x40000000
};
enum { kInstanceSky = 0x200 };      // Instance::flags: tested against the sky bounds of the frustum

// Node of a scene tree (chunk kChunkSceneTree). The links are offsets from the start of the tree in the file, -1 for none.
struct SceneNode {
    union {
        S32 index;                  // 0x00, of the instance in the file
        GP(Instance) instance;
        GP(Aabb) bounds;            // of a group: its own box
    };
    GP(SceneNode) child;            // 0x04
    GP(SceneNode) next;             // 0x08
    GP(SceneNode) parent;           // 0x0C
    GP(SceneNode) nextDrawn;        // 0x10, in a list of the renderer
    U32 flags;                      // 0x14
    Aabb box;                       // 0x18, only in a group

    int Visible() const { return (flags & kNodeHidden) == 0; }
    int Kind() const { return flags & kNodeKindMask; }
};
SIZE_CHECK(SceneNode, 0x30);

extern "C" {
extern S32 lbl_80406010;            // the node being drawn is in the frustum
extern S32 lbl_80406014;            // the same for the debug view
extern GP(char) lbl_80406080;       // start of the tree that is relocated
extern GP(DatabaseTable) lbl_80406084; // instances of its file

// Draws a node and its children, unless the node is hidden or outside the frustum.
void SceneTree__Render(SceneNode* node)
{
    int flags = node->flags;
    if (((flags ^ kNodeHidden) & kNodeHidden) == 0) return;
    lbl_80406010 = 1;
    switch (flags & kNodeKindMask) {
    case kNodeInstance:
        SceneMgr__QueueNode(node, flags);
        break;
    case kNodeGroup:
        lbl_80406010 = Frustum__IsAABBVisible(node->index, ((unsigned)flags >> 29) & 1);
        break;
    case 2:
    case 3:
        break;
    }
    if (lbl_80406010 == 0) return;
    for (SceneNode* child = node->child; child != 0; child = child->next) SceneTree__Render(child);
}

// Draws the boxes of the nodes that SceneTree__Render would draw.
void SceneTree__DebugDrawBounds(SceneNode* node)
{
    if (node->Visible()) {
        lbl_80406014 = 1;
        switch (node->Kind()) {
        case kNodeInstance:
            AABB__DebugDraw(&node->instance->box);
            break;
        case kNodeGroup:
            lbl_80406014 = Frustum__IsAABBVisible((int)node->bounds, (node->flags >> 29) & 1);
            if (lbl_80406014 == 0) return;
            AABB__DebugDraw(node->bounds);
            break;
        case 2:
            break;
        }
        if (lbl_80406014 != 0) {
            for (SceneNode* child = node->child; child != 0; child = child->next) SceneTree__DebugDrawBounds(child);
        }
    }
}

// A link of a node as it is in the file, turned into a pointer.
static inline void RelocateLink(GP(SceneNode)& link)
{
    if ((int)PORT_ADDR(link) == -1) link = 0;
    else link = (SceneNode*)(lbl_80406080 + (int)PORT_ADDR(link));
}

// Turns the offsets and the instance numbers of a node and of all below it into pointers.
void SceneTree__Relocate(SceneNode* node)
{
    RelocateLink(node->parent);
    RelocateLink(node->child);
    RelocateLink(node->next);
    switch (node->Kind()) {
    case kNodeInstance:
        if (lbl_80406084 != 0) {
            node->instance = (Instance*)dblGetItem(lbl_80406084, node->index);
            if (node->instance->flags & kInstanceSky) {
                for (SceneNode* n = node; n != 0; n = n->parent) n->flags |= kNodeSky;
            }
        } else {
            node->instance = 0;
        }
        break;
    case kNodeGroup:
        node->bounds = &node->box;
        break;
    case 2:
        break;
    }
    for (SceneNode* child = node->child; child != 0; child = child->next) SceneTree__Relocate(child);
}
}
