#ifndef GAME_RIGID_BODY_H
#define GAME_RIGID_BODY_H
// Rigid bodies (physics/RigidBody.cpp of the game library) and the groups of actors that are moved and collided together.
#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/actor.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/list.h"
#include "game/pool.h"

// What the contact solver needs of a body: ActorInterface with the state of a rigid body, at 0x190 of CRigidBody
// (descriptive name). vtable 0x803798E0
class RigidBodyInterface : public ActorInterface {
public:
    GP(CollisionVolumeSet) volumes; // 0x04
    S32 useVolumes;                 // 0x08

    RigidBodyInterface()
    {
        useVolumes = 1;
        volumes = 0;
    }
    virtual ~RigidBodyInterface();                                          // slot 4, 0x801B2934
    // Gives the body its own copy of the boxes, or no volumes if there are no boxes. 0 if the memory runs out.
    virtual int SetVolumes(const OwnedObbShape* boxes, int count);  // slot 15, 0x801B47B4
    virtual CollisionVolumeSet* GetVolumes() { return useVolumes ? volumes : 0; }  // slot 16, 0x801B5C70: the volumes when used
    virtual void UseVolumes(int use) { useVolumes = use; }          // slot 17, 0x801B5C8C
    // The point p touches something with normal n that moves with velocity vel and has the surface type surface.
    virtual void ResolveContact(const Vec3f& p, const Vec3f& vel, const Vec3f& n, int surface); // slot 19, 0x801B299C
    virtual void GetState(F32* mass, Mat33* inertia, Vec3f* center, Mat33* orient, Vec3f* vel, Vec3f* angVel) = 0; // slot 20
    virtual void SetVelocity(const Vec3f& vel, const Vec3f& angVel) = 0;    // slot 21

    CollisionVolumeSet* Volumes() { return useVolumes ? volumes : 0; }
};
SIZE_CHECK(RigidBodyInterface, 0xC);

// Place and motion of a body, by its centre of mass and its principal axes (descriptive name).
struct RigidBodyState {
    Vec3f center;                   // world space
    Mat33 orient;                   // 0x0C principal axes in the world
    Vec3f vel;                      // 0x30 world space
    Vec3f angVel;                   // 0x3C body space
};
SIZE_CHECK(RigidBodyState, 0x48);

// Actor that is moved by forces (class name from the type string "RigidBody"). vtable 0x80379750
class CRigidBody : public CProtagonist, public RigidBodyInterface {
public:
    F32 mass;                       // 0x19C
    F32 invMass;                    // 0x1A0
    Mat33 inertia;                  // 0x1A4 body space
    Mat33 invInertia;               // 0x1C8
    Vec3f centerOffset;             // 0x1EC centre of mass in object space
    Mat33 axes;                     // 0x1F8 principal axes in object space
    RigidBodyState state;           // 0x21C
    RigidBodyState startState;      // 0x264 at the start of the step
    Vec3f boxPos;                   // 0x2AC frame of CProtagonist::box in the world
    Mat33 boxRot;                   // 0x2B8
    Vec3f boxOffset;                // 0x2DC frame of the box in object space
    Mat33 boxAxes;                  // 0x2E8
    Vec3f force;                    // 0x30C sums for the step, body space
    Vec3f torque;                   // 0x318
    Vec3f force2;                   // 0x324 the sums of AddForce, body space
    Vec3f torque2;                  // 0x330
    F32 step;                       // 0x33C length of the last step
    F32 energyLoss;                 // 0x340 energy that pushing the body out of contacts gave it
    S32 forceAdded;                 // 0x344

