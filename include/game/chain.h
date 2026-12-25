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

// One link of a chain: the bone it moves and the pose of the link in the world (descriptive name).
struct ChainLink {
    GP(Bone) bone;
    Mat33 rot;                      // 0x04
    Vec3f pos;                      // 0x28 end of the link; the start of the chain for link 0
};
SIZE_CHECK(ChainLink, 0x34);
OFFSET_CHECK(ChainLink, pos, 0x28);

// Bones "<name>1", "<name>2", ... of a skeleton, each the parent of the next (from the message "Cannot find bone %d
// (of %d) in chain %s"). Link 0 is the parent of the first bone. vtable 0x80381460
class BoneChain {
public:
    GP(BoneChain) child;            // 0x00 next chain with the same root
    GP(char) name;                  // 0x04
    S32 count;                      // 0x08
    GP(ChainLink) links;            // 0x0C
    GP(const Mtx44) world;          // 0x10 matrix of the instance
    F32 maxLinkLength;              // 0x14 without the scale; margin of the box
    F32 scale;                      // 0x18
    Aabb bounds;                    // 0x1C box around the links

    BoneChain() asm("BoneChain__ctor");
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
    Vec3f controlPos;               // 0x0C in the frame of the control bone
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

// Called at the end of a step of a chain; nothing in the game sets one.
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
    S32 skeletonLinks;              // 0x68 number of links that follow the skeleton
    F32 dt;                         // 0x6C
    S32 collided;                   // 0x70
    S32 unk_74;                     // 0x74 draws the box, as interactiveBox does
    S32 interactiveBox;             // 0x78 tunable
    char boxParent[16];             // 0x7C tunable: name of a bone
    Vec3f boxLocation;              // 0x8C tunable
    Vec3f boxOrientation;           // 0x98 tunable
    GP(Bone) boxBone;               // 0xA4
    Mtx44 boxLocal;                 // 0xA8 frame of the box on its bone
    Vec3f boxSize;                  // 0xE8 tunable
    S32 boxUsed;                    // 0xF4 a node has kChainBox
    Mtx44 box;                      // 0xF8
    Mtx44 boxInverse;               // 0x138
    F32 constraintScale;            // 0x178 tunable

    DynamicBoneChain() asm("DynamicBoneChain__Construct");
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

    ModelBoneChain() asm("ModelBoneChain__ctor");
    virtual ~ModelBoneChain();                                  // slot 0, 0x8023A1C0
    virtual int HasName(const char* name);                      // slot 5, 0x8023A6E8: also asks the next chain

    void SetNext(ModelBoneChain* c) { next = c; }
};
SIZE_CHECK(ModelBoneChain, 0x18C);
OFFSET_CHECK(ModelBoneChain, next, 0x17C);

// All chains of an actor's model (name from the Sagas source).
struct BoneChainSet {
    GP(ModelBoneChain) first;
    GP(AnimMixer) mixer;            // 0x04 calls the set when a group of bones has been posed
    GP(AnimMixerEntry) callback;    // 0x08 handle of that call
};
SIZE_CHECK(BoneChainSet, 0xC);

// Rope of CRope, at 0x40C of it; adds only a vtable (descriptive name). vtable 0x8037E070
class RopeChain : public DynamicBoneChain {
public:
    virtual ~RopeChain();                                       // slot 0, 0x8020C448
};
SIZE_CHECK(RopeChain, 0x17C);

// What the tuning tables keep of a node.
struct ChainNodeVars {
    S32 controlMask;
    F32 invMass;                    // 0x04
    F32 naturalFrequency;           // 0x08
    F32 dampingFactor;              // 0x0C
    F32 dragCoefficient;            // 0x10
};
SIZE_CHECK(ChainNodeVars, 0x14);

// What DynamicBoneChainParams (game/variables.h) keeps of a chain (field names from the tunables).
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
};
SIZE_CHECK(ChainVars, 0x58);

// Position and velocity of the load under a zip line, across it and up (descriptive name).
struct ZiplineSwing {
    Vec2f pos;
    Vec2f vel;                      // 0x08
};
SIZE_CHECK(ZiplineSwing, 0x10);

