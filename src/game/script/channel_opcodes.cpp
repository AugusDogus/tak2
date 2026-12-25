// Opcodes of the animation scripts that start, stop and wait for animations on one of the four players, and a few stack operations.
#define OWNS_802A8A9C
#include "game/functions.h"
#include "game/script.h"

// Scripts compiled with label text have one debug word after every opcode.
static inline void SkipDebugWord(ts_Thread* t, S32** pc)
{
    if (t && t->script->labelText) (*pc)++;
}

// The player that the flags of an animation select.
static inline int PlayerFromFlags(unsigned flags)
{
    int channel;
    switch (flags & 0x30100) {
    case 0:
    default: channel = 0; break;
    case 0x100: channel = 1; break;
    case 0x10000: channel = 2; break;
    case 0x20000: channel = 3; break;
    }
    return channel;
}

enum { kNoAnimation = 0xFFFF };

extern "C" {

// Stops the thread for a number of seconds.
int AnimScript__OpWaitSeconds(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    float ticks = t->PopFloat() * kScriptTicksPerSecond + 0.5f;
    ts->threads[thread]->ticksLeft = (int)ticks;
    return 1;
}

// Starts an animation on the bone groups of a mask. Pops the mask, the flags, the first frame and the animation.
// Frame -1 keeps the relative position of the animation before, -2 is the end.
int AnimScript__OpStartAnimationMasked(ts_Actor* ts, int thread, S32** pc)
{
    int start = 0; // a second variable for the frame: the code depends on it
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int groupMask = t->PopInt();
    int flags = t->PopInt();
    int frame = t->PopInt();
    int anim = t->PopInt();
    if (anim != kNoAnimation) {
        int channel = PlayerFromFlags(flags);
        start = frame;
        ts->startedAnim[channel] = anim;
        ts->startedFrame[channel] = start;
        ts->startedFlags[channel] = flags;
        AnimScript__StartAnimation(ts, anim, start, flags, groupMask);
    }
    return 0;
}

int AnimScript__OpStopAnimationOnChannel(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    Instance__StopAnimation(ts, t->PopInt());
    return 0;
}

// Sets the condition when the animation of a player is over.
int AnimScript__OpTestAnimFinishedOnChannel(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int finished = Animation__IsFinished(&ts->players[t->PopInt()]);
    ts->threads[thread]->condition = finished;
    return 0;
}

// Sets the condition when a player has reached a frame. Pops the player and the frame.
int AnimScript__OpTestAnimFrameOnChannel(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int channel = t->PopInt();
    unsigned frame = t->PopInt();
    ts->threads[thread]->condition = (unsigned)((float)ts->players[channel].frame * 0.1f) >= frame;
    return 0;
}

// The wait opcodes leave their operands on the stack and step back to the opcode, which runs again in the next tick,
// until the condition is met.

// Waits for the end of the animation of a player.
int AnimScript__OpWaitAnimFinishedOnChannel(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    int hasDebugWord = 0;
    if (t && t->script->labelText) {
        hasDebugWord = 1;
        (*pc)++;
    }
    int channel = *(S32*)&t->stack[t->sp];
    if (Animation__IsFinished(&ts->players[channel])) {
        t->sp--;
        return 0;
    }
    (*pc)--;
    if (hasDebugWord) (*pc)--;
    return 1;
}

// Waits until a player has finished its blend and reached a frame, or its animation is over. The operands are the player, on top, and the frame.
int AnimScript__OpWaitAnimFrameOnChannel(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    int hasDebugWord = 0;
    if (t && t->script->labelText) {
        hasDebugWord = 1;
        (*pc)++;
    }
    int channel = *(S32*)&t->stack[t->sp];
    unsigned frame = *(S32*)&t->stack[t->sp - 1];
    AnimPlayer* player = &ts->players[channel];
    if (Animation__IsFinished(player) || (Animation__TryLoop(player) && (unsigned)AnimPlayer__GetFrame((char*)player) >= frame)) {
        t->sp -= 2;
        return 0;
    }
    (*pc)--;
    if (hasDebugWord) (*pc)--;
    return 1;
}

// Like AnimScript__OpStartAnimationMasked, but blends to the animation for a number of frames. Pops the mask, the frames of the blend, the flags,
// the first frame and the animation.
int AnimScript__OpBlendAnimationMasked(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int groupMask = t->PopInt();
    int blendFrames = t->PopInt();
    int flags = t->PopInt();
    int frame = t->PopInt();
    int anim = t->PopInt();
    if (anim != kNoAnimation) {
        int channel = PlayerFromFlags(flags);
        AnimScript__StartAnimation(ts, anim, frame, flags, groupMask);
        AnimPlayer__StartBlend(&ts->players[channel], (U16)blendFrames);
    }
    return 0;
}

// Waits until a player has blended to its new animation.
int AnimScript__OpWaitBlendOnChannel(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    int hasDebugWord = 0;
    if (t && t->script->labelText) {
        hasDebugWord = 1;
        (*pc)++;
    }
    int channel = *(S32*)&t->stack[t->sp];
    if (Animation__TryLoop(&ts->players[channel])) {
        t->sp--;
        return 0;
    }
    (*pc)--;
    if (hasDebugWord) (*pc)--;
    return 1;
}

// Pauses the animation of a player.
int AnimScript__OpEnableChannelFlag(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    ts->players[t->PopInt()].flags |= kAnimPaused;
    return 0;
}

// Resumes the animation of a player.
int AnimScript__OpDisableChannelFlag(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    ts->players[t->PopInt()].flags &= ~kAnimPaused;
    return 0;
}

// Sets the condition to the current frame of a player.
int AnimScript__OpGetAnimFrameOnChannel(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int frame = AnimPlayer__GetFrame((char*)&ts->players[t->PopInt()]);
    ts->threads[thread]->condition = frame;
    return 0;
}

// Replaces two numbers by the smaller one.
int AnimScript__OpMin(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    int typeA = t->stackTypes[t->sp - 1];
    F32* b = t->Pop();
    F32* a = t->Top();
    if (typeB == typeA && typeB == TS_INT) {
        if (*(S32*)b < *(S32*)a) *(S32*)a = *(S32*)b;
        t->SetType(typeB);
    } else {
        if (typeB != typeA) {
            if (typeB == TS_INT) *b = (float)*(S32*)b;
            else *a = (float)*(S32*)a;
        }
        if (*b < *a) *a = *b;
        t->SetType(TS_FLOAT);
    }
    return 0;
}

// Replaces two numbers by the larger one.
int AnimScript__OpMax(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    int typeA = t->stackTypes[t->sp - 1];
    F32* b = t->Pop();
    F32* a = t->Top();
    if (typeB == typeA && typeB == TS_INT) {
        if (*(S32*)b > *(S32*)a) *(S32*)a = *(S32*)b;
        t->SetType(typeB);
    } else {
        if (typeB != typeA) {
            if (typeB == TS_INT) *b = (float)*(S32*)b;
            else *a = (float)*(S32*)a;
        }
        if (*b > *a) *a = *b;
        t->SetType(TS_FLOAT);
    }
    return 0;
}

int AnimScript__OpAbs(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int type = t->stackTypes[t->sp];
    F32* value = t->Top();
    if (type == TS_INT) {
        if (*(S32*)value < 0) *(S32*)value = -*(S32*)value;
        t->SetType(type);
    } else {
        if (*value < 0.0f) *value = -*value;
        t->SetType(TS_FLOAT);
    }
    return 0;
}

// Forgets the last return address.
int AnimScript__OpDropReturn(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->callSp--;
    return 0;
}

// Pushes the word that follows as a return address.
int AnimScript__OpPushReturn(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    S32* operand = *pc;
    int address = *operand;
    *pc = operand + 1;
    t->callSp++;
    t->callStack[t->callSp] = address;
    return 0;
}

}