    CRigidBody();
    CRigidBody(const TypeId& id);                                           // 0x801AEEB4
    virtual const char* GetTypeName();                                      // slot 4, 0x801B21C0
    virtual ~CRigidBody() {}                                                // slot 6, 0x801B5C94
    virtual void PostUpdate();                                               // slot 16, 0x801AFCF0: normalises the orientation
    virtual void OnMoved();                                               // slot 17, 0x801AFE8C: state from pos and rot
    virtual int GetSaveSize();                                                // slot 22, 0x801B21D4
    virtual int SaveRestore(void* record, int save);                          // slot 23, 0x801B2210
    virtual void BeginStep();                                   // slot 25, 0x801AF0B8: keeps the start state
    virtual void Move(F32 dt);                                   // slot 26, 0x801AF16C: integrates
    virtual void EndStep(F32 dt);                                   // slot 27, 0x801AFC98: clears the forces
    virtual int ResolveContactForBoth(CActor* other, Contact* contact, U32* mine, U32* theirs);   // slot 30, 0x801B0F2C
    virtual int ResolveContact(CActor* other, Contact* contact, int otherMoved);  // slot 31, 0x801B10B8
    virtual void* GetBox() { return &box; }                     // slot 14, 0x801B5CF0
    // Force f at the point p, both in world space. The sums are in body space, the torque is about the centre of mass.
    virtual void AddForce(const Vec3f& f, const Vec3f& p)                   // slot 45, 0x801B5CF8
    {
        Vec3f bodyForce = state.orient * f;
        force2 += bodyForce;
        torque2 += Cross(state.orient * (p - state.center), bodyForce);
        forceAdded = 1;
    }
    virtual Vec3f* GetPosition() { return &state.center; }                  // slot 10, 0x801B5F14: state.center
    virtual int Translate(const Vec3f& d);                                  // slot 46, 0x801B1450: with everything on it
    virtual void ApplyEnergyLoss();                                         // slot 47, 0x801B16AC: slows it by energyLoss

    // RigidBodyInterface, vtable 0x80379690
    virtual Vec3f WorldToLocalPoint(const Vec3f& point);                   // slot 6, 0x801B0BE0
    virtual Vec3f LocalToWorldPoint(const Vec3f& point);                   // slot 7, 0x801B0C88
    virtual Vec3f GetPointVelocity(const Vec3f& point);                   // slot 8, 0x801B0D30
    virtual Vec3f WorldToLocalDir(const Vec3f& dir);                     // slot 9, 0x801B0E54
    virtual Vec3f LocalToWorldDir(const Vec3f& dir);                     // slot 10, 0x801B0EC0
    virtual void GetState(F32* mass, Mat33* inertia, Vec3f* center, Mat33* orient, Vec3f* vel, Vec3f* angVel); // slot 20, 0x801B1C10
    virtual void SetVelocity(const Vec3f& vel, const Vec3f& angVel);        // slot 21, 0x801B1D18

    void SetMass(float m)
    {
        mass = m;
        invMass = 1.0f / m;
    }
    // Moments of inertia about the principal axes.
    void SetInertia(float xx, float yy, float zz)
    {
        inertia.SetDiag(xx, yy, zz);
        invInertia.SetDiag(1.0f / xx, 1.0f / yy, 1.0f / zz);
    }
};
SIZE_CHECK(CRigidBody, 0x348);
OFFSET_CHECK(CRigidBody, mass, 0x19C);
OFFSET_CHECK(CRigidBody, inertia, 0x1A4);
OFFSET_CHECK(CRigidBody, centerOffset, 0x1EC);
OFFSET_CHECK(CRigidBody, state, 0x21C);
OFFSET_CHECK(CRigidBody, startState, 0x264);
OFFSET_CHECK(CRigidBody, boxPos, 0x2AC);
OFFSET_CHECK(CRigidBody, force, 0x30C);
OFFSET_CHECK(CRigidBody, step, 0x33C);
OFFSET_CHECK(CRigidBody, forceAdded, 0x344);

// Symmetric matrix of the contact equations: the upper triangle by rows, solved by MathUtil__SolveSymmetricSystem.
struct SymMat33 {
    F32 m[6];
};
struct SymMtx66 {
    F32 m[21];
};

// ---- Groups of actors ----

class ProtagonistGroup;
class ProtagonistSubgroup;

// Links of an actor that stands on or hangs from another one: a tree (descriptive name).
struct AttachmentLinks {
    GP(CProtagonist) parent;
    GP(CProtagonist) prev;          // 0x04 siblings
    GP(CProtagonist) next;          // 0x08
    GP(CProtagonist) child;         // 0x0C the first one
};
SIZE_CHECK(AttachmentLinks, 0x10);

// ProtagonistNode::mark, the state of a walk over the nodes.
enum {
    kMarkDone = 0,
    kMarkHasParent = 1,
    kMarkNotVisited = 2
};

