// CTrampoline: a platform on a spring that throws its riders. The spring is computed in closed form: while jumpScale is
// set it swings up towards a steady speed, otherwise the swing dies down.
#include "game/functions.h"
#include "game/collision.h"
#include "game/devices.h"
#include "game/files.h"
#include "game/model.h"
#include "game/script.h"
#include "game/surface_types.h"
#include "game/tuning.h"
#include "game/variables.h"
#include "math/color.h"
#include "game/inline/helpers.h"
#include "game/inline/trampoline_vars.h"

enum { kEventTrampolineSpeed = EVENT_TO_ACTORS | 0x13A };   // data: vertical speed as an integer

static const int kMaxTrampolineRiders = 3;

extern "C" {

Instance* FindInstance(LoadContext* files, const char* name, const char* kind, int searchActors) asm("LoadContext__FindInstanceByName");
}

CTrampoline::CTrampoline() : CSimple(*kClass_Trampoline) {}

// The tuning table with this name; it is created and loaded if there is none yet.
static inline TrampolineVars* FindTuning(TuningTableList* tables, const char* name, const char* extension)
{
    TrampolineVars* table = (TrampolineVars*)TuningTable__FindByName(tables, name, sizeof(TrampolineTuning));
    if (!table) {
        table = new TrampolineVars;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(tables, table);
    }
    return table;
}
static inline TrampolineTargetVars* FindTarget(TuningTableList* tables, const char* name, const char* extension)
{
    TrampolineTargetVars* table = (TrampolineTargetVars*)TuningTable__FindByName(tables, name, sizeof(TrampolineTarget));
    if (!table) {
        table = new TrampolineTargetVars;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(tables, table);
    }
    return table;
}

// a times the transpose of b. Mtx33::MulT gives other code here: it does not keep the elements of a row in locals.
static inline Mat33 MulTransposed(const Mtx33& a, const Mtx33& b)
{
    Mat33 t;
    {
        float x = a.m[0], y = a.m[1], z = a.m[2];
        t.m[0] = x * b.m[0] + y * b.m[1] + z * b.m[2];
        t.m[1] = x * b.m[3] + y * b.m[4] + z * b.m[5];
        t.m[2] = x * b.m[6] + y * b.m[7] + z * b.m[8];
    }
    {
        float x = a.m[3], y = a.m[4], z = a.m[5];
        t.m[3] = x * b.m[0] + y * b.m[1] + z * b.m[2];
        t.m[4] = x * b.m[3] + y * b.m[4] + z * b.m[5];
        t.m[5] = x * b.m[6] + y * b.m[7] + z * b.m[8];
    }
    {
        float x = a.m[6], y = a.m[7], z = a.m[8];
        t.m[6] = x * b.m[0] + y * b.m[1] + z * b.m[2];
        t.m[7] = x * b.m[3] + y * b.m[4] + z * b.m[5];
        t.m[8] = x * b.m[6] + y * b.m[7] + z * b.m[8];
    }
    return t;
}

static inline bool IsMissing(float value) { return value == kNoSetting; }
// Reads a setting that has two names; a missing one leaves the old value.
#define READ_SETTING(key, oldKey, assignment) \
    { \
        float value = Attr__ReadFloat(gAttrReader, key, oldKey); \
        if (!IsMissing(value)) assignment; \
    }

static inline const Mtx33& Axes(const ObbShape& shape) { return *shape.rot; }
static inline void UpdateRadius(ObbShape& shape) { shape.radius = shape.box.hi.Length(); }

