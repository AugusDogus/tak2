// The bone chains of an actor's model (hair, tails, cords): finds them in the skeleton, groups them in a set and steps them
// when the animation has posed their bones.
#define OWNS_80239820
#include "game/functions.h"
#include "game/animation.h"
#include "game/chain.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/script.h"

enum {
    kNameLength = 16,               // characters of a bone name that are used
    kChainPriority = 100,           // in the mixer: after the animations
    kRemoveBlendTicks = 20,
    kProfileChains = 0x1E,
    kAnimResetsChains = 0x8000      // AnimPlayer::flags: start again from the pose
};

extern "C" {
extern void* lbl_803813D0[];        // vtable of ModelBoneChain

BoneChainSet* BoneChainSet__ctor(BoneChainSet* self);
void BoneChainSet__Destroy(BoneChainSet* self, int flags);
void BoneChainSet__RegisterSkeletonCallback(BoneChainSet* self, ts_Actor* ts, int groups);
void BoneChainSet__AnimGroupCallback(BoneChainSet* self, Skeleton* skeleton, int group, AnimPlayer* player);
void BoneChainSet__OnBoneUpdated(BoneChainSet* self, int group, AnimPlayer* player);
int BoneChain__CreateFromModel(ModelBoneChain* self, ts_Actor* ts, const char* name);
U8 BoneChain__GetBoneGroup(ModelBoneChain* self);
int BoneGroupOf(ModelBoneChain* chain) asm("BoneChain__GetBoneGroup");
void BoneChain__UpdateForBone(ModelBoneChain* self, AnimPlayer* player);
}

static inline void Delete(BoneChainSet* set) { if (set) BoneChainSet__Destroy(set, 3); }

// The next one of all chains of a set: first those with the same root, then the next root.
static inline ModelBoneChain* NextOfAll(ModelBoneChain* chain)
{
    if (chain->child) return (ModelBoneChain*)(BoneChain*)chain->child;
    return chain->next;
}

// Keeps the set sorted by bone group.
static inline void Insert(BoneChainSet* set, ModelBoneChain* chain)
{
    unsigned group = BoneChain__GetBoneGroup(chain);
    if (group < BoneChain__GetBoneGroup(set->first)) {
        chain->next = set->first;
        set->first = chain;
    } else {
        ModelBoneChain* prev = set->first;
        ModelBoneChain* next;
        while ((next = prev->next) != 0 && group >= BoneChain__GetBoneGroup(next)) prev = next;
        chain->next = next;
        prev->next = chain;
    }
}

