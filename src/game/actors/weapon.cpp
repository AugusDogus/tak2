// Weapons: definitions, the weapon in the hand of its holder, the inventory of a holder, and the registry of all definitions.
#define OWNS_800846A0
#include "game/functions.h"
#include "game/actor.h"
#include "game/chain.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/lodbounds.h"
#include "game/query.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"

// Where the holder has the weapon: the bone that Weapon__GetBone looks up.
enum WeaponPart {
    kPartHandLeft = 0,
    kPartHandRight = 1,
    kPartMouth = 2,
    kPartEyeball = 3,
    kPartMain = 4,
    kPartCannon = 5,
    kPartNamed = 6,             // the bone named in the weapon
    kPartRattle = 7,
    kPartHead = 8,
    kPartBarrel = 9,
    kPartPelvis = 10,
    kPartStaff = 11,
    kPartClub = 12,
    kPartJaw = 13,
    kPartBlowgun = 14,
    kPartThwark = 15,
    kPartHandRight2 = 16,
    kPartBicepLeft = 17,
    kPartClub1 = 18,
    kPartFootRight = 19,
    kPartFootLeft = 20,
    kPartNeck3 = 21,
    kPartNeck6 = 22,
    kPartTail1 = 23,
    kPartTentacle = 25,
    kPartWeapon = 26,
    kPartTongue = 27,
    kPartDreamshaker = 28
};

// Bits of WeaponDef::flags that weapons.h does not name.
enum {
    kWeaponAtBoneStart = 4      // held at the start of the bone, not at its end
};

// Flag of Weapon__StartAnimation.
enum { kWeaponAnimSecondPlayer = 0x100 };

// The last level that can have a bit in WeaponRecord::levels.
enum { kLastWeaponLevel = LEVEL_HOLOCHRIS };

// The shapes that the chains of a weapon collide with, and room for them.
template <int N> struct ColliderBuffer : Colliders {
    GP(CollisionShape) buffer[N];

    ColliderBuffer() { count = 0; capacity = N; items = buffer; }
    void Collect(PooledListChunk* list)
    {
        if (!list) return;
        for (Contact* c = list->items; c; c = c->next)
            for (Touch* t = c->touches; t; t = t->next) {
                if (count >= capacity) return;
                items[count++] = t->b;
            }
    }
};

extern "C" {
Vec3f GetBoneStart(void* actor, int bone) asm("CActor__GetBoneStartPos");
void SortPointers(void*, int, int, int (*)(const void*, const void*)) asm("qsort");

void Weapon__Hide(Weapon* self);
int Weapon__IsHidden(Weapon* self);
Vec3f Weapon__GetBonePos(Weapon* self, CActor* owner, int part, U8* boneOut);
Weapon* WeaponInventory__SelectNext(WeaponInventory* self);
int WeaponInventory__FindEmptySlot(WeaponInventory* self);
int WeaponInventory__FindSlot(WeaponInventory* self, int type);
int WeaponInventory__Refill(WeaponInventory* self, int slot);
WeaponDef* WeaponRegistry__Find(WeaponRegistry* self, U32 type);
Weapon* WeaponRegistry__CreateWeapon(WeaponRegistry* self, int type);
void WeaponRegistry__DestroyWeapon(WeaponRegistry* self, GP(Weapon)* slot);
int WeaponRegistry__CompareTypes(const void* a, const void* b);
}

// ---- Definitions ----

WeaponDef::WeaponDef()
{
    type = -1;
    modelId = 0;
}

WeaponDef::~WeaponDef() {}

// Assignment that returns the vector by value.
static inline Vec3f Assign(Vec3f& to, const Vec3f& from)
{
    to.Set(from.x, from.y, from.z);
    return to;
}

void WeaponDef::Init(const WeaponParams* params)
{
    type = params->type;
    modelId = params->modelId;
    Assign(offset, params->offset);
    Assign(angles, params->angles);
    Assign(size, params->size);
    startScale = params->startScale;
    growRate = params->growRate;
    unk_34 = params->unk_3C;
    maxCount = params->maxCount;
    gravity = params->gravity;
    flags = params->flags;
    unk_44 = params->unk_0C;
    InitRecord(params->record);
}

// Deletes a weapon that the definition made.
extern "C" void WeaponDef__DestroyWeapon(WeaponDef* self, Weapon* weapon)
{
    if (weapon) {
        weapon->~Weapon();
        MemFree(weapon);
    }
}

// ---- Weapons ----

// The instance of a weapon is allocated as a ts_Actor, so that it can play animations.
static inline ts_Actor* Ts(const Weapon* weapon) { return (ts_Actor*)weapon->model; }