// Rope of a zip line, at 0x410 of CZipline: hangs between two points and sags under a load that swings on it
// (descriptive name; the settings are the values of "zipline_info"). vtable 0x803686E0
class ZiplineChain : public BoneChain {
public:
    F32 maxSag;                     // 0x38 1.2 times the setting
    F32 maxSagStart;                // 0x3C the sag grows up to this part of the rope
    F32 maxSagEnd;                  // 0x40 and shrinks after this one
    F32 springRate;                 // 0x44 weight of the load by the sag it causes
    F32 tautness;                   // 0x48
    F32 damping;                    // 0x4C
    F32 obbWidth;                   // 0x50 half of the setting
    F32 sagLimit;                   // 0x54 at the place of the load
    F32 taperStartSq;               // 0x58 squared, 5/6 of the limit
    F32 loadPos;                    // 0x5C 0 to 1 along the rope
    F32 loadMass;                   // 0x60 0 without a load
    ZiplineSwing swing;             // 0x64
    F32 sag;                        // 0x74 length of swing.pos
    F32 swingAngle;                 // 0x78
    GP(Vec3f) rest;                 // 0x7C the links without a load
    ZiplineSwing prevSwing;         // 0x80
    Segment line;                   // 0x90 from the start to the end of the rope
    F32 length;                     // 0xA8
    F32 yaw;                        // 0xAC
    Vec2f push;                     // 0xB0 of the player
    U32 loaded : 1;                 // 0xB8
    U32 pushStalled : 1;
    U32 nearLimit : 1;
    U32 unk_B8 : 29;
    F32 transferPoint;              // 0xBC 0 to 1 along the rope, 0 for none
    U32 indicator;                  // 0xC0 effect at the transfer point; id of an Emitter
    Vec3f transferPos;              // 0xC4

    ZiplineChain();                                             // 0x800AEB94
    virtual ~ZiplineChain();                                    // slot 0, 0x800AEBDC
    virtual int ClearBones();                                   // slot 1, 0x800AEC4C

    void SetMaxSag(float v) { maxSag = v * 1.2f; }
    void SetMaxSagStart(float v) { maxSagStart = v; }
    void SetMaxSagEnd(float v) { maxSagEnd = v; }
    void SetTautness(float v) { tautness = v; }
    void SetDamping(float v) { damping = v; }
    void SetObbWidth(float v) { obbWidth = v * 0.5f; }
    void SetTransferPoint(float v) { transferPoint = v * 0.01f; }
    void SetLoaded(int v) { loaded = v; }
    void SetPushStalled(int v) { pushStalled = v; }
    void SetNearLimit(int v) { nearLimit = v; }
    float MaxSag() const { return maxSag; }
    float ObbWidth() const { return obbWidth; }
    float Yaw() const { return yaw; }
    const Vec3f& Start() const { return line.a; }
    const Vec3f& End() const { return line.b; }
};
SIZE_CHECK(ZiplineChain, 0xD0);
OFFSET_CHECK(ZiplineChain, loadPos, 0x5C);
OFFSET_CHECK(ZiplineChain, rest, 0x7C);
OFFSET_CHECK(ZiplineChain, line, 0x90);
OFFSET_CHECK(ZiplineChain, push, 0xB0);
OFFSET_CHECK(ZiplineChain, transferPoint, 0xBC);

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
    S32 unk_24;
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

    virtual ~SecondaryModel();                                          // slot 0, 0x80279AE8
    virtual void Draw(Instance* inst, Mtx44* mtx, float distance);      // slot 1, 0x80279EF0
    virtual void GetName(Instance* inst);                               // slot 2, 0x8027B8A4
    virtual void UpdateBounds(Instance* inst);                          // slot 3, 0x8027B8D8
    virtual void UpdateBoundsScaled(Instance* inst, float scale);       // slot 4, 0x8027BA1C
    virtual void InitBounds(Instance* inst);                            // slot 5, 0x8027BA50
    virtual Aabb* GetBox();                                             // slot 6, 0x802B1654

    Vec3f* RestPos(int i) asm("SecondaryModel__GetRestPosition");                           // callbacks for the normal of a vertex
    Vec3f* CurPos(int i) asm("SecondaryModel__GetVertexPosition");
    Vec3f& Next(int i) { return verts[i].next; }
    Vec3f& Vel(int i) { return verts[i].vel; }
};
SIZE_CHECK(SecondaryModel, 0x50);
OFFSET_CHECK(SecondaryModel, box, 0x28);
OFFSET_CHECK(SecondaryModel, params, 0x44);
OFFSET_CHECK(SecondaryModel, flags, 0x4C);

extern "C" {
extern const S32 kChainMaskPinned;      // kChainPinned
extern const S32 kChainMaskSpring;      // kChainSpring
extern const S32 kChainMaskGravity;      // kChainGravity
extern const S32 kChainMaskWind;      // kChainWind
extern const S32 kChainMaskBox;      // kChainBox
extern const S32 kChainMaskNoCollision;      // kChainNoCollision
extern Vec3f gChainPrevNodeLocal;          // last node that was moved into the space of a collider
extern GP(SoftBodyParams) gSoftBodyParams; // first settings in use
}

#endif
