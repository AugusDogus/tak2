// CZipline: a cable to slide along, which can also be plucked like the string of a guitar.
#define OWNS_800AC0BC
#include "game/functions.h"
#include "game/avatar.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/script.h"
#include "game/world.h"

// Event number: the sender touched the receiver (CSimple__SendTouchEvents).
enum { kEventTouched = 0x027 };

extern "C" {
extern char gAttrReader[];              // reader of the level settings
extern char lbl_80344EA0[];             // vtable of PooledObject
extern char lbl_803736A8[];             // vtable of ObbObbPair
extern S8 lbl_803A1360[4][6];           // guitar chords: pitch of each string
extern GP(char) lbl_803A1378[6];        // sounds of the strings, "guitar_6thE" to "guitar_1stE"
extern GP(char) lbl_803A1390[];         // values of the setting zipline_pitch: "Random", then the strings; ends with ""

void AdvanceScript(ts_Actor* ts, int thread, U16 ticks) asm("ts_Advance");

int ZiplineChain__Init(ZiplineChain* self, Instance* model, const char* name, const Mtx44* world);
void ZiplineChain__Hang(ZiplineChain* self, const Vec3f* from, const Vec3f* to);
void ZiplineChain__AttachLoad(ZiplineChain* self, const Vec3f* point, float mass);
void ZiplineChain__MoveLoad(ZiplineChain* self, float distance);
void ZiplineChain__Pull(ZiplineChain* self, const Vec3f* from);
void ZiplineChain__ReleaseLoad(ZiplineChain* self);
Vec3f* ZiplineChain__GetLoadPoint(ZiplineChain* self);
Vec3f* ZiplineChain__ClosestPoint(ZiplineChain* self, const Vec3f* point);
void ZiplineChain__BeginStep(ZiplineChain* self);
void ZiplineChain__Step(ZiplineChain* self, float dt);

void CZipline__UpdateBox(CZipline* self);
void CZipline__Pluck(CZipline* self, const Vec3f* from);
void CZipline__Release(CZipline* self);
}

// Value of a setting that is missing, and coordinate of a missing end.
#define kNotSet 3.39e38f

// ObbObbPair with an inline destructor, for a test on the stack.
struct LocalPooled {
    GP(void) pool;
    S32 links[3];
    GP(char) vtable;
    LocalPooled(void* p) { vtable = lbl_80344EA0; pool = p; }
    ~LocalPooled() { vtable = lbl_80344EA0; }
};
struct LocalPair : LocalPooled {
    S32 kind;
    GP(ObbShape) a;
    GP(ObbShape) b;
    LocalPair(void* p, int k, ObbShape* x, ObbShape* y) : LocalPooled(p) { kind = k; vtable = lbl_803736A8; a = x; b = y; }
};
struct LocalObbPair : LocalPair {
    U32 done;
    char results[0x154];
    Vec3f points[48];
    char result[0x28];
    LocalObbPair(ObbShape* x, ObbShape* y) : LocalPair(0, kPairObbObb, x, y) { done = 0; }
};
SIZE_CHECK(LocalObbPair, 0x3E0);

static inline int NumPlayers(const CWorld* world) { return world->setup->numPlayers; }

CZipline::CZipline() : CSimple(*kClass_Zipline) {}

// A setting that is missing leaves the default.
#define READ_SETTING(name, key, setter) \
    { \
        float value = Attr__ReadFloat(gAttrReader, name, key); \
        if (value != kNotSet) setter(value); \
    }