// The weapon starts hidden. One without a model has an empty instance.
Weapon::Weapon(WeaponDef* d)
{
    emitter = 0;
    deflected = 0;
    def = d;
    scale = d->startScale;
    ts_Actor* ts = (ts_Actor*)MemAlloc(sizeof(ts_Actor), 8);
    model = ts;
    memset(ts, 0, sizeof(ts_Actor));
    ModelRef ref;
    ref.model = (Model*)def->modelId;
    ref.lods = 0;
    if (ref.model) {
        Instance__Initialize((char*)model, 0, 3);
        Instance__InitFromModel(&ref, model, &Ts(this)->actorInfo, 1);
        int skeleton = Instance__GetSkeleton((char*)model);
        if (skeleton) ((ts_Actor*)model)->mixer = (AnimMixer*)AnimMixer__Create(3, skeleton);
        chains = (BoneChainSet*)BoneChainSet__CreateFromModel(model);
        if (chains) BoneChainSet__SetupAll((char*)chains);
        model->mtx.SetIdentity();
        Weapon__Hide(this);
        SceneMgr__AttachInstance(model, 0, 0);
        if (d->flags & kWeaponHolographic) Instance__SetHolographic(model, 1);
    } else {
        Instance__Initialize((char*)model, 0, 0);
        chains = 0;
        memset(model, 0, sizeof(Instance));
        model->mtx.SetIdentity();
        Weapon__Hide(this);
    }
    unk_08 = 0.0f;
    count = def->maxCount;
}

Weapon::~Weapon()
{
    if (model) {
        if (def->modelId) {
            SceneMgr__DetachInstance(model, 0);
            Instance__Release(model);
        }
        Instance__DestroyMixer((char*)model);
        MemFree(model);
        model = 0;
        if (chains) BoneChainSet__Destroy((char*)chains, 3);
    }
}

// Hides the weapon and stops its emitter.
extern "C" void Weapon__Hide(Weapon* self)
{
    self->model->flags |= kInstanceHidden;
    if (self->emitter) Emitter__Deactivate((void*)self->emitter);
}

// Shows the weapon at its first size and starts its emitter.
extern "C" void Weapon__Show(Weapon* self)
{
    self->scale = self->def->startScale;
    self->model->flags &= ~kInstanceHidden;
    if (self->emitter) Emitter__Activate((void*)self->emitter);
    self->resetChains = 1;
}

// Whether the weapon is hidden.
extern "C" int Weapon__IsHidden(Weapon* self) { return self->model->flags & kInstanceHidden; }

// Id of the bone of the owner that is meant by a WeaponPart; 0 if there is none.
extern "C" U8 Weapon__GetBone(Weapon* self, CActor* owner, int part)
{
    U8 bone = 0;
    switch (part) {
    case kPartHandLeft:
        CActor__GetBoneMatrix(owner, "handleft", &bone);
        break;
    case kPartHandRight:
        CActor__GetBoneMatrix(owner, "handright", &bone);
        break;
    case kPartCannon:
        CActor__GetBoneMatrix(owner, "cannon", &bone);
        break;
    case kPartMouth:
        CActor__GetBoneMatrix(owner, "mouth", &bone);
        break;
    case kPartBlowgun:
        CActor__GetBoneMatrix(owner, "blowgun", &bone);
        break;
    case kPartEyeball:
        CActor__GetBoneMatrix(owner, "at eyeball", &bone);
        if (bone == 0) CActor__GetBoneMatrix(owner, "eyeball", &bone);
        break;
    case kPartMain:
        CActor__GetBoneMatrix(owner, "main", &bone);
        break;
    case kPartNamed:
        CActor__GetBoneMatrix(owner, self->unk_10, &bone);
        break;
    case kPartRattle:
        CActor__GetBoneMatrix(owner, "rattle", &bone);
        break;
    case kPartHead:
        CActor__GetBoneMatrix(owner, "head", &bone);
        break;
    case kPartBarrel:
        CActor__GetBoneMatrix(owner, "Barrel", &bone);
        break;
    case kPartPelvis:
        CActor__GetBoneMatrix(owner, "Pelvis", &bone);
        break;
    case kPartStaff:
        CActor__GetBoneMatrix(owner, "Staff", &bone);
        break;
    case kPartJaw:
        CActor__GetBoneMatrix(owner, "jaw", &bone);
        break;
    case kPartClub:
        CActor__GetBoneMatrix(owner, "club", &bone);
        break;
    case kPartClub1:
        CActor__GetBoneMatrix(owner, "club1", &bone);
        break;
    case kPartFootRight:
        CActor__GetBoneMatrix(owner, "footright", &bone);
        break;
    case kPartFootLeft:
        CActor__GetBoneMatrix(owner, "footleft", &bone);
        break;
    case kPartHandRight2:
        CActor__GetBoneMatrix(owner, "handright", &bone);
        break;
    case kPartNeck3:
        CActor__GetBoneMatrix(owner, "neck3", &bone);
        break;
    case kPartNeck6:
        CActor__GetBoneMatrix(owner, "neck6", &bone);
        break;
    case kPartThwark:
        CActor__GetBoneMatrix(owner, "thwark", &bone);
        break;
    case kPartBicepLeft:
        CActor__GetBoneMatrix(owner, "bicepleft", &bone);
        break;
    case kPartTail1:
        CActor__GetBoneMatrix(owner, "tail1", &bone);
        break;
    case kPartTentacle:
        CActor__GetBoneMatrix(owner, "tenticle6a", &bone);
        break;
    case kPartWeapon:
        CActor__GetBoneMatrix(owner, "weapon", &bone);
        break;
    case kPartTongue:
        CActor__GetBoneMatrix(owner, "tongue3", &bone);
        break;
    case kPartDreamshaker:
        CActor__GetBoneMatrix(owner, "dreamshaker", &bone);
        break;
    }
    return bone;
}