// Reads the settings of the section trampoline_info. The tuning and the target come from tables that can be changed in
// the running game, or from the section itself. A box with a half size below 0.1 is made thicker against the axis, so
// that its top stays in place.
int CTrampoline::Setup()
{
    movingPlatform = 0;
    if (!CSimple::Setup()) return 0;
    chainLayers = kLayerAll;
    ZeroVec(vel);
    ZeroVec(angVel);
    surfaceType = CSurfaceTable__FindType(gSurfaces, "trampoline", -1);
    pushHint = kHintJuggernaut | kHint4;
    includeMask = kLayer01000000.Plus(kLayerQueries);
    ZeroVec(anchor);
    frame.SetIdentity();
    for (int i = 0; i < kMaxTrampolineRiders; i++) {
        lastRiders.rider[i].actor = 0;
        riders.rider[i].actor = 0;
    }
    ProtagonistOff(0);
    PropertyStream__OnRead(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "trampoline_info");
    char* moving = Attr__ReadString(gAttrReader, "trampoline_moving_platform", "moving_platform");
    int movable = 0;
    if (moving) movable = strcmp(moving, "True") == 0;
    movingPlatform = movable;
    axis.x = Attr__ReadFloat(gAttrReader, "trampoline_x_axis", "x_axis");
    SetY(axis, Attr__ReadFloat(gAttrReader, "trampoline_y_axis", "y_axis"));
    SetZ(axis, Attr__ReadFloat(gAttrReader, "trampoline_z_axis", "z_axis"));
    if (axis.x == kNoSetting || Y(axis) == kNoSetting || Z(axis) == kNoSetting) axis.Set(0.0f, 1.0f, 0.0f);
    axis = rot * axis;

    int done = 0;
    char* text = Attr__ReadString(gAttrReader, "trampoline_tune_in_game", "tune_in_game");
    if (text && strcmp(text, "True") == 0) {
        char* table = Attr__ReadString(gAttrReader, "trampoline_context", "context");
        if (table) {
            tuning = &FindTuning(gTuning, table, "var")->values;
            done = 1;
        }
    }
    if (!done) {
        tuning = &FindTuning(gTuning, 0, 0)->values;
        READ_SETTING("trampoline_empty_mass", "empty_mass", tuning->EmptyMass = value)
        READ_SETTING("trampoline_default_rider_mass", "default_rider_mass", tuning->DefaultRiderMass = value)
        READ_SETTING("trampoline_rest_position", "rest_position", tuning->RestPosition = value)
        READ_SETTING("trampoline_frequency", "frequency", tuning->angularFrequency = value * kTwoPI)
        READ_SETTING("trampoline_decay_time_constant", "decay_time_constant", tuning->decayRate = 1.0f / value)
        READ_SETTING("trampoline_grow_time_constant", "grow_time_constant", tuning->growRate = 1.0f / value)
        READ_SETTING("trampoline_asymptote_speed", "asymptote_speed", tuning->AsymptoteSpeed = value)
        READ_SETTING("trampoline_max_speed", "max_speed", tuning->MaxSpeed = value)
    }

    done = 0;
    char* targetKind = Attr__ReadString(gAttrReader, "tramp_target", "tramp_target");
    if (targetKind && strcmp(targetKind, "target_tune_in_game") == 0) {
        char* table = Attr__ReadString(gAttrReader, "target_context", "target_context");
        if (table) {
            target = &FindTarget(gTuning, table, "var")->values;
            done = 1;
        }
    }
    if (!done) {
        target = &FindTarget(gTuning, 0, 0)->values;
        target->HasTarget = 0;
        if (targetKind && strcmp(targetKind, "Named") == 0) {
            char* type = Attr__ReadString(gAttrReader, "tramp_target_type", "tramp_target_type");
            char* targetName = Attr__ReadString(gAttrReader, "tramp_target_name", "tramp_target_name");
            if (type && *type && targetName && *targetName) {
                if (strcasecmp(type, "point") == 0) {
                    Vec3f* point = &NamedPoint__FindByName(&gDataPath, targetName, 0)->pos;
                    if (point) {
                        target->Target = *point;
                        target->HasTarget = 1;
                    }
                } else if (strcasecmp(type, "instance") == 0) {
                    Instance* instance = FindInstance(&gDataPath, targetName, 0, 0);
                    if (instance) {
                        target->Target = instance->mtx.Pos();
                        target->HasTarget = 1;
                    }
                }
                READ_SETTING("target_height", "target_height", target->MinHeight = value)
                READ_SETTING("target_xzVel", "target_xzVel", target->MaxSpeed = value)
                READ_SETTING("target_miss", "target_miss", target->MaxMiss = value)
            }
        }
    }

    text = Attr__ReadString(gAttrReader, "trampoline_diffuse_color", "diffuse_color");
    if (text && strcmp(text, "True") == 0) {
        Color color;
        color.r = Attr__ReadInt(gAttrReader, "trampoline_diffuse_red", "diffuse_red");
        color.g = Attr__ReadInt(gAttrReader, "trampoline_diffuse_green", "diffuse_green");
        color.b = Attr__ReadInt(gAttrReader, "trampoline_diffuse_blue", "diffuse_blue");
        color.a = Attr__ReadInt(gAttrReader, "trampoline_diffuse_alpha", "diffuse_alpha");
        if (secondaryModels) SecondaryModelSet__SetColor((SecondaryModelSet*)secondaryModels, color.Word());
    }

    extension = 0.0f;
    extensionSpeed = 0.0f;
    jumpScale = 0.0f;
    impactSpeed = 0.0f;
    worldAnchor = pos;
    worldFrame.Assign(rot);
    ZeroVec(worldVelocity);
    ridersChanged = 0;

    Mat33 toBox = MulTransposed(rot, Axes(box));
    Vec3f boxAxis = axis * toBox;
    Vec3f shift(0.0f, 0.0f, 0.0f);
    Aabb& bounds = box.box;
    if (box.box.hi.x < 0.1f) {
        shift.x = !(boxAxis.x < 0.0f) ? box.box.hi.x - 0.1f : 0.1f - box.box.hi.x;
        bounds.hi.x = 0.1f;
    }
    if (Y(bounds.hi) < 0.1f) {
        shift.y = !(Y(boxAxis) < 0.0f) ? Y(bounds.hi) - 0.1f : 0.1f - Y(bounds.hi);
        SetY(bounds.hi, 0.1f);
    }
    if (Z(bounds.hi) < 0.1f) {
        shift.z = !(Z(boxAxis) < 0.0f) ? Z(bounds.hi) - 0.1f : 0.1f - Z(bounds.hi);
        SetZ(bounds.hi, 0.1f);
    }
    obbCenterLocal += toBox * shift;
    bounds.lo = -bounds.hi;
    UpdateRadius(box);
    CTrampoline__UpdateMass(this);
    return 1;
}

