// DynamicBoneChain: creation, the link to the bones of an instance, its tunables, and the reset to the pose of the bones.
#define OWNS_80248240
#include "game/functions.h"
#include "game/chain.h"
#include "game/offset.h"
#include "game/variables.h"

extern "C" {
extern char lbl_80381418[];             // vtable of DynamicBoneChain
char* strcpy(char* to, const char* from);
}

// Constructor.
extern "C" DynamicBoneChain* DynamicBoneChain__Construct(DynamicBoneChain* self)
{
    BoneChain__ctor_8023E714(self);
    OFF(void*, self, 0x34) = lbl_80381418;
    self->nextChain = 0;
    self->nodes = 0;
    self->hook = 0;
    return self;
}

DynamicBoneChain::~DynamicBoneChain() { delete[] nodes; }

int DynamicBoneChain::ClearBones()
{
    delete[] nodes;
    nodes = 0;
    return BoneChain::ClearBones();
}

int DynamicBoneChain::AllocateBones(int n)
{
    if (BoneChain::AllocateBones(n)) {
        nodes = new ChainNode[count];
        if (!nodes) {
            delete[] links;
            links = 0;
            return 0;
        }
    }
    return 1;
}

// Also sets up node 0, at the start of the parent bone, together with node 1. Returns 1 even if the bone is missing.
int DynamicBoneChain::SetBone(int i, Bone* bone)
{
    if (BoneChain::SetBone(i, bone)) {
        BoneDef* def = bone->def;
        nodes[i].controlMask = 0;
        nodes[i].control = 0;
        nodes[i].restLengthSq = def->length * def->length;
        nodes[i].controlPos = def->end;
        nodes[i].force.Zero();
        nodes[i].invMass = 1.0f;
        if (i == 1) {
            nodes[0].controlMask = 0;
            nodes[0].control = 0;
            nodes[0].controlPos = links[1].bone->def->start;
            nodes[0].force.Zero();
            nodes[0].invMass = 1.0f;
        }
    }
    return 1;
}

// halfSize: of the box around the bone, in its bind pose. The radius does not count z.
static inline float BoneRadius(const Vec3f& halfSize) { return sqrtf(halfSize.x * halfSize.x + halfSize.y * halfSize.y); }

// Pins node 0 to the parent bone unless it has a control bone, takes the radius of the nodes from the model and sets the
// tunables to their defaults. Returns 0 if a bone is not the parent of the next one.
int DynamicBoneChain::Attach(Instance* inst, const Mtx44* mtx)
{
    if (nodes[0].control == 0 && links[0].bone != 0) {
        nodes[0].control = links[0].bone;
        nodes[0].controlMask = kChainPinned;
    }
    Model* model = inst->GetModel(0.0f);
    Vec3f halfSize;
    maxLinkLength = 0.0f;       // squared until the end of the loop
    if (!BoneChain__CheckParent(this, 1, (int)model, &halfSize)) return 0;
    nodes[0].radius = BoneRadius(halfSize);
    nodes[1].radius = nodes[0].radius;
    for (int i = 2; i < count; i++) {
        if (!BoneChain__CheckParent(this, i, (int)model, &halfSize)) return 0;
        nodes[i].radius = BoneRadius(halfSize);
        nodes[i - 1].radius += nodes[i].radius;
        nodes[i - 1].radius *= 0.5f;
    }
    maxLinkLength = sqrtf(maxLinkLength);
    unk_74 = 0;
    interactiveBox = 0;
    boxParent[0] = 0;
    iterationRate = 300.0f;
    globalDamping = 1.0f;
    boxLocation.Zero();
    boxOrientation.Zero();
    boxBone = 0;
    boxLocal.SetIdentity();
    boxSize.Set(1.0f, 1.0f, 1.0f);
    box.SetIdentity();
    boxInverse.SetIdentity();
    constraintScale = 1.0f;
    world = mtx;
    Reset();
    return 1;
}

// Mtx44::SetEulerZXY, which the header defines too early for Mul to be inlined into it.
static inline void SetEulerZXY(Mtx44& m, const Vec3f& angles)
{
    Mtx44 tx;
    Mtx44& x = tx;
    Mtx44 y;
    Mtx44 z;
    Mtx44 xy;
    x.SetRotX(angles.x);
    y.SetRotY(angles.y);
    z.SetRotZ(angles.z);
    xy.Mul(x, y);
    m.Mul(z, xy);
}
static inline void SetPos(Mtx44& m, const Vec3f& p)
{
    m.m[3][0] = p.x;
    m.m[3][1] = p.y;
    m.m[3][2] = p.z;
}

