// CZipline: a cable to slide along, which can also be plucked like the string of a guitar.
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

S8 kZiplineChords[4][6] = { { 0, 3, 2, 0, 0, 0 }, { 0, 0, 2, 0, 3, 0 }, { 1, 0, 3, 2, 1, 3 }, { 0, 2, 0, 0, 0, 0 } };     // guitar chords: pitch of each string
GP(char) kZiplineStringSounds[6] = { "guitar_6thE", "guitar_5thA", "guitar_4thD", "guitar_3rdG", "guitar_2ndB", "guitar_1stE" };
// Values of the setting zipline_pitch.
GP(char) kZiplinePitchNames[] = {
    "Random", "Chord 1 string 1", "Chord 1 string 2", "Chord 1 string 3", "Chord 1 string 4", "Chord 1 string 5", "Chord 1 string 6", ""
};
S32 gZiplineChord = 0;
S32 gUnusedZiplineNumber = 0;                   // nothing uses it

static inline int NumPlayers(const CWorld* world) { return world->setup->numPlayers; }

CZipline::CZipline() : CSimple(*kClass_Zipline) {}

// A setting that is missing leaves the default.
#define READ_SETTING(name, key, statement) \
    { \
        float value = Attr__ReadFloat(&gAttrReader, name, key); \
        if (value != kNoSetting) statement; \
    }

// Reads the settings of the section zipline_info and hangs the rope between the object and the named point or instance.
int CZipline::Setup()
{
    if (!CSimple::Setup()) return 0;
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
        PropertyStream__OnRead(&gAttrReader);
        AttribReader_BeginSection(&gAttrReader, "zipline_info");
        READ_SETTING("zipline_max_sag", "max_sag", chain.SetMaxSag(value))
        READ_SETTING("zipline_max_sag_start", "max_sag_start", chain.SetMaxSagStart(value))
        READ_SETTING("zipline_max_sag_end", "max_sag_end", chain.SetMaxSagEnd(value))
        READ_SETTING("zipline_tautness", "tautness", chain.SetTautness(value))
        READ_SETTING("zipline_damping", "damping", chain.SetDamping(value))
        READ_SETTING("zipline_obb_width", "obb_width", chain.SetObbWidth(value * 0.5f))
        READ_SETTING("zipline_transfer_point", "transfer_point", chain.SetTransferPoint(value * 0.01f))
        // Finds the string in the table, but never stores its number.
        char* pitchName = Attr__ReadString(&gAttrReader, "zipline_pitch", "pitch");
        if (pitchName) {
            int i = 0;
            while (kZiplinePitchNames[i][0] && strcmp(pitchName, kZiplinePitchNames[i])) i++;
            if (i == 0) pitch = -1;
        }
    }
    Vec3f to;
    to.Set(kNoSetting, kNoSetting, kNoSetting);
    if (hasAttributes) {
        PropertyStream__OnRead(&gAttrReader);
        AttribReader_BeginSection(&gAttrReader, "zipline_info");
        char* attachType = Attr__ReadString(&gAttrReader, "zipline_attach_type", "attach_type");
        char* attachName = Attr__ReadString(&gAttrReader, "zipline_attach_name", "attach_name");
        if (attachType && *attachType && attachName && *attachName) {
            if (strcasecmp(attachType, "point") == 0) {
                Vec3f* point = &NamedPoint__FindByName(&gDataPath, attachName, 0)->pos;
                if (point) to = *point;
            } else if (strcasecmp(attachType, "instance") == 0) {
                Instance* instance = LoadContext__FindInstanceByName(&gDataPath, attachName, 0, 0);
                if (instance) to = instance->mtx.Pos();
            }
        }
    }
    ZiplineChain__Hang(&chain, &pos, &to);
    BoneChain__PoseBones(&chain);
    Skeleton__UpdateTransforms(ts->skeleton);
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
    return LenSq(nearest - self->chain.line.b) >= 1.0f;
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
        Segment* rope = &self->chain.line;
        Vec3f middle = (rope->a + rope->b) * 0.5f;
        Sound__Play3DAtPosWithVolumePitch(kZiplineStringSounds[self->pitch], &middle, 1.0f,
            (float)kZiplineChords[gZiplineChord][self->pitch], 0);
    }
}
}

// Runs the AI script and offers the rope to every avatar whose box touches it.
void CZipline::PreUpdate()
{
    if (ts->threads[TS_THREAD_AI]) ts_Advance(ts, TS_THREAD_AI, (U16)(gTime.dt * (float)kScriptTicksPerSecond));
    if (ts->flags & kInstanceHidden) return;
    for (int i = 0; i < NumPlayers(gWorld); i++) {
        CAvatar* avatar = gWorld->GetPlayer(i);
        if (avatar && avatar->mode != AVATAR_MODE_ZIPLINE) {
            AvatarModeZipline* mode = (AvatarModeZipline*)(AvatarMode*)avatar->modes[AVATAR_MODE_ZIPLINE];
            // The rope that the avatar let go of a moment ago.
            if (this == mode->lastZipline && mode->regrabDelay != 0.0f) return;
            int hit = 0;
            ObbShape* obb = (ObbShape*)GetBox();
            ObbObbPair pair(0, obb, (ObbShape*)avatar->GetBox());
            hit = pair.Test();
            if (hit) AvatarModeZipline__Grab(mode, this);
        }
    }
}

// The rope is only simulated while something hangs on it or it still swings.
void CZipline::BeginStep(F32 dt)
{
    ZiplineChain* rope = &chain;
    if (rope->loaded) ZiplineChain__BeginStep(rope);
}

void CZipline::Move(F32 dt)
{
    ZiplineChain* rope = &chain;
    if (rope->loaded) ZiplineChain__Step(rope, dt);
}

void CZipline::EndStep(F32 dt)
{
    ZiplineChain* rope = &chain;
    if (rope->loaded) ZiplineChain__UpdateLinks(rope);
}

void CZipline::PostUpdate()
{
    if (chain.loaded) {
        CSimple::PostUpdate();
        Skeleton__UpdateTransforms(ts->skeleton);
        CZipline__UpdateBox(this);
    }
}

// A missile that touches the rope or a blast that reaches it plucks it. With the first string, any blast also changes to
// the next chord; Setup never gives a rope that string.
void CZipline::HandleEvent(int id, void* data, CActor* sender)
{
    switch (id) {
    case EVENT_TO_ACTORS | kEventTouched:
        if (IsType(sender, kClass_Missile)) CZipline__Pluck(this, &sender->pos);
        break;
    case EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_TO_AVATARS | EVENT_BLAST: {
        BlastEvent* blast = (BlastEvent*)data;
        const Segment& rope = chain.line;
        if (rope.DistSq(blast->pos) < blast->radius * blast->radius) CZipline__Pluck(this, &blast->pos);
        if (pitch == 0) {
            gZiplineChord++;
            if (gZiplineChord > 3) gZiplineChord = 0;
        }
        break;
    }
    }
}
