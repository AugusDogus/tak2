#ifndef GAME_CHAIN_H
#define GAME_CHAIN_H
// Chains of bones that hang and swing (hair, tails, ropes, zip lines) and cloth.
#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/geom.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/model.h"

struct AnimMixer;
struct AnimMixerEntry;
struct Emitter;

// One link of a chain: the bone it moves and where it is (descriptive name).
struct ChainLink {
    GP(Bone) bone;
    Mat33 rot;                      // 0x04 of the bone in the frame of the one before it, at rest
    Vec3f pos;                      // 0x28 end of the link in the world; the start of the chain for link 0
};
SIZE_CHECK(ChainLink, 0x34);
OFFSET_CHECK(ChainLink, pos, 0x28);

// Bones "<name>1", "<name>2", ... of a skeleton, each the parent of the next (from the message "Cannot find bone %d
// (of %d) in chain %s"). Link 0 is the parent of the first bone. vtable 0x80381460
class BoneChain {
public:
    GP(BoneChain) child;            // 0x00 next chain in the same bone group
    GP(char) name;                  // 0x04
    S32 count;                      // 0x08
    GP(ChainLink) links;            // 0x0C
    GP(const Mtx44) world;          // 0x10 matrix of the instance
    F32 maxLinkLength;              // 0x14 size of the largest bone with its box, without the scale; margin of the bounds
    F32 scale;                      // 0x18
    Aabb bounds;                    // 0x1C box around the links

    BoneChain();
    virtual ~BoneChain();                                       // slot 0, 0x8023E73C
    virtual int ClearBones();                                   // slot 1, 0x8023E7CC: also after an error, returns 0
    virtual int AllocateBones(int n);                           // slot 2, 0x8023E884
    virtual int SetBone(int i, Bone* bone);                     // slot 3, 0x8023E8F4
    virtual int Attach(Instance* inst, const Mtx44* world);     // slot 4, 0x8023E9FC
    virtual int HasName(const char* name);                      // slot 5, 0x8023EC08: also asks the children
    virtual void Reset();                                       // slot 6, 0x8023ECE4: back to the pose of the bones

    int Count() const { return count; }
    const Vec3f& Pos(int i) const { return links[i].pos; }
    // Extends the box by a point.
    void Grow(const Vec3f& p)
    {
        bounds.lo = Min(p, bounds.lo);
        bounds.hi = Max(p, bounds.hi);
    }
};
SIZE_CHECK(BoneChain, 0x38);
OFFSET_CHECK(BoneChain, links, 0x0C);
OFFSET_CHECK(BoneChain, bounds, 0x1C);

// ChainNode::controlMask
enum {
    kChainPinned = 0x01,            // follows its control bone; with kChainSpring its goal does
    kChainSpring = 0x02,            // pulled to a goal by a damped spring
    kChainGravity = 0x04,
    kChainWind = 0x08,
    kChainBox = 0x10,               // kept in the box of the chain
    kChainNoCollision = 0x20
};

// Simulated state of a link (descriptive name; the tunables carry the number of the link).
struct ChainNode {
    F32 restLengthSq;               // distance to the previous link
    S32 controlMask;                // 0x04 tunable "ControlMask%d"
    GP(Bone) control;               // 0x08
    Vec3f controlPos;               // 0x0C in the bind pose of the model, moved by the control bone; in the world without one
    Vec3f pos;                      // 0x18
    Vec3f vel;                      // 0x24
    Vec3f goal;                     // 0x30
    Vec3f prevGoal;                 // 0x3C
    Vec3f force;                    // 0x48
    F32 invMass;                    // 0x54 tunable "Mass%d"
    F32 activeInvMass;              // 0x58 0 while the node is held
    F32 naturalFrequency;           // 0x5C tunable
    F32 dampingFactor;              // 0x60 tunable
    F32 dragCoefficient;            // 0x64 tunable
    F32 radius;                     // 0x68
};
SIZE_CHECK(ChainNode, 0x6C);
OFFSET_CHECK(ChainNode, vel, 0x24);
OFFSET_CHECK(ChainNode, force, 0x48);
OFFSET_CHECK(ChainNode, radius, 0x68);

// Called when the nodes have been moved out of the boxes; nothing in the game sets one.
struct ChainHook {
    virtual void Run();
};

// The shapes a chain or a cloth collides with, with a cursor (descriptive name).
struct Colliders {
    S32 cur;
    S32 count;                      // 0x04
    S32 capacity;                   // 0x08
    GP(GP(CollisionShape)) items;   // 0x0C