// Place of an actor in a ProtagonistGroup, CProtagonist::groupNode (class name from actor.h; the Sagas source calls it
// an attachment). vtable 0x80381240
struct ProtagonistNode : public ActorListNode {
    AttachmentLinks links;          // 0x1C
    GP(ProtagonistNode) prevSorted[2]; // 0x2C by the centre of the reach, x and z
    GP(ProtagonistNode) nextSorted[2]; // 0x34
    S32 mark;                       // 0x3C kMark value
    GP(ProtagonistSubgroup) subgroup; // 0x40
    GP(ProtagonistNode) next;       // 0x44 list while the subgroups are made
    GP(ProtagonistNode) prev;       // 0x48
    GFN(void, onFree, (ProtagonistGroup*, ProtagonistNode*)); // 0x4C called by the destructor
    GP(ProtagonistGroup) group;     // 0x50
    AttachmentLinks pending;        // 0x54 take effect when the subgroups are made, once per frame

    ProtagonistNode(CActor* actor, ActorList* list);                        // 0x80246224
    virtual ~ProtagonistNode();                                             // slot 0, 0x802462AC

    // Area that the actor can reach in this frame, set by UpdateReach.
    const RectXZ& Reach() const { return ((CProtagonist*)(CActor*)actor)->reach; }
    // These three are in game/inline/protagonist_group.h.
    static float CenterX(const RectXZ& r);
    static float CenterZ(const RectXZ& r);
    // Compares the centres of two areas along x (axis 0) or z (axis 1).
    static int CompareCenters(const RectXZ& a, const RectXZ& b, int axis);
    void SetOnFree(void (*f)(ProtagonistGroup*, ProtagonistNode*), ProtagonistGroup* g)
    {
        onFree = f;
        group = g;
    }
};
SIZE_CHECK(ProtagonistNode, 0x64);
OFFSET_CHECK(ProtagonistNode, links, 0x1C);
OFFSET_CHECK(ProtagonistNode, mark, 0x3C);
OFFSET_CHECK(ProtagonistNode, onFree, 0x4C);
OFFSET_CHECK(ProtagonistNode, pending, 0x54);

// Queue of nodes linked by ProtagonistNode::next and prev while the subgroups are made (descriptive name). First and
// IsEmpty come last: the original calls them.
struct ProtagonistQueue {
    GP(ProtagonistNode) head;
    GP(ProtagonistNode) tail;       // 0x04

    ProtagonistQueue()
    {
        head = 0;
        tail = 0;
    }
    ProtagonistNode* Next(ProtagonistNode* node)
    {
        if (node) return node->next;
        return head;
    }
    void Add(ProtagonistNode* node)
    {
        if (node) {
            if (IsEmpty()) {
                tail = node;
                head = node;
                node->next = 0;
                node->prev = 0;
            } else {
                node->next = 0;
                node->prev = tail;
                tail->next = node;
                tail = node;
            }
        }
    }
    void Remove(ProtagonistNode* node)
    {
        if (node) {
            if (head == node) head = node->next;
            else node->prev->next = node->next;
            if (tail == node) tail = node->prev;
            else node->next->prev = node->prev;
            node->prev = 0;
            node->next = 0;
        }
    }
    ProtagonistNode* Pop()
    {
        ProtagonistNode* node = head;
        if (node) {
            head = node->next;
            if (tail == node) tail = node->prev;
            else node->next->prev = node->prev;
            node->prev = 0;
            node->next = 0;
        }
        return node;
    }
    ~ProtagonistQueue()
    {
        while (First()) Remove(First());
    }
    ProtagonistNode* First() { return head; }
    int IsEmpty() { return head == 0; }
};
SIZE_CHECK(ProtagonistQueue, 0x8);

// Actors that can reach each other in this frame: they move in common steps (name from the functions
// ProtagonistGroup__*Subgroup). vtable 0x80381208
class ProtagonistSubgroup : public ActorList {
public:
    GP(ProtagonistSubgroup) prev;   // 0x0C
    GP(ProtagonistSubgroup) next;   // 0x10
    S32 frame;                      // 0x14 the frame in which it was used last

    ProtagonistSubgroup(ActorListOwner* owner);                             // 0x80242E24
    virtual ~ProtagonistSubgroup();                                         // slot 0, 0x80242E6C
    virtual void Advance();                                           // slot 2, 0x80242F34
};
SIZE_CHECK(ProtagonistSubgroup, 0x18);

// List of protagonists that are moved one after the other (descriptive name). vtable 0x803811D0
class ProtagonistList : public ActorList {
public:
    ProtagonistList(ActorListOwner* owner) : ActorList(owner) {}
    virtual ~ProtagonistList() {}                                           // slot 0, 0x802599A8
    virtual void Advance();                                           // slot 2, 0x802526A4
};
SIZE_CHECK(ProtagonistList, 0xC);