void CTrampoline::ProtagonistOn(CActor* who) { ProtagonistOnWithMass(who, tuning->DefaultRiderMass); }

// Somebody lands: the platform and the lander get a common speed along the axis. While the group of actors looks for the
// time of a contact (stepping), the new mass has to wait for the end of the step.
void CTrampoline::ProtagonistOnWithMass(CActor* who, F32 riderMass)
{
    if (!who) return;
    int slot = -1;
    for (int i = 0; i < kMaxTrampolineRiders; i++) {
        if (who == riders.rider[i].actor) return;
        if (!riders.rider[i].actor) slot = i;
    }
    Vec3f worldAxis = axis * rot;
    float ownSpeed = Dot(worldVelocity, worldAxis);
    float riderSpeed = Dot(Velocity(who), worldAxis);
    float change = (mass * ownSpeed + riderMass * riderSpeed) / (riderMass + mass) - ownSpeed;
    worldVelocity += worldAxis * change;
    Vec3f arm = anchor + axis * extension;
    Vec3f springVel = rot * (worldVelocity - vel) - Cross(angVel, arm);
    extensionSpeed = Dot(springVel, axis);
    if (slot >= 0) {
        riders.rider[slot].actor = who;
        riders.rider[slot].mass = riderMass;
    }
    if (stepping) ridersChanged = 1;
    else CTrampoline__CommitRiders(this);
}

void CTrampoline::ProtagonistOff(CActor* who)
{
    if (!who) return;
    for (int i = 0; i < kMaxTrampolineRiders; i++)
        if (who == riders.rider[i].actor) {
            riders.rider[i].actor = 0;
            if (stepping) ridersChanged = 1;
            else CTrampoline__CommitRiders(this);
            return;
        }
}

// Adds up the mass of the platform and its riders.
extern "C" void CTrampoline__UpdateMass(CTrampoline* self)
{
    self->empty = 1;
    self->mass = self->tuning->EmptyMass;
    for (int i = 0; i < kMaxTrampolineRiders; i++)
        if (self->lastRiders.rider[i].actor) {
            float riderMass = self->lastRiders.rider[i].mass;
            self->empty = 0;
            self->mass = self->mass + riderMass;
        }
}