    // The next shape that is an oriented box.
    CollisionShape* Find()
    {
        while (cur < count) {
            if (items[cur]->type == kShapeObb) return items[cur];
            cur++;
        }
        return 0;
    }
    CollisionShape* First()
    {
        cur = 0;
        return Find();
    }
    CollisionShape* Next()
    {
        cur++;
        return Find();
    }
};
SIZE_CHECK(Colliders, 0x10);

// Chain with a simulation (name from the Sagas source, used by its tuning class too). vtable 0x80381418
class DynamicBoneChain : public BoneChain {
public:
    GP(DynamicBoneChain) nextChain; // 0x38 the child again, as the derived class
    GP(ChainNode) nodes;            // 0x3C
    F32 iterationRate;              // 0x40 tunable: constraint passes for each second
    F32 globalDamping;              // 0x44 tunable
    Vec3f gravity;                  // 0x48 tunable
    GP(ChainHook) hook;             // 0x54
    Vec3f wind;                     // 0x58
    F32 windSpeed;                  // 0x64 against the mean speed of the nodes
    S32 skeletonLinks;              // 0x68 number of the last link whose goal comes from the skeleton, 0 for none
    F32 dt;                         // 0x6C
    S32 collided;                   // 0x70
    S32 showBox;                    // 0x74 draws the box, as interactiveBox does
    S32 interactiveBox;             // 0x78 tunable
    char boxParent[16];             // 0x7C tunable: name of a bone
    Vec3f boxLocation;              // 0x8C tunable
    Vec3f boxOrientation;           // 0x98 tunable
    GP(Bone) boxBone;               // 0xA4
    Mtx44 boxLocal;                 // 0xA8 frame of the box on its bone
    Vec3f boxSize;                  // 0xE8 tunable: half the size
    S32 boxUsed;                    // 0xF4 a node has kChainBox
    Mtx44 box;                      // 0xF8
    Mtx44 boxInverse;               // 0x138
    F32 constraintScale;            // 0x178 tunable: factor of the colliders and of the radii

    DynamicBoneChain();
    virtual ~DynamicBoneChain();                                // slot 0, 0x80248D1C
    virtual int ClearBones();                                   // slot 1, 0x80248D70
    virtual int AllocateBones(int n);                           // slot 2, 0x80248DB8
    virtual int SetBone(int i, Bone* bone);                     // slot 3, 0x80248E40
    virtual int Attach(Instance* inst, const Mtx44* world);     // slot 4, 0x80248F70
    virtual void Reset();                                       // slot 6, 0x80249E80

    void SetControlMask(int i, U32 mask) { if (i >= 0 && i < count) nodes[i].controlMask = mask; }
    void SetControlPos(int i, const Vec3f& p)
    {
        if (i >= 0 && i < count) {
            nodes[i].control = 0;
            nodes[i].controlPos = p;
        }
    }
    void SetIterationRate(float v) { iterationRate = v; }
    void SetGlobalDamping(float v) { globalDamping = v; }
    void SetMass(int i, float mass)
    {
        if (i >= 0 && i < count && !IsZero(mass, 1.0f)) nodes[i].invMass = 1.0f / mass;
    }
    void SetSpring(int i, float naturalFrequency, float dampingFactor)
    {
        if (i >= 0 && i < count) {
            nodes[i].naturalFrequency = naturalFrequency;
            nodes[i].dampingFactor = dampingFactor;
        }
    }
    void SetDragCoefficient(int i, float v) { if (i >= 0 && i < count) nodes[i].dragCoefficient = v; }
    void SetVel(int i, const Vec3f& v) { nodes[i].vel = v; }
    void SetForce(int i, const Vec3f& f) { nodes[i].force = f; }
    float RestLength(int i) const { return sqrtf(nodes[i].restLengthSq); }
    const Vec3f& BoxSize() const { return boxSize; }
    // Velocity of a node, from its last step if there was one.
    Vec3f Vel(int i) const
    {
        if (IsZero(dt, 1.0f)) return nodes[i].vel;
        float inv = 1.0f / dt;
        return (links[i].pos - nodes[i].pos).Ref() * inv;
    }
    // In game/inline/chain.h:
    float Mass(int i) const;
    void ClearForces();
    void CollideAllWithBoxes(Colliders* colliders);
};
SIZE_CHECK(DynamicBoneChain, 0x17C);
OFFSET_CHECK(DynamicBoneChain, nodes, 0x3C);
OFFSET_CHECK(DynamicBoneChain, wind, 0x58);
OFFSET_CHECK(DynamicBoneChain, boxParent, 0x7C);
OFFSET_CHECK(DynamicBoneChain, boxBone, 0xA4);
OFFSET_CHECK(DynamicBoneChain, boxSize, 0xE8);
OFFSET_CHECK(DynamicBoneChain, boxInverse, 0x138);
OFFSET_CHECK(DynamicBoneChain, constraintScale, 0x178);