// Velocity of a link, from the last step of the chain if there was one.
static inline Vec3f LinkVelocity(const DynamicBoneChain* chain, int i)
{
    if (IsZero(chain->dt, 1.0f)) return chain->nodes[i].vel;
    float inv = 1.0f / chain->dt;
    return (chain->links[i].pos - chain->nodes[i].pos).Ref() * inv;
}

// Poses the weapon at a part of its owner, lets it grow, moves its chains against the objects around them, and advances
// its animation by `ticks`. Gives the place, the rotation of the hand, and that rotation behind the fixed angles of the
// definition. Returns 0 while the weapon is hidden or when the bone is scaled to nothing. The last argument is not used.
extern "C" int Weapon__UpdatePose(Weapon* self, CActor* owner, int part, Mat33* hand, Mat33* turned, Vec3f* place, int ticks, S32*)
{
    int hasBones = 1;
    if (!owner->ts->skeleton) hasBones = 0;
    if (Weapon__IsHidden(self)) return 0;
    U8 bone;
    if (hasBones) *place = Weapon__GetBonePos(self, owner, part, &bone);
    else *place = owner->pos;

    if (self->def->flags & kWeaponGrowByFactor) self->scale += self->scale * self->def->growRate * gTime.dt;
    else self->scale += self->def->growRate * gTime.dt;
    if (!(self->def->flags & kWeaponKeepGrowing) && self->scale > 1.0f) self->scale = 1.0f;

    Mat33 fixed;
    fixed.SetIdentity();
    if (LenSq(self->def->angles) > 0.0f) fixed.SetEuler(self->def->angles);
    if (!(self->def->flags & kWeaponFollowActor) && hasBones) {
        Mat33 r;
        CActor__GetBoneModelRotation(owner, bone, &r);
        if (Abs(r.m[0]) < 1e-7f && Abs(r.m[4]) < 1e-7f && Abs(r.m[8]) < 1e-7f) return 0;
        Matrix3__Orthonormalize(&r);
        *hand = r * owner->Rot();
    } else {
        *hand = owner->rot;
    }
    Mtx44& pose = self->model->mtx;
    pose.Set(fixed * (*hand * self->scale));
    *turned = fixed * *hand;
    Vec3f pos = *place + self->def->offset * *hand;
    self->model->mtx.SetPos(pos);
    if (self->def->modelId) self->model->UpdateBounds();

    if (self->chains) {
        if (self->emitter) self->chainVelocity = LinkVelocity(self->chains->first, 6);
        Vec3f lo;
        Vec3f hi;
        BoneChainSet__SetTimeScale(self->chains, gTime.dt);
        if (WindMgr__CollectActive(0, 0x10)) WindMgr__TransformForces(0, 0);
        BoneChainSet__GetBounds(self->chains, &lo, &hi, 0);
        CQueryAabb query;
        query.box.Set(lo, hi);
        gCollision->pool.Rewind();
        query.excludeMask = kLayer80000000.Plus(kLayer00000002).Plus(kLayer00000004).Plus(kLayer00000020);
        ColliderBuffer<50> colliders;
        colliders.Collect(gCollision->Find(&query));
        BoneChainSet__SetUpdateMode(self->chains, &colliders);
        if (self->resetChains) {
            BoneChainSet__ResetAll(self->chains);
            self->resetChains = 0;
        }
    }

    if (Ts(self)->mixer) {
        if (self->def->flags & kWeaponAnimateWithOwner) {
            Ts(self)->players[0].frame = owner->ts->players[0].frame;
            AnimMixer__Update(Ts(self)->mixer, 0, 1);
        } else {
            AnimMixer__Update(Ts(self)->mixer, ticks, 1);
        }
    }
    return 1;
}