// Takes over a change of the riders. An empty platform stops at once.
extern "C" void CTrampoline__CommitRiders(CTrampoline* self)
{
    self->lastRiders = self->riders;
    CTrampoline__UpdateMass(self);
    if (self->empty) {
        self->extension = 0.0f;
        self->extensionSpeed = 0.0f;
        self->impactSpeed = 0.0f;
        Vec3f arm = self->anchor + self->axis * self->extension;
        self->worldAnchor = arm * self->rot + self->pos;
        self->worldFrame.Assign(self->frame * self->rot);
        self->worldVelocity = (Cross(self->angVel, arm) + self->axis * self->extensionSpeed) * self->rot + self->vel;
        self->obbCenter = self->obbCenterLocal * self->worldFrame + self->worldAnchor;
        self->chainLayers = kLayerAll;
    } else {
        self->chainLayers = kLayer00000004;
    }
}

// The terms of the driven swing from its amplitude (a speed) and the terms u, h and w of BeginStep: the part of
// the amplitude that dies out, as a length, and the sine and cosine of the phase.
extern "C" void CTrampoline__SolveDrivenSwing(CTrampoline* self, F32* decaying, F32* sine, F32* cosine, float amplitude, float u, float h, float w)
{
    *decaying = (amplitude - self->asymptoteSpeed) / self->tuning->angularFrequency;
    if (IsZero(amplitude, u)) {
        *sine = 0.0f;
        *cosine = 1.0f;
    } else {
        *sine = u / amplitude;
        *cosine = w - h * amplitude;
        float square = amplitude * amplitude;
        if (IsZero(square, *cosine)) {
            *sine = 0.0f;
            *cosine = 1.0f;
        } else
            *cosine /= square;
    }
}

// Start of a step: chooses the kind of swing. Below the speed limit the swing is driven, and its amplitude is the
// largest root of a^4 - (u^2 + h^2) a^2 + 2 w h a - w^2, which says that the sine and cosine of the phase fit together.
void CTrampoline::BeginStep(F32 dt)
{
    float scale = jumpScale, x = extension, speed = extensionSpeed;
    startExtension = x;
    startExtensionSpeed = speed;
    if (Abs(scale) < 1e-7f) {
        mode = kTrampolineDamped;
        speedLimitSq = 0.0f;
        return;
    }
    float limit = scale * tuning->MaxSpeed;
    speedLimitSq = limit * limit;
    float stretch = x - tuning->RestPosition;
    float u = tuning->angularFrequency * stretch;
    float uSq = u * u;
    float energy = speed * speed + uSq;
    if (Abs(energy - speedLimitSq) < 1e-7f) {
        mode = kTrampolineFree;
        return;
    }
    if (energy > speedLimitSq) {
        mode = kTrampolineDamped;
        return;
    }
    mode = kTrampolineDriven;
    asymptoteSpeed = scale * tuning->AsymptoteSpeed;
    float growth = tuning->growRate * stretch;
    F32 coefficients[5];
    F32 roots[4];
    F32 work[10];
    float h = speed + growth;
    float w = growth * asymptoteSpeed;
    coefficients[4] = 1.0f;
    coefficients[3] = 0.0f;
    coefficients[2] = -uSq - h * h;
    coefficients[1] = 2.0f * w * h;
    coefficients[0] = -w * w;
    int count = MathUtil__SolvePolynomial(4, coefficients, roots, work, 0.0f, 0.0f, 100, 0.005f, 0.005f);
    if (count == 0) {
        roots[0] = 0.0f;
        count = 1;
    }
    float amplitude = roots[0];
    for (int i = 1; i < count; i++)
        if (roots[i] > amplitude) amplitude = roots[i];
    CTrampoline__SolveDrivenSwing(this, &decayingPart, &sinePart, &cosinePart, amplitude, u, h, w);
}