// Chain that belongs to a model: bones "<name>!1", "<name>!2", ... and control bones "<name>#n", "<name>@n" and
// "<name>&n" (descriptive name; the recovered function names call it BoneChain). vtable 0x803813D0
class ModelBoneChain : public DynamicBoneChain {
public:
    GP(ModelBoneChain) next;        // 0x17C next chain of the set, sorted by bone group
    F32 stepTime;                   // 0x180 length of the next step
    GP(Colliders) colliders;        // 0x184
    S32 disabled;                   // 0x188

    ModelBoneChain();
    virtual ~ModelBoneChain();                                  // slot 0, 0x8023A1C0
    virtual int HasName(const char* name);                      // slot 5, 0x8023A6E8: also asks the next chain

    void SetNext(ModelBoneChain* c) { next = c; }
};
SIZE_CHECK(ModelBoneChain, 0x18C);
OFFSET_CHECK(ModelBoneChain, next, 0x17C);

// All chains of an actor's model (name from the Sagas source).
struct BoneChainSet {
    GP(ModelBoneChain) first;
    GP(AnimMixer) mixer;            // 0x04 calls the set for the bone groups that no animation moves
    GP(AnimMixerEntry) callback;    // 0x08 handle of that call
};
SIZE_CHECK(BoneChainSet, 0xC);

// What the tuning tables keep of a node.
struct ChainNodeVars {
    S32 controlMask;
    F32 invMass;                    // 0x04
    F32 naturalFrequency;           // 0x08
    F32 dampingFactor;              // 0x0C
    F32 dragCoefficient;            // 0x10
};
SIZE_CHECK(ChainNodeVars, 0x14);

// What DynamicBoneChainParams (physics/dynamic_bone_chain.cpp) keeps of a chain (field names from the tunables).
struct ChainVars {
    union {
        GP(DynamicBoneChain) chain; // while the file is read: the values go straight into the chain
        S32 count;                  // afterwards
    };
    GP(ChainNodeVars) nodes;        // 0x04
    F32 iterationRate;              // 0x08
    F32 globalDamping;              // 0x0C
    Vec3f gravity;                  // 0x10
    S32 interactiveBox;             // 0x1C
    char boxParent[16];             // 0x20
    Vec3f boxLocation;              // 0x30
    Vec3f boxOrientation;           // 0x3C
    Vec3f boxSize;                  // 0x48
    F32 constraintScale;            // 0x54
    ChainVars()
    {
        count = 0;
        nodes = 0;
    }
    ~ChainVars() { delete[] nodes; }
};
SIZE_CHECK(ChainVars, 0x58);

// ClothVertexDef::flags
enum {
    kClothVertexRadius = 1,         // has a radius of its own
    kClothVertexFixed = 2           // is fixed to its bone or to the instance
};
enum { kClothNoBone = 0xFF };       // ClothVertexDef::bone

// Vertex of a cloth as the model file defines it.
struct ClothVertexDef {
    Vec3f pos;
    U16 front;                      // 0x0C number of render vertices that take the normal
    U16 back;                       // 0x0E number that take the opposite one
    U16 cornerEnd;                  // 0x10 end of its run in ClothDef::corners
    char unk_12[2];
    F32 radius;                     // 0x14
    U8 bone;                        // 0x18
    U8 flags;                       // 0x19 kClothVertex bits
    char unk_1A[2];
};
SIZE_CHECK(ClothVertexDef, 0x1C);

struct ClothEdge {
    U16 a, b;
};

struct ClothTriangle {
    U16 a, b, c;
};

enum {
    kClothBackVertex = 0x8000,      // ClothMesh::vertices: the render vertex is on the back of the cloth
    kClothRunEnd = 0x8000,          // ClothDef::corners: the last one of a run of triangles
    kClothIndexMask = 0x7FFF
};

