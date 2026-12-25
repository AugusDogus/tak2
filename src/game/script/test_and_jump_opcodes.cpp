// Script opcodes: flags of the actor, conditional jumps, and tests whose result is kept in the condition of the thread.
#define OWNS_802A73E8
#include "game/functions.h"
#include "game/script.h"

extern "C" {
extern int lbl_80405F88[2];     // state of the random numbers

// Scripts compiled with label names have a debug word after every opcode.
static inline void SkipDebugWord(ts_Thread* t, S32** pc) { if (t && t->script->labelText) (*pc)++; }

int AnimScript__OpSetActorFlags(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    ts->scriptFlags |= t->PopInt();
    return 0;
}

int AnimScript__OpClearActorFlags(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    ts->scriptFlags &= ~t->PopInt();
    return 0;
}

// Opcodes 22 to 35, 37 to 39 and 47 do nothing in this game, except that they take their arguments from the stack.

int AnimScript__Op22Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp -= 2;
    return 0;
}

int AnimScript__Op23Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp--;
    return 0;
}

int AnimScript__Op24Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp--;
    return 0;
}

int AnimScript__Op25Unused(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    return 0;
}

int AnimScript__Op26Unused(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    return 0;
}

int AnimScript__Op27Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    float z = t->PopFloat();
    float y = t->PopFloat();
    float x = t->PopFloat();
    Vec3f unused(x, y, z);
    return 0;
}

int AnimScript__Op28Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    float z = t->PopFloat();
    float y = t->PopFloat();
    float x = t->PopFloat();
    Vec3f unused(x, y, z);
    return 0;
}

int AnimScript__Op29Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    float z = t->PopFloat();
    float y = t->PopFloat();
    float x = t->PopFloat();
    Vec3f unused(x, y, z);
    return 0;
}

int AnimScript__Op30Unused(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    return 0;
}

int AnimScript__Op31Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp--;
    return 0;
}

int AnimScript__Op32Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    float z = t->PopFloat();
    float y = t->PopFloat();
    float x = t->PopFloat();
    Vec3f unused(x, y, z);
    return 0;
}

int AnimScript__Op33Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    Vec3f unused(t->PopFloat(), 0.0f, 0.0f);
    return 0;
}

int AnimScript__Op34Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    Vec3f unused(0.0f, t->PopFloat(), 0.0f);
    return 0;
}

int AnimScript__Op35Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    Vec3f unused(0.0f, 0.0f, t->PopFloat());
    return 0;
}

int AnimScript__Op37Unused() { return 0; }
int AnimScript__Op47Unused() { return 0; }
int AnimScript__Op38Unused() { return 0; }
int AnimScript__Op39Unused() { return 0; }

// Waits until the first player has finished blending to its next animation: the opcode is run again each tick.
int AnimScript__OpWaitBlendFinished(ts_Actor* ts, int thread, S32** pc) {
    int skipped = 0;
    ts_Thread* t = ts->threads[thread];
    if (t && t->script->labelText) {
        skipped = 1;
        (*pc)++;
    }
    if (Animation__TryLoop(&ts->players[0])) return 0;
    (*pc)--;
    if (skipped) (*pc)--;
    return 1;
}

// Opcodes 41 to 44 only drop their arguments.

int AnimScript__Op42Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp--;
    return 0;
}

int AnimScript__Op41Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp -= 3;
    return 0;
}

int AnimScript__Op43Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp -= 2;
    return 0;
}

int AnimScript__Op44Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp--;
    return 0;
}

// The conditional jumps test the result of the last compare or test. The target is an offset from the start of the code.
int AnimScript__OpJumpIfLessEqual(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    if (ts->threads[thread]->condition <= 0) *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

int AnimScript__OpJumpIfLess(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    if (ts->threads[thread]->condition < 0) *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

int AnimScript__OpJumpIfNotEqual(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    if (ts->threads[thread]->condition != 0) *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

int AnimScript__OpJumpIfGreaterEqual(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    if (ts->threads[thread]->condition >= 0) *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

int AnimScript__OpJumpIfGreater(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    if (ts->threads[thread]->condition > 0) *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

// A random number from 0 to count - 1.
int AnimScript__OpRandomInt(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int count = t->PopInt();
    t->condition = Rand__RangeInt(lbl_80405F88, 0, count - 1);
    return 0;
}

// The position of the first player, in frames.
int AnimScript__OpGetAnimFrame(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    int frame = AnimPlayer__GetFrame((char*)&ts->players[0]);
    ts->threads[thread]->condition = frame;
    return 0;
}

// The label of the thread, without its sign.
int AnimScript__Op55LoadThreadWord(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    ts->threads[thread]->condition = ts->threads[thread]->label;
    ts->threads[thread]->condition &= 0xFFFF;
    return 0;
}

int AnimScript__OpCompare(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int value = t->PopInt();
    ts->threads[thread]->condition -= value;
    return 0;
}

int AnimScript__OpTestActorFlags(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int mask = t->PopInt();
    ts->threads[thread]->condition = ts->scriptFlags & mask;
    return 0;
}

// Tests the high byte of the label of the thread.
int AnimScript__OpTestLabelGroup(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int group = t->PopInt();
    ts_Thread* tested = ts->threads[thread];
    tested->condition = (tested->label & 0xFF00) == (S16)group;
    return 0;
}

int AnimScript__Op59TestAnimFinished(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    int finished = Animation__IsFinished(&ts->players[0]);
    ts->threads[thread]->condition = finished;
    return 0;
}

// True with the given probability, 0 to 1.
int AnimScript__OpRandomChance(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    float chance = t->PopFloat();
    t->condition = Rand__Float(lbl_80405F88) < chance;
    return 0;
}

// Tests whether the first player has reached a frame.
int AnimScript__OpTestAnimFrameReached(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    unsigned frame = t->PopInt();
    ts->threads[thread]->condition = (unsigned)((unsigned)ts->players[0].frame * 0.1f) >= frame;
    return 0;
}

// Tests whether the first player has finished blending to its next animation.
int AnimScript__OpTestBlendFinished(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    int done = Animation__TryLoop(&ts->players[0]);
    ts->threads[thread]->condition = done;
    return 0;
}

// Jumps through a table in the code: the number of entries, then their offsets. The last entry is the default.
int AnimScript__OpSwitch(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    S32* table = *pc;
    int count = table[0];
    *pc = table + 1;
    int entry = count - 1;
    int value = t->condition;
    if (value >= 0 && value < count) entry = value;
    *pc = (S32*)ts->CodeAddress(thread, (*pc)[entry]);
    return 0;
}

// Opcode 64 does nothing.
int AnimScript__Op64Unused(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    return 0;
}

// Lets the second player go on.
int AnimScript__OpClearActorFlag292(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    ts->players[1].flags &= ~kAnimPaused;
    return 0;
}

// Opcodes 66 and 67 only drop their argument.
int AnimScript__Op66Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp--;
    return 0;
}

int AnimScript__Op67Unused(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp--;
    return 0;
}

int AnimScript__OpTestActorReady(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    ts->threads[thread]->condition = ts->scriptFlags & 0x10000000;
    return 0;
}

}