extern "C" {
// Constructor of BoneChainSet.
BoneChainSet* BoneChainSet__ctor(BoneChainSet* self)
{
    self->first = 0;
    self->mixer = 0;
    self->callback = 0;
    return self;
}

// Destructor of BoneChainSet.
void BoneChainSet__Destroy(BoneChainSet* self, int flags)
{
    ModelBoneChain* first = self->first;
    delete first;
    AnimMixer* mixer = self->mixer;
    if (mixer) {
        if (self->callback) AnimMixer__RemoveAnimation(mixer, &self->callback, kRemoveBlendTicks);
    }
    if (flags & 1) delete self;
}

// Makes a chain for each different "<name>!" among the bones. Returns 0 if there are none or one is not valid.
BoneChainSet* BoneChainSet__CreateFromModel(ts_Actor* ts)
{
    char name[kNameLength];
    BoneChainSet* set = 0;
    Skeleton* skeleton = ts->skeleton;
    if (skeleton == 0) return 0;
    BoneDef* bone = skeleton->defs;
    if (bone == 0) return 0;
    for (int i = 0; i < skeleton->boneCount; i++, bone++) {
        for (int j = 0; j < kNameLength; j++) {
            if ((U8)bone->name[j] == '!') {
                strncpy(name, bone->name, j);
                name[j] = 0;
                if (set == 0 || !set->first->HasName(name)) {
                    ModelBoneChain* chain = new ModelBoneChain;
                    if (chain == 0 || !BoneChain__CreateFromModel(chain, ts, name)) {
                        delete chain;
                        Delete(set);
                        return 0;
                    }
                    ModelBoneChain* same = 0;
                    if (set != 0) {
                        same = set->first;
                        while (same != 0) {
                            if (DynamicBoneChain__LinkIfSameRoot(same, chain)) break;
                            same = same->next;
                        }
                    }
                    if (same == 0) {
                        if (set == 0) {
                            set = BoneChainSet__ctor((BoneChainSet*)Heap_New(sizeof(BoneChainSet)));
                            if (set == 0) {
                                delete chain;
                                return 0;
                            }
                            set->first = chain;
                            chain->SetNext(0);
                        } else {
                            Insert(set, chain);
                        }
                    }
                }
                break;
            }
        }
    }
    if (set != 0) {
        int groups = 0;
        for (ModelBoneChain* chain = set->first; chain != 0; chain = chain->next) {
            for (BoneChain* child = chain->child; child != 0; child = child->child) ((ModelBoneChain*)child)->next = chain->next;
            groups |= 1 << BoneChain__GetBoneGroup(chain);
        }
        BoneChainSet__RegisterSkeletonCallback(set, ts, groups);
    }
    return set;
}

// Applies the tuning values to all chains.
void BoneChainSet__SetupAll(BoneChainSet* self)
{
    for (ModelBoneChain* chain = self->first; chain; chain = NextOfAll(chain)) DynamicBoneChain__LoadParams(chain);
}

// Lets the mixer of the model call the set for each of its bone groups (a bit mask).
void BoneChainSet__RegisterSkeletonCallback(BoneChainSet* self, ts_Actor* ts, int groups)
{
    if (groups) {
        S32* callback = &self->callback;
        if (self->mixer) {
            if (self->callback) AnimMixer__RemoveAnimation(self->mixer, callback, kRemoveBlendTicks);
        }
        AnimMixer* mixer = ts->mixer;
        self->mixer = mixer;
        AnimMixer__AddAnimation(mixer, (void*)BoneChainSet__AnimGroupCallback, (int)self, kChainPriority, groups, 0, callback);
    }
}

// The callback of the mixer, an AnimGroupFunc.
void BoneChainSet__AnimGroupCallback(BoneChainSet* self, Skeleton* skeleton, int group, AnimPlayer* player)
{
    BoneChainSet__OnBoneUpdated(self, group, player);
}

// Steps the chain that hangs from a bone group. Only the first one of a group is reached.
void BoneChainSet__OnBoneUpdated(BoneChainSet* self, int group, AnimPlayer* player)
{
    ModelBoneChain* chain = self->first;
    if (!chain) return;
    do {
        if (group == BoneGroupOf(chain)) {
            BoneChain__UpdateForBone(chain, player);
            break;
        }
        chain = chain->next;
    } while (chain);
}

void BoneChainSet__ResetAll(BoneChainSet* self)
{
    for (ModelBoneChain* chain = self->first; chain; chain = chain->next) chain->Reset();
}

// Disables all chains, in spite of the name.
void BoneChainSet__DeactivateAll(BoneChainSet* self)
{
    for (ModelBoneChain* chain = self->first; chain; chain = NextOfAll(chain)) chain->disabled = 1;
}

// Enables all chains, in spite of the name, and puts them back to the pose of the bones.
void BoneChainSet__ActivateAll(BoneChainSet* self)
{
    ModelBoneChain* chain;
    for (chain = self->first; chain; chain = NextOfAll(chain)) chain->disabled = 0;
    for (chain = self->first; chain; chain = chain->next) chain->Reset();
}

// Sets the length of the next step, in seconds.
void BoneChainSet__SetTimeScale(BoneChainSet* self, float stepTime)
{
    for (ModelBoneChain* chain = self->first; chain; chain = NextOfAll(chain)) chain->stepTime = stepTime;
}

// Sets what the chains collide with.
void BoneChainSet__SetUpdateMode(BoneChainSet* self, Colliders* colliders)
{
    for (ModelBoneChain* chain = self->first; chain; chain = NextOfAll(chain)) chain->colliders = colliders;
}

// Sets the tunable constraintScale, in spite of the name.
void BoneChainSet__SetExternalForceScale(BoneChainSet* self, float scale)
{
    for (ModelBoneChain* chain = self->first; chain; chain = NextOfAll(chain)) chain->constraintScale = scale;
}
}

// Extends a box by a chain and its children, or starts it if `extend` is 0.
static inline void AddBounds(ModelBoneChain* chain, Vec3f* lo, Vec3f* hi, int extend)
{
    if (chain->child) {
        BoneChain__GetBounds(chain->child, lo, hi, extend);
        extend = 1;
    }
    if (extend) {
        *lo = Min(*lo, chain->lo);
        *hi = Max(*hi, chain->hi);
    } else {
        *lo = chain->lo;
        *hi = chain->hi;
    }
}

extern "C" {
// The box around all chains. With `extend` it is added to the box that lo and hi hold.
void BoneChainSet__GetBounds(BoneChainSet* self, Vec3f* lo, Vec3f* hi, int extend)
{
    ModelBoneChain* chain = self->first;
    if (!chain) return;
    AddBounds(chain, lo, hi, extend);
    for (chain = self->first->next; chain; chain = chain->next) AddBounds(chain, lo, hi, 1);
}
}

// Constructor of ModelBoneChain.
extern "C" ModelBoneChain* BoneChain__ctor_8023A170(ModelBoneChain* self)
{
    DynamicBoneChain__Construct(self);
    float zero = 0.0f;
    OFF(void*, self, 0x34) = lbl_803813D0;
    self->next = 0;
    self->stepTime = zero;
    return self;
}

// Only the last child deletes the next chain, which all children of a chain share.
ModelBoneChain::~ModelBoneChain()
{
    if (!child) delete (ModelBoneChain*)next;
}