// Moves the spring from the start of the step by dt. After a change of the riders the group repeats the step, with the
// riders it had at the start. The stop at extension 0 holds the platform, the speed that it
// arrived with is kept for the riders.
void CTrampoline::Move(F32 dt)
{
    if (ridersChanged) {
        ridersChanged = 0;
        riders = lastRiders;
    }
    if (empty) {
        extension = 0.0f;
        extensionSpeed = 0.0f;
    } else {
        float angle = tuning->angularFrequency * dt;
        float s = sinf(angle);
        float c = cosf(angle);
        switch (mode) {
        case kTrampolineDriven: {
            float decay = expf(-tuning->growRate * dt);
            float part = decayingPart * decay;
            extension = (part + asymptoteSpeed / tuning->angularFrequency) * (sinePart * c - cosinePart * s)
                      + tuning->RestPosition;
            extensionSpeed = (-asymptoteSpeed * cosinePart
                              - (tuning->growRate * sinePart + tuning->angularFrequency * cosinePart) * part) * c
                           - (asymptoteSpeed * sinePart
                              - (tuning->growRate * cosinePart - tuning->angularFrequency * sinePart) * part) * s;
            float stretch = extension - tuning->RestPosition;
            float springSq = tuning->angularFrequency * stretch;
            springSq = springSq * springSq;
            // Not faster than the limit.
            if (extensionSpeed * extensionSpeed + springSq > speedLimitSq) {
                if (!(springSq > speedLimitSq)) {
                    if (!(extensionSpeed < 0.0f)) extensionSpeed = sqrtf(speedLimitSq - springSq);
                    else extensionSpeed = -sqrtf(speedLimitSq - springSq);
                } else {
                    extensionSpeed = 0.0f;
                    extension = sqrtf(speedLimitSq) / tuning->angularFrequency;
                    if (!(stretch < 0.0f)) extension = extension + tuning->RestPosition;
                    else extension = tuning->RestPosition - extension;
                }
            }
            break;
        }
        case kTrampolineFree: {
            float stretch = startExtension - tuning->RestPosition;
            extension = stretch * c + startExtensionSpeed * s / tuning->angularFrequency + tuning->RestPosition;
            extensionSpeed = startExtensionSpeed * c - tuning->angularFrequency * stretch * s;
            break;
        }
        case kTrampolineDamped:
        default: {
            float start = startExtension - tuning->RestPosition;
            float decay = expf(-tuning->decayRate * dt);
            extension = decay * (start * c + (tuning->decayRate * start + startExtensionSpeed) * s / tuning->angularFrequency)
                      + tuning->RestPosition;
            extensionSpeed = decay * (startExtensionSpeed * c - (tuning->decayRate * startExtensionSpeed
                + (tuning->angularFrequency * tuning->angularFrequency + tuning->decayRate * tuning->decayRate) * start) * s / tuning->angularFrequency);
            float stretch = extension - tuning->RestPosition;
            float springSq = tuning->angularFrequency * stretch;
            springSq = springSq * springSq;
            // Not slower than the limit.
            if (extensionSpeed * extensionSpeed + springSq < speedLimitSq) {
                if (!(extensionSpeed < 0.0f)) extensionSpeed = sqrtf(speedLimitSq - springSq);
                else extensionSpeed = -sqrtf(speedLimitSq - springSq);
            }
            break;
        }
        }
    }
    if (extension > 0.0f) {
        impactSpeed = sqrtf(extensionSpeed * extensionSpeed
                            + tuning->angularFrequency * tuning->angularFrequency * extension * (extension - 2.0f * tuning->RestPosition));
        extensionSpeed = 0.0f;
        extension = 0.0f;
    } else {
        impactSpeed = extensionSpeed;
    }
    Vec3f arm = anchor + axis * extension;
    worldAnchor = arm * rot + pos;
    worldFrame.Assign(frame * rot);
    worldVelocity = (Cross(angVel, arm) + axis * extensionSpeed) * rot + vel;
    obbCenter = obbCenterLocal * worldFrame + worldAnchor;
}

void CTrampoline::EndStep(F32 dt)
{
    if (ridersChanged) {
        ridersChanged = 0;
        CTrampoline__CommitRiders(this);
    }
}

void CTrampoline::PostUpdate()
{
    CActor::PostUpdate();
    jumpScale = 0.0f;
}