// A render mesh of a cloth: one material and the vertices it is drawn with.
struct ClothMesh {
    GP(Material) material;          // in the file the number of an item
    GP(U16) vertices;               // 0x04 the vertex of the cloth for each render vertex
    GP(Vec2f) texCoords;            // 0x08 one for each layer of each render vertex
    GP(U16) stripEnds;              // 0x0C
    GP(U16) indices;                // 0x10
    U16 vertexCount;                // 0x14
    U16 stripCount;                 // 0x16
};
SIZE_CHECK(ClothMesh, 0x18);

// A cloth as it is in the model file (type 0x11, a "secondary model").
struct ClothDef {
    char unk_00[4];
    GP(ClothVertexDef) verts;       // 0x04
    GP(ClothEdge) edges;            // 0x08 kept at their length
    GP(ClothTriangle) tris;         // 0x0C collide
    GP(ClothEdge) links;            // 0x10 edges that collide
    GP(U16) points;                 // 0x14 vertices that collide
    GP(ClothMesh) meshes;           // 0x18
    GP(U16) corners;                // 0x1C the vertices around each vertex, in runs of triangles
    GP(TextureSet) textures;        // 0x20 set when the file is loaded
    S32 unk_24;                     // goes with textures to ProcModel::SetTextures, which only stores it
    U16 vertCount;                  // 0x28
    U16 edgeCount;                  // 0x2A
    U16 triCount;                   // 0x2C
    U16 linkCount;                  // 0x2E
    U16 pointCount;                 // 0x30
    U16 meshCount;                  // 0x32
    U16 lodVertex;                  // 0x34 its place selects the level of detail (SecondaryModel__Update)
    U16 windVertex;                 // 0x36 the wind is taken at its place (SecondaryModel__Simulate)
    char name[0x20];                // 0x38

    const Vec3f& Pos(int i) const { return verts[i].pos; }
};
SIZE_CHECK(ClothDef, 0x58);
OFFSET_CHECK(ClothDef, vertCount, 0x28);
OFFSET_CHECK(ClothDef, name, 0x38);

// A vertex of a render mesh of the cloth.
struct ClothVertexRef {
    GP(VertexBufferRef) buffer;
    S32 index;                      // 0x04

    Vec3f& Pos() { return *(Vec3f*)(buffer->buffer->data + index * buffer->buffer->stride); }
    Vec3f& Normal()
    {
        return *(Vec3f*)(buffer->buffer->data + (index * buffer->buffer->stride + buffer->buffer->normalOffset));
    }
};
SIZE_CHECK(ClothVertexRef, 0x8);

// Simulated state of a vertex of a cloth.
struct ClothVertex {
    GP(ClothVertexRef) refs;        // the render vertices at this place; the first one holds the position
    Vec3f next;                     // 0x04 position after the step
    Vec3f vel;                      // 0x10
    F32 radius;                     // 0x1C
    GP(Bone) bone;                  // 0x20 bone it is fixed to
    ClothVertex() {}
};
SIZE_CHECK(ClothVertex, 0x24);

// Entry in the list of the cloths that use the same settings (descriptive name).
struct SoftBodyUser {
    GP(void) body;
    GP(SoftBodyUser) prev;
    GP(SoftBodyUser) next;          // 0x08

    SoftBodyUser();
};
SIZE_CHECK(SoftBodyUser, 0xC);

// Settings of a cloth, section <name> of the settings files (names original; Acquire: from the Sagas source).
struct SoftBodyParams {
    GP(SoftBodyParams) prev;
    GP(SoftBodyParams) next;        // 0x04
    GP(SoftBodyUser) users;         // 0x08
    char name[9];                   // 0x0C
    char unk_15[3];
    S32 userCount;                  // 0x18
    union {
        struct {
            U8 focusControlFlag;    // 0x1C
            U8 highControlFlag;
            U8 mediumControlFlag;
            U8 lowControlFlag;
            U8 peripheryControlFlag; // 0x20
            U8 absentControlFlag;
        } b;
        U8 controlFlags[6];         // indexed by the level of detail
    };
    F32 iterationRate;              // 0x24
    F32 globalDamping;              // 0x28
    F32 decayTimeConstant;          // 0x2C
    Vec3f gravity;                  // 0x30
    F32 dragCoefficient;            // 0x3C
    Vec3f constraintDir;            // 0x40 way out of a collider