extern "C" {
// Builds the chain from the bones "<name>!1", "<name>!2", ... Link n can have one control bone:
// "<name>@n" sets kChainPinned, "<name>#n" kChainSpring, "<name>&n" both. Link 0 takes only @ and &.
// The error texts are formatted but not printed. All bones must be in one group.
int BoneChain__CreateFromModel(ModelBoneChain* self, ts_Actor* ts, const char* name)
{
    char boneName[0x18];
    char message[0x100];
    PORT_TEMP0(GP(Bone), bone);
    if (!BoneChain__SetName(self, (char*)name)) return self->ClearBones();
    Skeleton* skeleton = ts->skeleton;
    int count = 1;
    bone = skeleton->bones;
    int length = strlen(name);
    int i;
    for (i = 0; i < skeleton->boneCount; i++) {
        if (strncasecmp(bone->def->name, name, length) == 0 && bone->def->name[length] == '!') count++;
        bone++;
    }
    if (!self->AllocateBones(count)) return self->ClearBones();
    for (i = 1; i < count; i++) {
        sprintf(boneName, "%s!%d", (char*)self->name, i);
        Skeleton__FindBoneByName(skeleton, &bone, boneName);
        if (!self->SetBone(i, bone)) return self->ClearBones();
        sprintf(boneName, "%s#%d", (char*)self->name, i);
        if (Skeleton__FindBoneByName(skeleton, &self->nodes[i].control, boneName)) self->nodes[i].controlMask = lbl_80407058;
        sprintf(boneName, "%s@%d", (char*)self->name, i);
        if (Skeleton__FindBoneByName(skeleton, &bone, boneName)) {
            if (self->nodes[i].control != 0) {
                sprintf(message, "Overspecified chain control bone for %s!%d\n", (char*)self->name, i);
                sprintf(message, "    by including both bones %s#%d and %s@%d\n", (char*)self->name, i, (char*)self->name, i);
                return self->ClearBones();
            }
            self->nodes[i].control = bone;
            self->nodes[i].controlMask = lbl_80407054;
        }
        sprintf(boneName, "%s&%d", (char*)self->name, i);
        if (Skeleton__FindBoneByName(skeleton, &bone, boneName)) {
            if (self->nodes[i].control != 0) {
                sprintf(message, "Overspecified chain control bone for %s!%d\n", (char*)self->name, i);
                if (self->nodes[i].controlMask == lbl_80407058)
                    sprintf(message, "    by including both bones %s#%d and %s&%d\n", (char*)self->name, i, (char*)self->name, i);
                else
                    sprintf(message, "    by including both bones %s@%d and %s&%d\n", (char*)self->name, i, (char*)self->name, i);
                return self->ClearBones();
            }
            self->nodes[i].control = bone;
            self->nodes[i].controlMask = lbl_80407054 | lbl_80407058;
        }
    }
    sprintf(boneName, "%s@0", (char*)self->name);
    if (Skeleton__FindBoneByName(skeleton, &self->nodes[0].control, boneName)) self->nodes[0].controlMask = lbl_80407054;
    sprintf(boneName, "%s&0", (char*)self->name);
    if (Skeleton__FindBoneByName(skeleton, &bone, boneName)) {
        if (self->nodes[0].control != 0) {
            sprintf(message, "Overspecified control for start of chain %s\n", (char*)self->name);
            sprintf(message, "    by including both bones %s@0 and %s&0\n", (char*)self->name, (char*)self->name);
            return self->ClearBones();
        }
        self->nodes[0].control = bone;
        self->nodes[0].controlMask = lbl_80407054 | lbl_80407058;
    }
    int group = self->links[1].bone->def->group;
    for (i = 2; i < count; i++) {
        int g = self->links[i].bone->def->group;
        if (g != group) {
            sprintf(message, "Chain bone %s!%d is in group %d but is expected to be in group %d.\n", (char*)self->name, i, g, group);
            return self->ClearBones();
        }
    }
    if (!self->Attach(ts, &ts->mtx)) return self->ClearBones();
    self->disabled = 0;
    return 1;
}
}

int ModelBoneChain::HasName(const char* name)
{
    if (BoneChain::HasName(name)) return 1;
    int found = 0;
    ModelBoneChain* other = next;
    if (other) {
        if (other->HasName(name)) found = 1;
    }
    return found;
}

extern "C" {
// The bone group of the chain.
U8 BoneChain__GetBoneGroup(ModelBoneChain* self) { return self->links[1].bone->def->group; }

// Steps the chain after its bones have been posed. With kAnimResetsChains it is reset instead.
void BoneChain__UpdateForBone(ModelBoneChain* self, AnimPlayer* player)
{
    if (!self->disabled) {
        Profiler__Start(kProfileChains);
        if (player->flags & kAnimResetsChains) {
            self->Reset();
            player->blendLeft = 0;
        } else {
            DynamicBoneChain__Update(self, self->stepTime, (int)(Colliders*)self->colliders);
        }
        Profiler__Stop(kProfileChains);
    }
}
}