// Reads the settings of the section zipline_info and hangs the rope between the object and the named point or instance.
int CZipline::Simple_v45()
{
    if (!CSimple::Simple_v45()) return 0;
    category |= kLayer02000000.Plus(kLayer00000004);
    category |= kLayer00200000;
    if (!envActiveLocked) {
        envActive = 1;
        CSimple__UpdateCollisionMask(this);
    }
    vel.Set(0.0f, 0.0f, 0.0f);
    angVel.Set(0.0f, 0.0f, 0.0f);
    pitch = -1;
    ZiplineChain__Init(&chain, ts, "Rope", 0);
    if (hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "zipline_info");
        READ_SETTING("zipline_max_sag", "max_sag", chain.SetMaxSag)
        READ_SETTING("zipline_max_sag_start", "max_sag_start", chain.SetMaxSagStart)
        READ_SETTING("zipline_max_sag_end", "max_sag_end", chain.SetMaxSagEnd)
        READ_SETTING("zipline_tautness", "tautness", chain.SetTautness)
        READ_SETTING("zipline_damping", "damping", chain.SetDamping)
        READ_SETTING("zipline_obb_width", "obb_width", chain.SetObbWidth)
        READ_SETTING("zipline_transfer_point", "transfer_point", chain.SetTransferPoint)
        // Finds the string in the table, but never stores its number.
        char* pitchName = Attr__ReadString(gAttrReader, "zipline_pitch", "pitch");
        if (pitchName) {
            int i = 0;
            while (lbl_803A1390[i][0] && strcmp(pitchName, lbl_803A1390[i])) i++;
            if (i == 0) pitch = -1;
        }
    }
    Vec3f to;
    to.Set(kNotSet, kNotSet, kNotSet);
    if (hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "zipline_info");
        char* attachType = Attr__ReadString(gAttrReader, "zipline_attach_type", "attach_type");
        char* attachName = Attr__ReadString(gAttrReader, "zipline_attach_name", "attach_name");
        if (attachType && *attachType && attachName && *attachName) {
            if (strcasecmp(attachType, "point") == 0) {
                Vec3f* point = NamedPoint__FindByName((char*)&gDataPath, attachName, 0);
                if (point) to = *point;
            } else if (strcasecmp(attachType, "instance") == 0) {
                Instance* instance = (Instance*)LoadContext__FindInstanceByName((char*)&gDataPath, attachName, 0, 0);
                if (instance) to = instance->mtx.Pos();
            }
        }
    }
    ZiplineChain__Hang(&chain, &pos, &to);
    BoneChain__PoseBones(&chain);
    Bone__UpdateTransform(ts->skeleton);
    level = Abs(chain.Start().y - chain.End().y) < 0.1f;
    rot.SetIdentity();

    // The box of the actor lies along the rope.
    ObbShape* obb = &box;
    obb->rot = &boxRotation;
    obb->pos = &obbCenter;
    boxRotation.SetRotX(Atan2(chain.End().y - chain.Start().y, -LenXZ(chain.End() - chain.Start())));
    boxRotation.RotateY(chain.Yaw());
    obbCenter = (chain.End() + chain.Start()) * 0.5f;
    Vec3f& lo = box.box.lo;
    Vec3f& hi = box.box.hi;
    hi.z = (chain.End() - chain.Start()).Length() * 0.5f;
    hi.x = chain.ObbWidth();
    hi.y = chain.ObbWidth();
    lo = -hi;
    obb->radius = hi.Length();

    // Bounds of the model, with room for the sag.
    ts->center = (chain.End() + chain.Start()) * 0.5f;
    ts->radius = (chain.End() - chain.Start()).Length() * 0.5f;
    ts->box.lo.Set(Min(chain.Start().x, chain.End().x) - chain.MaxSag(), Min(chain.Start().y, chain.End().y) - chain.MaxSag(),
        Min(chain.Start().z, chain.End().z) - chain.MaxSag());
    ts->box.hi.Set(Max(chain.Start().x, chain.End().x) + chain.MaxSag(), Max(chain.Start().y, chain.End().y) + chain.MaxSag(),
        Max(chain.Start().z, chain.End().z) + chain.MaxSag());
    CSimple__SetSurfaceTypeByName(this, "rope", 0);
    CProtagonist__DisableCollision(this);
    return 1;
}