    SoftBodyParams();
    ~SoftBodyParams();
};
SIZE_CHECK(SoftBodyParams, 0x4C);
OFFSET_CHECK(SoftBodyParams, userCount, 0x18);
OFFSET_CHECK(SoftBodyParams, controlFlags, 0x1C);
OFFSET_CHECK(SoftBodyParams, constraintDir, 0x40);

// SecondaryModel::flags
enum {
    kSecondaryModelReset = 1,       // show the rest pose
    kSecondaryModelStale = 2        // the rest lengths are out of date
};

struct MeshLOD;

// Cloth that hangs from an instance (name from the Sagas source). vtable 0x80384488
struct SecondaryModel : public RenderEffect {
    GP(ClothDef) def;               // 0x04
    GP(Instance) owner;             // 0x08
    GP(ClothVertex) verts;          // 0x0C
    GP(ClothVertexRef) refs;        // 0x10
    GP(VertexBufferRef) buffers;    // 0x14 one for each mesh
    GP(ProcModel) strips;           // 0x18 one for each mesh
    GP(F32) edgeLengthSq;           // 0x1C
    GP(F32) triRadius;              // 0x20
    GP(F32) linkRadius;             // 0x24
    Aabb box;                       // 0x28
    GP(Colliders) colliders;        // 0x40
    GP(SoftBodyParams) params;      // 0x44
    GP(MeshLOD) lod;                // 0x48 picks the control flag
    U8 flags;                       // 0x4C kSecondaryModel bits

    // Without `detail` the common one picks the level of detail.
    SecondaryModel(ClothDef* d, Instance* o, MeshLOD* detail, const char* directory);
    virtual ~SecondaryModel();                                          // slot 0, 0x80279AE8
    virtual void Draw(Instance* inst, Mtx44* mtx, float distance);      // slot 1, 0x80279EF0
    virtual void GetName(Instance* inst);                               // slot 2, 0x8027B8A4
    virtual void UpdateBounds(Instance* inst);                          // slot 3, 0x8027B8D8
    virtual void UpdateBoundsScaled(Instance* inst, float scale);       // slot 4, 0x8027BA1C
    virtual void InitBounds(Instance* inst);                            // slot 5, 0x8027BA50
    virtual Aabb* GetBox() { return &box; }                             // slot 6, 0x802B1654

    // Callbacks for the normal of a vertex: its place in the rest pose, and the present one in the render mesh
    Vec3f* RestPos(int i) { return &def->verts[i].pos; }
    Vec3f* CurPos(int i) { return &verts[i].refs->Pos(); }
    Vec3f& Next(int i) { return verts[i].next; }
    Vec3f& Vel(int i) { return verts[i].vel; }
};
SIZE_CHECK(SecondaryModel, 0x50);
OFFSET_CHECK(SecondaryModel, box, 0x28);
OFFSET_CHECK(SecondaryModel, params, 0x44);
OFFSET_CHECK(SecondaryModel, flags, 0x4C);

// Chooses how much work a soft body gets: 0 to 3 by distance, 4 seen and 5 not seen by a view.
// MeshLODBase is descriptive.
struct MeshLODBase {
    virtual int GetLevel(const Vec3f* pos) = 0;     // slot 0
};
struct MeshLOD : MeshLODBase {
    S32 viewCount;                  // 0x04
    GP(GP(Mtx44)) views;            // 0x08
    // Settings; the distances are stored squared, the angle as the square of its cosine.
    F32 dist[3];                    // 0x0C: FocusDist, HighDist, MediumDist
    F32 PeripheryAcceptDist;        // 0x18
    F32 PeripheryRejectDist;        // 0x1C
    F32 PeripheryRejectAngle;       // 0x20

    MeshLOD();
    ~MeshLOD();
    virtual int GetLevel(const Vec3f* pos);         // slot 0
};
SIZE_CHECK(MeshLOD, 0x24);
OFFSET_CHECK(MeshLOD, dist, 0x0C);

extern "C" {
extern const S32 kChainMaskPinned;      // kChainPinned
extern const S32 kChainMaskSpring;      // kChainSpring
extern const S32 kChainMaskGravity;      // kChainGravity
extern const S32 kChainMaskWind;      // kChainWind
extern const S32 kChainMaskBox;      // kChainBox
extern const S32 kChainMaskNoCollision;      // kChainNoCollision
extern Vec3f gChainPrevNodeLocal;          // last node that was moved into the space of a collider
extern MeshLOD gMeshLod;                // detail levels of the soft bodies
extern GP(SoftBodyParams) gSoftBodyParams; // first settings in use
}

#endif