// Takes the tunables from the table with the name of the chain. The first chain of a name creates that table: the file is
// read straight into the chain and the table gets a copy. Then sets up the box, on its bone or in the instance.
extern "C" void DynamicBoneChain__LoadParams(DynamicBoneChain* self)
{
    DynamicBoneChainParams* params = (DynamicBoneChainParams*)TuningTable__FindByName(gTuning, self->name, sizeof(ChainVars));
    if (!params) {
        params = new DynamicBoneChainParams;
        params->Settings()->chain = self;
        TuningTable__Load(params, self->name, "var");
        TuningTableList__Add(gTuning, params);
        ChainVars& vars = params->values;
        vars.count = self->count;
        vars.nodes = new ChainNodeVars[self->count];
        for (int i = 0; i < self->count; i++) {
            vars.nodes[i].controlMask = self->nodes[i].controlMask;
            vars.nodes[i].invMass = self->nodes[i].invMass;
            vars.nodes[i].naturalFrequency = self->nodes[i].naturalFrequency;
            vars.nodes[i].dampingFactor = self->nodes[i].dampingFactor;
            vars.nodes[i].dragCoefficient = self->nodes[i].dragCoefficient;
        }
        vars.iterationRate = self->iterationRate;
        vars.globalDamping = self->globalDamping;
        vars.gravity = self->gravity;
        vars.interactiveBox = self->interactiveBox;
        strcpy(vars.boxParent, self->boxParent);
        vars.boxLocation = self->boxLocation;
        vars.boxOrientation = self->boxOrientation;
        vars.boxSize = self->boxSize;
        vars.constraintScale = self->constraintScale;
    } else {
        ChainVars& vars = params->values;
        for (int i = 0; i < self->count; i++) {
            self->nodes[i].controlMask = vars.nodes[i].controlMask;
            self->nodes[i].invMass = vars.nodes[i].invMass;
            self->nodes[i].naturalFrequency = vars.nodes[i].naturalFrequency;
            self->nodes[i].dampingFactor = vars.nodes[i].dampingFactor;
            self->nodes[i].dragCoefficient = vars.nodes[i].dragCoefficient;
        }
        self->iterationRate = vars.iterationRate;
        self->globalDamping = vars.globalDamping;
        self->gravity = vars.gravity;
        self->interactiveBox = vars.interactiveBox;
        strcpy(self->boxParent, vars.boxParent);
        self->boxLocation = vars.boxLocation;
        self->boxOrientation = vars.boxOrientation;
        self->boxSize = vars.boxSize;
        self->constraintScale = vars.constraintScale;
    }
    U8 id;
    if (Skeleton__FindBoneIdByName(self->links[0].bone->skeleton, &id, self->boxParent)) {
        self->boxBone = (Bone*)Skeleton__GetBoneById(self->links[0].bone->skeleton, id);
        SetEulerZXY(self->boxLocal, self->boxOrientation);
        SetPos(self->boxLocal, self->boxLocation);
    } else {
        self->boxBone = 0;
        SetEulerZXY(self->box, self->boxOrientation);
        SetPos(self->box, self->boxLocation);
        Matrix__InvertAffine(&self->box, &self->boxInverse);
    }
}

// BoneChain__LinkIfSameRoot for chains with a simulation: keeps nextChain equal to child.
extern "C" int DynamicBoneChain__LinkIfSameRoot(DynamicBoneChain* self, DynamicBoneChain* other)
{
    if (BoneChain__LinkIfSameRoot((char*)self, (char*)other)) {
        other->nextChain = self->nextChain;
        self->nextChain = other;
        return 1;
    }
    return 0;
}

// Puts all nodes on their bones, at rest.
void DynamicBoneChain::Reset()
{
    if (Bone__IsRenderable(links[1].bone)) {
        BoneChain__ResetLinks(this);
        nodes[0].pos = links[0].pos;
        nodes[0].vel.Zero();
        for (int i = 1; i < count; i++) {
            nodes[i].pos = links[i].pos;
            nodes[i].vel.Zero();
            nodes[i].prevGoal = nodes[i].pos;
            nodes[i].goal = nodes[i].prevGoal;
        }
        collided = 0;
        dt = 0.0f;
        BoneChain__ApplyRootTransform(this);
    }
}
