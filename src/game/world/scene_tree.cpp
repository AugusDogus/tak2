// The scene tree of a level file: drawing its nodes, the debug view of their boxes, and the pointers of a loaded tree.
#include "game/functions.h"
#include "game/files.h"
#include "game/model.h"
#include "game/scene.h"

extern "C" {
extern S32 gSceneNodeVisible;            // the node being drawn is in the frustum
extern S32 gSceneNodeDebugVisible;            // the same for the debug view
extern GP(char) gSceneTreeBase;       // start of the tree that is relocated
extern GP(DatabaseTable) gSceneTreeInstances; // instances of its file

// Draws a node and its children, unless the node is hidden or outside the frustum.
void SceneTree__Render(SceneNode* node)
{
    int flags = node->flags;
    if (((flags ^ kSceneNode_Hidden) & kSceneNode_Hidden) == 0) return;
    gSceneNodeVisible = 1;
    switch (node->Kind()) {
    case kSceneNode_Instance:
        SceneMgr__QueueNode(node);
        break;
    case kSceneNode_Group:
        gSceneNodeVisible = Frustum__IsAABBVisible(node->bounds, ((unsigned)flags >> 29) & 1);     // kSceneNode_Sky
        break;
    case 2:
    case 3:
        break;
    }
    if (gSceneNodeVisible == 0) return;
    for (SceneNode* child = node->child; child != 0; child = child->next) SceneTree__Render(child);
}

// Draws the boxes of the nodes that SceneTree__Render would draw.
void SceneTree__DebugDrawBounds(SceneNode* node)
{
    if (node->Visible()) {
        gSceneNodeDebugVisible = 1;
        switch (node->Kind()) {
        case kSceneNode_Instance:
            AABB__DebugDraw(&node->instance->box);
            break;
        case kSceneNode_Group:
            gSceneNodeDebugVisible = Frustum__IsAABBVisible(node->bounds, (node->flags >> 29) & 1);     // kSceneNode_Sky
            if (gSceneNodeDebugVisible == 0) return;
            AABB__DebugDraw(node->bounds);
            break;
        case 2:
            break;
        }
        if (gSceneNodeDebugVisible != 0) {
            for (SceneNode* child = node->child; child != 0; child = child->next) SceneTree__DebugDrawBounds(child);
        }
    }
}

// A link of a node as it is in the file, turned into a pointer.
static inline void RelocateLink(GP(SceneNode)& link)
{
    if ((int)PORT_ADDR(link) == -1) link = 0;
    else link = (SceneNode*)(gSceneTreeBase + (int)PORT_ADDR(link));
}

// Turns the offsets and the instance numbers of a node and of all below it into pointers.
void SceneTree__Relocate(SceneNode* node)
{
    RelocateLink(node->parent);
    RelocateLink(node->child);
    RelocateLink(node->next);
    switch (node->Kind()) {
    case kSceneNode_Instance:
        if (gSceneTreeInstances != 0) {
            node->instance = (Instance*)dblGetItem(gSceneTreeInstances, node->index);
            if (node->instance->flags & kInstanceSky) {
                for (SceneNode* n = node; n != 0; n = n->parent) n->flags |= kSceneNode_Sky;
            }
        } else {
            node->instance = 0;
        }
        break;
    case kSceneNode_Group:
        node->bounds = &static_cast<SceneGroupNode*>(node)->box;
        break;
    case 2:
        break;
    }
    for (SceneNode* child = node->child; child != 0; child = child->next) SceneTree__Relocate(child);
}
}