// Plays an animation on the weapon. allBones: also those that the animation does not name.
extern "C" void Weapon__StartAnimation(Weapon* self, void* animation, int flags, int allBones)
{
    if (flags & kWeaponAnimSecondPlayer) Instance__StartAnimation(self, self->model, animation, flags, allBones, 0, 1);
    else Instance__StartAnimation(self, self->model, animation, flags, allBones, 0, 0);
}

// Place of a WeaponPart of the owner in the world. boneOut may be 0.
extern "C" Vec3f Weapon__GetBonePos(Weapon* self, CActor* owner, int part, U8* boneOut)
{
    U8 bone = Weapon__GetBone(self, owner, part);
    if (boneOut) *boneOut = bone;
    Vec3f pos;
    if (self->def->flags & kWeaponAtBoneStart) pos = GetBoneStart(owner, bone);
    else pos = CActor__GetBonePos(owner, bone);
    return pos;
}

// ---- Inventory ----

WeaponInventory::WeaponInventory(WeaponRegistry* r)
{
    registry = r;
    GP(Weapon)* slot = slots;
    for (int i = 0; i < kWeaponNone; i++) *slot++ = 0;
    current = kWeaponNone;
}

WeaponInventory::~WeaponInventory()
{
    for (unsigned i = 0; i < kWeaponNone; i++) WeaponRegistry__DestroyWeapon(registry, &slots[i]);
}

// Gives a weapon of a type, or fills up the one that is there. 0 if that fails.
extern "C" int WeaponInventory__Add(WeaponInventory* self, int type)
{
    int slot = WeaponInventory__FindSlot(self, type);
    if (slot != kWeaponNone) return WeaponInventory__Refill(self, slot);
    int empty = WeaponInventory__FindEmptySlot(self);
    int added = 0;
    if (empty) {
        Weapon* weapon = WeaponRegistry__CreateWeapon(self->registry, type);
        self->slots[empty] = weapon;
        added = 1;
        if (!weapon) added = 0;
    }
    return added;
}

// Selects the weapon of a type and returns it. Without one nothing is selected.
extern "C" Weapon* WeaponInventory__Select(WeaponInventory* self, int type)
{
    int slot = WeaponInventory__FindSlot(self, type);
    Weapon* weapon;
    if (slot != kWeaponNone) {
        self->current = slot;
        weapon = self->slots[slot];
    } else {
        self->current = slot;
        weapon = 0;
    }
    return weapon;
}

// The selected weapon. If its slot has become empty, the next one with shots left is selected.
// All callers pass 1 as the second argument, which is not used.
extern "C" Weapon* WeaponInventory__GetCurrent(WeaponInventory* self, int)
{
    if (self->current == kWeaponNone) return 0;
    if (!self->slots[self->current]) WeaponInventory__SelectNext(self);
    return self->slots[self->current];
}

// Type of the selected weapon, kWeaponNone without one.
extern "C" int WeaponInventory__GetCurrentType(WeaponInventory* self)
{
    Weapon* weapon = WeaponInventory__GetCurrent(self, 1);
    int type;
    if (weapon) type = weapon->def->type;
    else type = kWeaponNone;
    return type;
}

// The slot after i; the last one is followed by slot 1.
static inline int NextSlot(int i)
{
    unsigned next = i + 1;
    int slot = 1;
    if (!(next >= kWeaponNone)) slot = next;
    return slot;
}

// Selects the next weapon that has shots left and returns it; 0 if there is no other.
extern "C" Weapon* WeaponInventory__SelectNext(WeaponInventory* self)
{
    int i = NextSlot(self->current);
    do {
        Weapon* weapon = self->slots[i];
        if (weapon && weapon->count) {
            self->current = i;
            return self->slots[i];
        }
        i = NextSlot(i);
    } while (i != self->current);
    return 0;
}

// An empty slot: the selected one, or the first one after it. 0 if all are taken.
extern "C" int WeaponInventory__FindEmptySlot(WeaponInventory* self)
{
    if (self->current != kWeaponNone && !self->slots[self->current]) return self->current;
    int start = self->current;
    int i = NextSlot(start);
    do {
        if (!self->slots[i]) return i;
        i = NextSlot(i);
    } while (i != start);
    return 0;
}

