// DynamicBoneChain: creation, the link to the bones of an instance, its tunables, and the reset to the pose of the bones.
#include "game/functions.h"
#include "game/chain.h"
#include "game/variables.h"

// Bits of ChainNode::controlMask.
extern const S32 kChainMaskPinned = 1, kChainMaskSpring = 2, kChainMaskGravity = 4, kChainMaskWind = 8, kChainMaskBox = 0x10, kChainMaskNoCollision = 0x20;

// Tuning table of a chain (descriptive name). While ChainVars::chain is set, Register binds the fields of that chain instead of these.
class DynamicBoneChainParams : public TuningTable {
public:
    ChainVars values;         // 0x24

    ChainVars* Settings() { return &values; }

    // slot 0, 0x8025A31C: the destructor
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8025A948
    virtual void Register();                                        // slot 2, 0x8025A364
    virtual int GetDataSize();                                      // slot 3, 0x8025A94C
};
SIZE_CHECK(DynamicBoneChainParams, 0x7C);

DynamicBoneChain::DynamicBoneChain()
{
    nextChain = 0;
    nodes = 0;
    hook = 0;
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

// Also sets up node 0, at the start of the first bone, together with node 1. Returns 1 even if the bone is missing.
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
    if (!BoneChain__CheckParent(this, 1, model, &halfSize)) return 0;
    nodes[0].radius = BoneRadius(halfSize);
    nodes[1].radius = nodes[0].radius;
    for (int i = 2; i < count; i++) {
        if (!BoneChain__CheckParent(this, i, model, &halfSize)) return 0;
        nodes[i].radius = BoneRadius(halfSize);
        nodes[i - 1].radius += nodes[i].radius;
        nodes[i - 1].radius *= 0.5f;
    }
    maxLinkLength = sqrtf(maxLinkLength);
    showBox = 0;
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


// Takes the tunables from the table with the name of the chain. The first chain of a name creates that table: the file is
// read straight into the chain and the table gets a copy. Then sets up the box, on its bone or in the world.
// An empty name of the bone finds the first one.
extern "C" void DynamicBoneChain__LoadParams(DynamicBoneChain* self)
{
    DynamicBoneChainParams* params = (DynamicBoneChainParams*)TuningTableList__FindByName(gTuning, self->name, sizeof(ChainVars));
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
        self->boxBone = Skeleton__GetBoneById(self->links[0].bone->skeleton, id);
        self->boxLocal.SetEulerZXY(self->boxOrientation);
        self->boxLocal.SetPos(self->boxLocation);
    } else {
        self->boxBone = 0;
        self->box.SetEulerZXY(self->boxOrientation);
        self->box.SetPos(self->boxLocation);
        Matrix__InvertAffine(&self->box, &self->boxInverse);
    }
}

// The entries that belong to the whole chain. A macro, because the values are members of two classes.
#define BIND_CHAIN(o)                                                                                                            \
    TuningTable__AddFloat(this, &(o)->iterationRate, "IterationRate", 300.0f, 0.0f, 3000.0f, -1);                                            \
    TuningTable__AddFloat(this, &(o)->globalDamping, "GlobalDamping", 0.97f, 0.0f, 1.0f, -1);                                                \
    TuningTable__AddVector(this, &(o)->gravity, "Gravity", 0.0f, -9.81f, 0.0f, -50.0f, -50.0f, -50.0f, 50.0f, 50.0f, 50.0f, -1);             \
    DataVarBool(this, &(o)->interactiveBox, "InteractiveBox", 0, -1);                                                            \
    TuningTable__AddString(this, (o)->boxParent, "BoxParent", "", 16, -1);                                                       \
    TuningTable__AddVector(this, &(o)->boxLocation, "BoxLocation", 0.0f, 0.0f, 0.0f, -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, -1);             \
    TuningTable__AddVector(this, &(o)->boxOrientation, "BoxOrientation", 0.0f, 0.0f, 0.0f, -1.58f, -1.58f, -1.58f, 1.58f, 1.58f, 1.58f, -1); \
    TuningTable__AddVector(this, &(o)->boxSize, "BoxSize", 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, -1);                        \
    TuningTable__AddFloat(this, &(o)->constraintScale, "ConstraintScale", 1.0f, 0.0f, 2.0f, -1)

// Binds the values of a chain, or without one those of the table itself, which then has no nodes.
inline void DynamicBoneChainParams::Register()
{
    delete[] values.nodes;
    DynamicBoneChain* chain = values.chain;
    if (chain) {
        char name[100];
        for (int i = 0; i < chain->count; i++) {
            sprintf(name, "ControlMask%d", i);
            if (chain->nodes[i].controlMask == 0) DataVarInt(this, &chain->nodes[i].controlMask, name, kChainGravity, 0, 31, -1);
            else DataVarInt(this, &chain->nodes[i].controlMask, name, chain->nodes[i].controlMask, 0, 31, -1);
            sprintf(name, "Mass%d", i);
            // The file has the mass, the value is 1 / mass.
            TuningTable__AddReciprocal(this, &chain->nodes[i].invMass, name, 1.0f, 0.0f, 100.0f, -1);
            sprintf(name, "NaturalFrequency%d", i);
            TuningTable__AddFloat(this, &chain->nodes[i].naturalFrequency, name, 6.0f, 0.0f, 50.0f, -1);
            sprintf(name, "DampingFactor%d", i);
            TuningTable__AddFloat(this, &chain->nodes[i].dampingFactor, name, 1.0f, 0.0f, 3.0f, -1);
            sprintf(name, "DragCoefficient%d", i);
            TuningTable__AddFloat(this, &chain->nodes[i].dragCoefficient, name, 0.0f, 0.0f, 5.0f, -1);
        }
        BIND_CHAIN(chain);
    } else {
        values.count = 0;
        values.nodes = 0;
        BIND_CHAIN(&values);
    }
}

inline void DynamicBoneChainParams::HandleEvent(int id, void* data, CActor* sender) {}
inline int DynamicBoneChainParams::GetDataSize() { return sizeof(ChainVars); }

// BoneChain__LinkIfSameRoot for chains with a simulation: keeps nextChain equal to child.
extern "C" int DynamicBoneChain__LinkIfSameRoot(DynamicBoneChain* self, DynamicBoneChain* other)
{
    if (BoneChain__LinkIfSameRoot(self, other)) {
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
        BoneChain__FinishReset(this);
    }
}
