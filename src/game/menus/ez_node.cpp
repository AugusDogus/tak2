// EzNode, the tree node that the text menus and lists are built on.
#define OWNS_802CBAA0
#include "game/functions.h"
#include "game/menu.h"

EzNode::EzNode() {
    parent = 0;
    firstChild = 0;
    next = 0;
    prev = 0;
}

EzNode::~EzNode() { EzNode::Unlink(); }

void EzNode::SetParent(EzNode* p) {
    Unlink();
    if (p) p->AddChild(this);
}

// Appends the child after the last one.
void EzNode::AddChild(EzNode* child) {
    if (!child || child == this) return;
    child->Unlink();
    if (!firstChild) {
        firstChild = child;
    } else {
        EzNode* last = firstChild;
        while (last->next) last = last->next;
        last->InsertAfter(child);
    }
    child->parent = this;
}

void EzNode::InsertBefore(EzNode* n) {
    if (!n || n == this) return;
    n->Unlink();
    n->parent = parent;
    n->prev = prev;
    n->next = this;
    if (prev) prev->next = n;
    prev = n;
    if (parent) {
        while (parent->firstChild->prev) parent->firstChild = parent->firstChild->prev;
    }
}

void EzNode::InsertAfter(EzNode* n) {
    if (!n || n == this) return;
    n->Unlink();
    n->parent = parent;
    n->next = next;
    n->prev = this;
    if (next) next->prev = n;
    next = n;
}

// Takes the node with its children out of the tree.
void EzNode::Unlink() {
    if (parent && parent->firstChild == this) parent->firstChild = next;
    if (prev) prev->next = next;
    if (next) next->prev = prev;
    parent = 0;
    next = 0;
    prev = 0;
}

EzNode* EzNode::GetParent() { return parent; }

EzNode* EzNode::GetNext() { return next; }

EzNode* EzNode::GetPrev() { return prev; }

EzNode* EzNode::GetFirstChild() { return firstChild; }

EzNode* EzNode::GetLastChild() {
    EzNode* n = firstChild;
    if (n) {
        while (n->next) n = n->next;
    }
    return n;
}

EzNode* EzNode::GetChildAt(int i) {
    EzNode* n = firstChild;
    if (i <= 0) return n;
    do {
        if (n) n = n->next;
    } while (--i);
    return n;
}

int EzNode::GetChildCount() {
    int count = 0;
    for (EzNode* n = firstChild; n; n = n->next) count++;
    return count;
}

int EzNode::GetDescendantCount() {
    int count = 0;
    for (EzNode* n = firstChild; n; n = n->next) count += 1 + n->GetDescendantCount();
    return count;
}

// Number of nodes above this one.
int EzNode::GetDepth() {
    int depth = 0;
    for (EzNode* n = parent; n; n = n->parent) depth++;
    return depth;
}

int EzNode::GetIndex() {
    int index = 0;
    for (EzNode* n = this; n->prev; n = n->prev) index++;
    return index;
}