// The nodes sorted along x and along z (descriptive name).
struct ProtagonistSweep {
    GP(ProtagonistNode) head[2];
    GP(ProtagonistNode) tail[2];    // 0x08

    ProtagonistSweep()
    {
        for (unsigned i = 0; i < 2; i++) {
            head[i] = 0;
            tail[i] = 0;
        }
    }
    void First(ProtagonistNode* n, int k)
    {
        tail[k] = n;
        head[k] = n;
        n->nextSorted[k] = 0;
        n->prevSorted[k] = 0;
    }
    void Append(ProtagonistNode* n, int k)
    {
        if (!head[k]) First(n, k);
        else {
            n->nextSorted[k] = 0;
            n->prevSorted[k] = tail[k];
            tail[k]->nextSorted[k] = n;
            tail[k] = n;
        }
    }
    void InsertBefore(ProtagonistNode* at, ProtagonistNode* n, int k)
    {
        if (at->prevSorted[k]) at->prevSorted[k]->nextSorted[k] = n;
        else head[k] = n;
        n->prevSorted[k] = at->prevSorted[k];
        n->nextSorted[k] = at;
        at->prevSorted[k] = n;
    }
    // Exchanges a node and the one after it.
    void Swap(ProtagonistNode* n, int k)
    {
        ProtagonistNode* b = n->nextSorted[k];
        ProtagonistNode* a = n->prevSorted[k];
        b->prevSorted[k] = a;
        if (a) a->nextSorted[k] = b;
        else head[k] = b;
        ProtagonistNode* c = b->nextSorted[k];
        n->nextSorted[k] = c;
        if (c) c->prevSorted[k] = n;
        else tail[k] = n;
        b->nextSorted[k] = n;
        n->prevSorted[k] = b;
    }
    void Remove(ProtagonistNode* n)
    {
        for (unsigned i = 0; i < 2; i++) {
            if (head[i] == n) head[i] = n->nextSorted[i];
            else n->prevSorted[i]->nextSorted[i] = n->nextSorted[i];
            if (tail[i] == n) tail[i] = n->prevSorted[i];
            else n->nextSorted[i]->prevSorted[i] = n->prevSorted[i];
            n->prevSorted[i] = 0;
            n->nextSorted[i] = 0;
        }
    }
};
SIZE_CHECK(ProtagonistSweep, 0x10);

// Makes the nodes for the lists of a ProtagonistGroup (descriptive name). vtable 0x803811B0
class ProtagonistNodeOwner : public ActorListOwner {
public:
    NodePool<ProtagonistNode> pool;             // 0x04

    ProtagonistNodeOwner() : pool(64, 0) {}
    virtual ActorListNode* CreateNode(CActor* actor, ActorList* list) { return new (pool) ProtagonistNode(actor, list); } // slot 0, 0x802599D8
    virtual void FreeNode(ActorListNode* node) { pool.Free((ProtagonistNode*)node); } // slot 1, 0x80259D70
};
SIZE_CHECK(ProtagonistNodeOwner, 0x14);

// All moving protagonists, split into subgroups in each frame; CActorMgr::physics (name from the Sagas source).
class ProtagonistGroup {
public:
    ProtagonistNodeOwner nodes;
    ProtagonistSweep sweep;                     // 0x14
    ProtagonistList others;                     // 0x24 in no subgroup
    ProtagonistList avatars;                    // 0x30 the same for those in kLayerAvatars
    List<ProtagonistSubgroup> subgroups;        // 0x3C
    NodePool<ProtagonistSubgroup> subgroupPool; // 0x4C

    ProtagonistGroup();
    ~ProtagonistGroup();
};
SIZE_CHECK(ProtagonistGroup, 0x5C);
OFFSET_CHECK(ProtagonistGroup, sweep, 0x14);
OFFSET_CHECK(ProtagonistGroup, others, 0x24);
OFFSET_CHECK(ProtagonistGroup, subgroups, 0x3C);
OFFSET_CHECK(ProtagonistGroup, subgroupPool, 0x4C);

extern "C" {
extern Vec3f gGravityDirection;          // direction of gravity
extern Vec3f gGravity;          // gravity
extern F32 gGravityStrength;            // its strength, 9.81
}

#endif
