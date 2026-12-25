// UiAnimator, the keyframed value behind every animated property of the user interface, and the byte version of it.
#define OWNS_802C6838
#include "game/functions.h"
#include "game/text.h"

extern "C" {
extern UiAnimator* lbl_80405920;        // running animators, linked by nextRunning
extern S8 lbl_80405924;                 // lowest layer that runs

UiKeyframe* UiKeyframe__ctor(UiKeyframe* self, float time, float value);
void UiKeyframe__Destroy(UiKeyframe* self, int flags);
}

static inline UiKeyframe* NewKey(float time) { return UiKeyframe__ctor(new UiKeyframe, time, 0.0f); }
static inline void ClearFlag(U8& flags, int flag) { flags &= ~flag; }
static inline void SetFlag(U8& flags, int flag, int on)
{
    ClearFlag(flags, flag);
    if (on) flags |= flag;
}
static inline void DeleteKey(UiKeyframe* key) { if (key) UiKeyframe__Destroy(key, 3); }

// Constructor of UiKeyframe.
extern "C" UiKeyframe* UiKeyframe__ctor(UiKeyframe* self, float time, float value)
{
    self->prev = 0;
    self->next = 0;
    self->time = time;
    self->value = value;
    return self;
}

// Destructor of UiKeyframe: takes the key out of its list.
extern "C" void UiKeyframe__Destroy(UiKeyframe* self, int flags)
{
    if (self->prev) self->prev->next = self->next;
    if (self->next) self->next->prev = self->prev;
    if (flags & 1) delete self;
}

UiAnimator::UiAnimator()
{
    value = 0.0f;
    time = 0.0f;
    loopStart = 0.0f;
    lastKeyTime = 0.0f;
    flags = kUiAnimInterpolate;
    unk_12 = 0;
    layer = 0;
    from = 0;
    to = 0;
    keys = 0;
    target = 0;
    intTarget = 0;
}

UiAnimator::~UiAnimator()
{
    UiAnimator::Reset();
}

// Advances the running animators of all layers that are not paused. dt in seconds.
extern "C" void UiAnimator__UpdateAll(float dt)
{
    for (UiAnimator* a = lbl_80405920; a; a = a->nextRunning)
        if (a->layer >= lbl_80405924) a->Update(dt);
}

// Sets the lowest layer that runs; animators below it stand still.
extern "C" void UiAnimator__SetMinLayer(int layer)
{
    lbl_80405924 = layer;
}

void UiAnimator::Reset()
{
    ClearKeys();
    flags = kUiAnimInterpolate;
    unk_12 = 0;
    layer = 0;
    from = 0;
    to = 0;
    keys = 0;
    target = 0;
    intTarget = 0;
}

void UiAnimator::Update(float dt)
{
    if (!IsRunning()) return;

    time += dt;
    if (to && !to->next && !(to->time > time)) {
        if (!IsLooping()) {
            time = to->time;
        } else {
            while (time >= to->time) time -= to->time;
            time += loopStart;
        }
    }

    if (!IsRunning()) return;

    if (from) {
        while (from->prev && from->time > time) from = from->prev;
        to = from;
        while (to->next && to->time <= time) to = to->next;
        from = to->prev;
        if (!from) from = to;
        Apply();
    }
    if (to->time == time && !IsLooping()) Stop();
}

void UiAnimator::SetTarget(F32* p) { target = p; }
void UiAnimator::SetIntTarget(S32* p) { intTarget = p; }
void UiAnimator::SetLayer(int n) { layer = n; }
int UiAnimator::GetLayer() { return layer; }
void UiAnimator::UiAnimator_v07(int n) { unk_12 = n; }
int UiAnimator::UiAnimator_v08() { return unk_12; }

// The key at exactly t; a new one gets the value 0.
UiKeyframe* UiAnimator::FindOrInsertKey(float t)
{
    if (!keys) keys = NewKey(t);
    UiKeyframe* key = keys;
    while (key->time != t) {
        if (key->time > t) {
            UiKeyframe* added = NewKey(t);
            if (added) {
                UiKeyframe* prev = key->prev;
                added->next = key;
                added->prev = prev;
                if (key->prev) key->prev->next = added;
                key->prev = added;
                if (!added->prev) keys = added;
                return added;
            }
        } else if (!key->next) {
            UiKeyframe* added = NewKey(t);
            key->next = added;
            if (added) added->prev = key;
        }
        key = key->next;
    }
    return key;
}

void UiAnimator::SetKey(float t, float v)
{
    UiKeyframe* key = FindOrInsertKey(t);
    if (key) key->value = v;
    lastKeyTime = t;
}

// The value is v from t0 to t1; keys between them are removed.
void UiAnimator::SetHoldRange(float t0, float t1, float v)
{
    RemoveKeysInRange(t0, t1);
    SetKey(t0, v);
    SetKey(t1, v);
}

// Adds a key dt seconds after the one set last.
void UiAnimator::AppendKey(float dt, float v)
{
    SetKey(lastKeyTime + dt, v);
}

void UiAnimator::RemoveKey(float t)
{
    for (UiKeyframe* key = keys; key; key = key->next) {
        if (key->time != t) continue;
        if (keys == key) keys = key->next;
        if (from == key) from = keys;
        if (to == key) to = keys;
        UiKeyframe__Destroy(key, 3);
        break;
    }
}

