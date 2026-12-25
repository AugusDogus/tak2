// Nodes of a scene tree: the links between a node and its parent, and the globals used while a tree is drawn or loaded.
#include "game/functions.h"
#include "game/camera.h"
#include "game/files.h"
#include "game/model.h"
#include "game/scene.h"

extern "C" {
extern GP(Frustum) lbl_80406078;        // of the scene that is being drawn, never read
extern GP(char) lbl_80406080;           // start of the tree that is being loaded, base of its offsets
extern GP(DatabaseTable) lbl_80406084;  // instances of the file that is being loaded

void SceneNode__Init(SceneNode* self)
{
    memset(self, 0, sizeof(SceneNode));
}

// Adds a node as the first child.
void SceneNode__AddChild(SceneNode* self, SceneNode* child)
{
    child->next = self->child;
    self->child = child;
    child->parent = self;
}

// Takes a node away from its parent, which it must have.
void SceneNode__Unlink(SceneNode* self)
{
    SceneNode* parent = self->parent;
    SceneNode* first = parent->child;
    if (self == first) {
        parent->child = self->next;
    } else {
        SceneNode* node = first;
        SceneNode* next = self->next;
        while (node->next != self) node = node->next;
        node->next = next;
    }
    self->parent = 0;
}

// Called before a scene is drawn, and with 0 after it.
void SceneTree__SetFrustum(SceneNode* root, Frustum* frustum)
{
    lbl_80406078 = frustum;
}

// The child that draws an instance, 0 if there is none. Does not look at the children of the children.
SceneNode* SceneNode__FindChild(SceneNode* self, Instance* inst)
{
    for (SceneNode* node = self->child; node; node = node->next) {
        if (node->instance == inst) return node;
    }
    return 0;
}

// Sets what SceneTree__Relocate resolves offsets and instance numbers with.
void SceneTree__SetRelocationBase(SceneNode* root, char* base, DatabaseTable* instances)
{
    lbl_80406080 = base;
    lbl_80406084 = instances;
}

}