void CTrampoline::AdjustInstanceMatrix()
{
    if (!movingPlatform) return;
    ts->mtx.Set(worldFrame);
    ts->mtx.SetPos(worldAnchor);
}

// The place that the trampoline throws its riders to and the limits of the flight; 0 if it has none.
extern "C" int CTrampoline__GetTarget(CTrampoline* self, Vec3f* pos, F32* minHeight, F32* maxSpeed, F32* maxMiss)
{
    TrampolineTarget* target = self->target;
    if (target->HasTarget) {
        *pos = target->Target;
        *minHeight = self->target->MinHeight;
        *maxSpeed = self->target->MaxSpeed;
        *maxMiss = self->target->MaxMiss;
    }
    return self->target->HasTarget;
}

// Height of the platform and the vertical speed that a rider leaves it with. The speed also goes out as an event.
extern "C" void CTrampoline__GetRebound(CTrampoline* self, F32* height, F32* speed)
{
    *height = self->worldAnchor.y;
    Vec3f arm = self->anchor + self->axis * self->extension;
    float y = Y((Cross(self->angVel, arm) + self->axis * self->impactSpeed) * self->rot + self->vel);
    *speed = y;
    EventHandler& handler = *self;
    CEventDispatcher__Send(&gEvents, kEventTrampolineSpeed, (void*)(int)y, self, &handler);
}

void CTrampoline::DebugDraw(Contact* contact)
{
    ActorInterface* shape = (ActorInterface*)(CollisionInterface*)collision;
    if (shape) {
        if (shape->GetVolumes()) CollisionVolumeSet__DebugDraw(shape->GetVolumes(), 1);
        else if (shape->GetBox()) OrientedBox__DebugDraw((ObbShape*)shape->GetBox(), 0);
    }
    if (secondaryModels) SecondaryModelSet__DebugDraw((SecondaryModelSet*)secondaryModels);
}

const char* CTrampoline::GetTypeName() { return "Trampoline"; }

void CTrampoline::AppendInstanceName(char* text) {}

#undef READ_SETTING

#ifdef WHOLE_UNIT       // the parts have them in device_vars.cpp
// The console changed a value: updates those that are computed from the frequency and the time constants.
inline void TrampolineVars::HandleEvent(int id, void* data, CActor* sender) {
    values.decayRate = 1.0f / values.DecayTimeConstant;
    values.growRate = 1.0f / values.GrowTimeConstant;
    values.angularFrequency = values.Frequency * kTwoPi;
}

inline void TrampolineVars::Register() {
    TuningTable__AddFloat(this, &values.EmptyMass, "EmptyMass", 0.0f, 0.0f, 100.0f, -1);
    TuningTable__AddFloat(this, &values.DefaultRiderMass, "DefaultRiderMass", 70.0f, 0.0f, 500.0f, -1);
    TuningTable__AddFloat(this, &values.RestPosition, "RestPosition", -0.25f, -1.0f, 0.0f, -1);
    TuningTable__AddFloat(this, &values.Frequency, "Frequency", 1.43f, 0.0f, 4.0f, 0);
    TuningTable__AddFloat(this, &values.DecayTimeConstant, "DecayTimeConstant", 0.7f, 0.0f, 5.0f, 0);
    TuningTable__AddFloat(this, &values.GrowTimeConstant, "GrowTimeConstant", 0.7f, 0.0f, 5.0f, 0);
    TuningTable__AddFloat(this, &values.AsymptoteSpeed, "AsymptoteSpeed", 15.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.MaxSpeed, "MaxSpeed", 10.58f, 0.0f, 20.0f, -1);
    HandleEvent(0, 0, 0);
}

inline void TrampolineTargetVars::Register() {
    DataVarBool(this, &values.HasTarget, "HasTarget", 0, -1);
    TuningTable__AddVector(this, &values.Target, "Target", 0.0f, 0.0f, 0.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f, -1);
    TuningTable__AddFloat(this, &values.MinHeight, "MinHeight", 2.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.MaxSpeed, "MaxSpeed", 10.0f, 0.0f, 50.0f, -1);
    TuningTable__AddFloat(this, &values.MaxMiss, "MaxMiss", 0.5f, 0.0f, 10.0f, -1);
}
#endif