// Unlike RemoveKey this leaves from and to alone, even if their keys are deleted.
void UiAnimator::RemoveKeysInRange(float t0, float t1)
{
    UiKeyframe* next;
    for (UiKeyframe* key = keys; key; key = next) {
        next = key->next;
        if (key->time >= t0 && key->time <= t1) {
            if (keys == key) keys = next;
            DeleteKey(key);
        }
    }
}

void UiAnimator::ClearKeys()
{
    Stop();
    if (keys) {
        while (keys->next) UiKeyframe__Destroy(keys->next, 3);
        DeleteKey(keys);
        keys = 0;
        from = 0;
        to = 0;
    }
    time = 0.0f;
    lastKeyTime = 0.0f;
    loopStart = 0.0f;
}

// Meant to add the keys of another animator, moved by dt and dv. Bug of the original: the loop never goes to the next key,
// so it does not end if there is one.
void UiAnimator::CopyKeysOffset(const UiAnimator* from, float dt, float dv)
{
    if (!from) return;
    UiKeyframe* key = from->keys;
    while (key) SetKey(key->time + dt, key->value + dv);
}

// Bug of the original: stays at the first key, so it does not end if there is one.
void UiAnimator::ScaleKeyTimes(float s)
{
    for (UiKeyframe* key = keys; key;) key->time *= s;
}

void UiAnimator::SetLoopStart(float t) { loopStart = t; }

// Time of the last key, 0 without keys.
float UiAnimator::GetEndTime()
{
    UiKeyframe* key = to;
    if (!key) key = from;
    if (!key) key = keys;
    if (!key) return 0.0f;
    while (key->next) key = key->next;
    return key->time;
}

void UiAnimator::SetInterpolate(int on) { SetFlag(flags, kUiAnimInterpolate, on); }
void UiAnimator::SetSmooth(int on) { SetFlag(flags, kUiAnimSmooth, on); }
void UiAnimator::SetEaseIn(int on) { SetFlag(flags, kUiAnimEaseIn, on); }
void UiAnimator::SetEaseOut(int on) { SetFlag(flags, kUiAnimEaseOut, on); }

void UiAnimator::Restart(int loop)
{
    Rewind();
    Start(loop);
}

// Runs from the current time on. Does nothing without keys.
void UiAnimator::Start(int loop)
{
    if (!keys) return;
    if (IsStopped()) {
        UiAnimator* first = lbl_80405920;
        nextRunning = first;
        lbl_80405920 = this;
        if (first == this) return;
    }
    int others = flags & ~kUiAnimLoop;
    flags = others | kUiAnimRunning;
    if (loop) flags = others | kUiAnimRunning | kUiAnimLoop;
    Update(0.0f);
}

void UiAnimator::Stop()
{
    if (!IsRunning()) return;
    if (lbl_80405920 == this) {
        lbl_80405920 = nextRunning;
    } else {
        for (UiAnimator* a = lbl_80405920; a->nextRunning; a = a->nextRunning) {
            if (a->nextRunning == this) {
                a->nextRunning = nextRunning;
                break;
            }
        }
    }
    ClearFlag(flags, kUiAnimRunning);
}

void UiAnimator::Rewind()
{
    from = 0;
    to = 0;
    Seek(0.0f);
}

// Sets the time and finds the keys around it; the value changes with the next Apply.
void UiAnimator::Seek(float t)
{
    time = t;
    if (!from) {
        from = keys;
        if (!from) return;
    }
    if (from->time > t) {
        while (from->prev && from->time > t) from = from->prev;
        to = from;
        if (from->next && from->time <= t) to = from->next;
    } else {
        while (from->next && from->time < t) from = from->next;
        to = from->next;
        if (!to) to = from;
    }
}

int UiAnimator::IsRunning()
{
    if (flags & kUiAnimRunning) return 1;
    return 0;
}

int UiAnimator::IsStopped() { return IsRunning() ^ 1; }

int UiAnimator::IsLooping()
{
    int looping = 1;
    if (!(flags & kUiAnimLoop)) looping = 0;
    return looping;
}

float UiAnimator::GetValue() { return value; }

// Computes the value for the current time and writes it to the bound variables.
void UiAnimator::Apply()
{
    UiKeyframe* b = to;
    UiKeyframe* a = from;
    value = b->value;
    float end = b->time;
    float start = a->time;
    if (end != start) {
        float t = (time - start) / (end - start);
        float change = b->value - a->value;
        float base = a->value;
        U32 mode = flags;
        if (mode & kUiAnimEaseIn) t = t * t;
        if (mode & kUiAnimEaseOut) t = 1.0f - (1.0f - t) * (1.0f - t);
        if (mode & kUiAnimSmooth) t = t * t * (3.0f - 2.0f * t);
        if (mode & kUiAnimInterpolate) value = change * t + base;
        else value = base;
    }
    if (target) *target = value;
    if (intTarget) *intTarget = (int)value;
}

void UiByteAnimator::SetByteTarget(U8* p) { byteTarget = p; }

// UiByteAnimator::Apply. As a member it would emit the destructor of the class here.
extern "C" void UiByteAnimator__Apply(UiByteAnimator* self)
{
    self->UiAnimator::Apply();
    U8* p = self->byteTarget;
    if (p) *p = (int)self->value;
}

void UiShortAnimator::SetShortTarget(S16* p) { shortTarget = p; }