// Slot with a weapon of a type, or kWeaponNone.
extern "C" int WeaponInventory__FindSlot(WeaponInventory* self, int type)
{
    int i;
    for (i = 0; i < kWeaponNone; i++) {
        Weapon* weapon = self->slots[i];
        if (weapon && weapon->def->type == type) return i;
    }
    return i;
}

// Fills up the weapon in a slot. 0 if the slot is empty.
extern "C" int WeaponInventory__Refill(WeaponInventory* self, int slot)
{
    Weapon* weapon;
    if (!slot || !(weapon = self->slots[slot])) return 0;
    weapon->count = weapon->def->maxCount;
    return 1;
}

// ---- Registry ----

static inline void Init(WeaponRegistry* self, int n, int owns)
{
    self->defs = new Array<WeaponDef*>(n, n);
    self->ownsDefs = owns;
}

// Constructor of WeaponRegistry.
extern "C" WeaponRegistry* WeaponRegistry__ctor(WeaponRegistry* self)
{
    Init(self, 8, 1);
    return self;
}

// Destructor of WeaponRegistry.
extern "C" void WeaponRegistry__dtor(WeaponRegistry* self, int flags)
{
    if (self->ownsDefs) {
        unsigned n = self->defs->count;
        for (unsigned i = 0; i < n; i++) {
            WeaponDef* def = self->defs->At(i);
            delete def;
        }
    }
    self->defs->Clear();
    delete self->defs;
    if (flags & 1) delete self;
}

static inline void Sort(Array<WeaponDef*>* defs, int (*compare)(const void*, const void*))
{
    int n = defs->count;
    if (n) SortPointers(&defs->At(0), n, sizeof(WeaponDef*), compare);
}

static inline int Register(WeaponRegistry* self, WeaponDef* def) { return self->defs->Add(def); }

// Makes the definitions of the rows that the level needs and sorts them by type. 0 if one could not be made.
extern "C" int WeaponRegistry__Load(WeaponRegistry* self, WeaponRecord* records, unsigned n)
{
    if (n) {
        int level = gWorld->setup->level;
        if (level > kLastWeaponLevel) return 1;
        unsigned long long mask = __ashldi3(1, level);
        for (unsigned i = 0; i < n; i++) {
            WeaponRecord* r = &records[i];
            if (r->levels & mask) {
                if (r->model) {
                    int* ref;
                    if (r->unk_04) ref = Model__LoadFromDirectory((void*)"Replace\\", (int)r->model, 0, 0);
                    else ref = Model__LoadFromDirectory((void*)"Weapons\\", (int)r->model, 0, 0);
                    r->params.modelId = *ref;
                } else {
                    r->params.modelId = (int)r->model;
                }
                WeaponDef* def = 0;
                switch (r->kind) {
                case kWeaponMelee:
                    def = new MeleeWeaponDef;
                    break;
                case kWeaponProjectile:
                    def = new ProjectileWeaponDef;
                    break;
                }
                if (!def) return 0;
                def->Init(&r->params);
                if (!Register(self, def)) return 0;
            }
        }
        Sort(self->defs, WeaponRegistry__CompareTypes);
    }
    return 1;
}

// The definition of a type, 0 if the level has none. The array is sorted.
extern "C" WeaponDef* WeaponRegistry__Find(WeaponRegistry* self, U32 type)
{
    int lo = 0;
    int hi = self->defs->count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        WeaponDef* def = self->defs->At(mid);
        if (type < (U32)def->type) {
            hi = mid - 1;
        } else {
            if (type <= (U32)def->type) return def;
            lo = mid + 1;
        }
    }
    return 0;
}

// Makes a weapon of a type, 0 if the level has no definition for it.
extern "C" Weapon* WeaponRegistry__CreateWeapon(WeaponRegistry* self, int type)
{
    WeaponDef* def = WeaponRegistry__Find(self, type);
    Weapon* weapon;
    if (def) weapon = def->Create();
    else weapon = 0;
    return weapon;
}

// Deletes the weapon in a slot and empties the slot.
extern "C" void WeaponRegistry__DestroyWeapon(WeaponRegistry* self, GP(Weapon)* slot)
{
    if (*slot) {
        WeaponDef__DestroyWeapon((*slot)->def, *slot);
        *slot = 0;
    }
}

// Order of the definitions, for qsort.
extern "C" int WeaponRegistry__CompareTypes(const void* a, const void* b)
{
    return (*(WeaponDef* const*)a)->type - (*(WeaponDef* const*)b)->type;
}