extern "C" {
// Makes the box as thick as the rope sags.
void CZipline__UpdateBox(CZipline* self)
{
    ZiplineChain* chain = &self->chain;
    ObbShape* obb = &self->box;
    Vec3f& lo = obb->box.lo;
    Vec3f& hi = obb->box.hi;
    float r = Max(chain->obbWidth, Abs(chain->sag));
    hi.x = r;
    hi.y = r;
    lo = -hi;
    obb->radius = hi.Length();
}

// Can the rope be grabbed from a point: is it within reach, and at least 1 away from the end of the rope?
int CZipline__CanGrab(CZipline* self, const Vec3f* point, float reach)
{
    Vec3f nearest = *ZiplineChain__ClosestPoint(&self->chain, point);
    if (LenSq(nearest - *point) > reach * reach) return 0;
    return LenSq(nearest - self->chain.end) >= 1.0f;
}

// Hangs a load on the rope near a point, returns its place.
Vec3f* CZipline__AttachLoad(CZipline* self, const Vec3f* point, float mass)
{
    ZiplineChain* chain = &self->chain;
    ZiplineChain__AttachLoad(chain, point, mass);
    return ZiplineChain__GetLoadPoint(chain);
}

// Moves the load along the rope, returns its place.
Vec3f* CZipline__MoveLoad(CZipline* self, float distance)
{
    ZiplineChain* chain = &self->chain;
    ZiplineChain__MoveLoad(chain, distance);
    return ZiplineChain__GetLoadPoint(chain);
}

// Plucks the rope when nobody hangs on it.
void CZipline__Pluck(CZipline* self, const Vec3f* from)
{
    ZiplineChain* chain = &self->chain;
    if (chain->loadMass == 0.0f) {
        ZiplineChain__Pull(chain, from);
        CZipline__Release(self);
    }
}

// Lets the rope swing freely and plays its string of the current chord.
void CZipline__Release(CZipline* self)
{
    ZiplineChain__ReleaseLoad(&self->chain);
    if (self->pitch != -1) {
        Segment* rope = (Segment*)&self->chain.start;
        Vec3f middle = (rope->a + rope->b) * 0.5f;
        Sound__Play3DWithSourceAndVolumePitch(lbl_803A1378[self->pitch], &middle, 1.0f,
            (float)lbl_803A1360[lbl_804050A0][self->pitch], 0);
    }
}
}

// Runs the AI script and offers the rope to every avatar whose box touches it.
void CZipline::Actor_v14()
{
    if (ts->threads[TS_THREAD_AI]) AdvanceScript(ts, TS_THREAD_AI, (U16)(gTime.dt * (float)kScriptTicksPerSecond));
    if (ts->flags & kInstanceHidden) return;
    for (int i = 0; i < NumPlayers(gWorld); i++) {
        CAvatar* avatar = gWorld->GetPlayer(i);
        if (avatar && avatar->mode != AVATAR_MODE_ZIPLINE) {
            AvatarModeZipline* mode = (AvatarModeZipline*)(AvatarMode*)avatar->modes[AVATAR_MODE_ZIPLINE];
            // The rope that the avatar let go of a moment ago.
            if (this == mode->next && mode->distance != 0.0f) return;
            int hit = 0;
            ObbShape* obb = (ObbShape*)ActorInterface_v14();
            LocalObbPair pair(obb, (ObbShape*)avatar->ActorInterface_v14());
            hit = ObbObbPair__Test(&pair);
            if (hit) AvatarModeZipline__Grab(mode, this);
        }
    }
}

// The rope is only simulated while something hangs on it or it still swings.
void CZipline::Protagonist_v25(F32 dt)
{
    ZiplineChain* rope = &chain;
    if (rope->loaded) ZiplineChain__BeginStep(rope);
}

void CZipline::Protagonist_v26(F32 dt)
{
    ZiplineChain* rope = &chain;
    if (rope->loaded) ZiplineChain__Step(rope, dt);
}

void CZipline::Protagonist_v27(F32 dt)
{
    ZiplineChain* rope = &chain;
    if (rope->loaded) ZiplineChain__UpdateLinks(rope);
}

void CZipline::Actor_v16()
{
    if (chain.loaded) {
        CSimple::Actor_v16();
        Bone__UpdateTransform(ts->skeleton);
        CZipline__UpdateBox(this);
    }
}

// A missile that touches the rope or a blast that reaches it plucks it. With the first string, any blast also changes to
// the next chord; Simple_v45 never gives a rope that string.
void CZipline::HandleEvent(int id, void* data, CActor* sender)
{
    switch (id) {
    case EVENT_TO_ACTORS | kEventTouched:
        if (IsType(sender, kClass_Missile)) CZipline__Pluck(this, &sender->pos);
        break;
    case EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_TO_AVATARS | EVENT_BLAST: {
        BlastEvent* blast = (BlastEvent*)data;
        const Segment& rope = *(const Segment*)&chain.start;
        if (rope.DistSq(blast->pos) < blast->radius * blast->radius) CZipline__Pluck(this, &blast->pos);
        if (pitch == 0) {
            lbl_804050A0++;
            if (lbl_804050A0 > 3) lbl_804050A0 = 0;
        }
        break;
    }
    }
}
