// Opcodes of the script interpreter, first part: starting and awaiting animations, waits, jumps and tests.
// An opcode returns 1 to stop the thread until the next tick, 0 to go on; pc points after the opcode.
#define OWNS_802A5CE4
#include "game/functions.h"
#include "game/animation.h"
#include "game/script.h"

// Flags of the opcodes that start an animation. The low 16 bits become AnimPlayer::flags.
enum {
    kStartNoBlend = 0x20,           // without it the new animation is blended in over 2 frames
    kStartPlayer1 = 0x100,          // player 0 when no player is given
    kStartPriority3 = 0x200,
    kStartPriority0 = 0x400,
    kStartNoBlendIfSame = 0x4000,   // blends only when the animation changes
    kStartPlayer2 = 0x10000,
    kStartPlayer3 = 0x20000,
    kStartKeepIfPlaying = 0x40000,  // does nothing when the player already has the animation
    kStartPlayerMask = 0x30100
};

enum { kNoAnimation = 0xFFFF };

// Start frames with a special meaning.
enum {
    kFrameKeepPosition = -1,        // the same relative position as in the animation before
    kFrameLast = -2
};

extern "C" {
unsigned LengthInTicks(Animation*) asm("Animation__GetLength");
unsigned LengthInFrames(Animation*) asm("fn_802AFEBC");

void fn_802A6700(ts_Actor* ts, int animation, int frame, unsigned flags, unsigned groupMask);

// Steps over the debug word that follows an opcode when the script has labels.
static inline void SkipDebugWord(ts_Thread* t, S32** pc) {
    if (t && t->script->labelText) (*pc)++;
}

// Starts an animation. Stack: animation, frame, flags.
int fn_802A65E8(ts_Actor* ts, int thread, S32** pc) {
    int startFrame = 0;
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int flags = t->PopInt();
    int frame = t->PopInt();
    int animation = t->PopInt();
    if (animation != kNoAnimation) {
        int player;
        switch (flags & (unsigned)kStartPlayerMask) {
        case 0:
        default: player = 0; break;
        case kStartPlayer1: player = 1; break;
        case kStartPlayer2: player = 2; break;
        case kStartPlayer3: player = 3; break;
        }
        startFrame = frame;
        ts->startedAnim[player] = animation;
        ts->startedFrame[player] = startFrame;
        ts->startedFlags[player] = flags;
        fn_802A6700(ts, animation, startFrame, flags, 0xFFFFFFFF);
    }
    return 0;
}

// Starts an animation on the player that the flags name, for the bone groups in groupMask.
void fn_802A6700(ts_Actor* ts, int animation, int frame, unsigned flags, unsigned groupMask) {
    if (animation == kNoAnimation) return;
    int index;
    int priority;
    switch (flags & kStartPlayerMask) {
    case 0:
    default: index = 0; priority = 2; break;
    case kStartPlayer1: index = 1; priority = 1; break;
    case kStartPlayer2: index = 2; priority = 1; break;
    case kStartPlayer3: index = 3; priority = 1; break;
    }
    AnimPlayer* player = &ts->players[index];
    AnimMixerEntry** entry = &ts->mixerEntries[index];
    if (flags & kStartPriority3) priority = 3;
    if (flags & kStartPriority0) priority = 0;
    if (flags & kStartKeepIfPlaying) {
        if (player->current == (Animation*)AnimationTable__GetById(ts->animations, animation)) return;
    }
    player->next = (Animation*)AnimationTable__GetById(ts->animations, animation);
    if (frame == kFrameKeepPosition) {
        float position = (float)(unsigned)player->frame / (float)LengthInTicks(player->current);
        frame = (int)((float)LengthInFrames(player->next) * position);
    }
    player->frame = (int)((float)frame * 10.000001f);
    if (frame == kFrameLast) player->frame = LengthInTicks(player->next) - 1;
    if (flags & kStartNoBlendIfSame) {
        if (player->current == player->next) flags |= kStartNoBlend;
        else flags &= ~kStartNoBlend;
    }
    AnimMixer__RemoveAnimation(ts->mixer, entry, 0x14);
    player->flags = (U16)flags;
    player->current = player->next;
    if (player->flags & kAnimMirrored) groupMask &= Instance__RemapBoneMask(player->current->groupMask, (int*)ts->skeleton->mirrorGroups);
    else groupMask &= player->current->groupMask;
    fn_802B102C(ts->mixer, (void*)fn_802AFDE8, 0, priority, groupMask, player, entry);
}

// Stops the animation of player 0.
int AnimScript__OpStopAnimation(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    fn_8026F8BC(ts, 0);
    return 0;
}

// Pauses player 0.
int AnimScript__OpSetActorFlag272(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    ts->players[0].flags |= kAnimPaused;
    return 0;
}

// Player 0 goes on.
int AnimScript__OpClearActorFlag272(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    ts->players[0].flags &= ~kAnimPaused;
    return 0;
}

// Drops the top of the stack.
int AnimScript__OpPop(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    if (t) {
        if (t->script->labelText) (*pc)++;
        t->sp--;
    } else {
        (*pc)++;
    }
    return 0;
}

// Starts an animation with a blend time. Stack: animation, frame, flags, blend time in frames.
int fn_802A6AC0(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int blendFrames = t->PopInt();
    unsigned flags = t->PopInt();
    int frame = t->PopInt();
    int animation = t->PopInt();
    if (animation != kNoAnimation) {
        int player;
        switch (flags & kStartPlayerMask) {
        case 0:
        default: player = 0; break;
        case kStartPlayer1: player = 1; break;
        case kStartPlayer2: player = 2; break;
        case kStartPlayer3: player = 3; break;
        }
        fn_802A6700(ts, animation, frame, flags, 0xFFFFFFFF);
        fn_802B02D0(&ts->players[player], (U16)blendFrames);
    }
    return 0;
}

// Waits. Stack: number of frames.
int fn_802A6BF4(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    unsigned frames = t->PopInt();
    ts->threads[thread]->ticksLeft = (int)((float)frames * 10.000001f);
    return 1;
}

// Ends the script of the thread.
int AnimScript__OpEnd(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    ts->threads[thread]->pc = 0;
    return 1;
}

// Drops three values without any other effect.
int fn_802A6CEC(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    t->sp -= 3;
    return 0;
}

// Pops a vector without any other effect.
int fn_802A6D30(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    float z = t->PopFloat();
    float y = t->PopFloat();
    float x = t->PopFloat();
    Vec3f unused(x, y, z);
    return 0;
}

// Stack: code offset of the target.
int AnimScript__OpJump(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

// Goes to an entry of the script and makes it the current one. Stack: script id, the entry is in the high byte.
int fn_802A6E44(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    unsigned script = t->PopInt();
    unsigned entry = *(U32*)ts->CodeAddress(thread, ((script >> 8) & 0xFF) * 4);
    ts_Thread* self = ts->threads[thread];
    unsigned address;
    if (self) address = (U32)self->script->code + entry;
    else address = entry;
    self->pc = (S32*)address;
    ts->threads[thread]->ticksLeft = 0;
    ts->threads[thread]->label = script;
    return 0;
}

int fn_802A6F00(ts_Actor* ts, int thread, S32** pc) { return 0; }

// Jumps when the last test was true. Stack: code offset of the target.
int fn_802A6F08(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    if (ts->threads[thread]->condition) *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

// Jumps when the last test was false. Stack: code offset of the target.
int fn_802A6F94(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    if (!ts->threads[thread]->condition) *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

// The same as fn_802A6F94.
int fn_802A7020(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    if (!ts->threads[thread]->condition) *pc = (S32*)ts->CodeAddress(thread, target);
    return 0;
}

// Sets the current script id without a jump. Stack: script id.
int AnimScript__OpSetLabel(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int script = t->PopInt();
    ts->threads[thread]->label = script;
    return 0;
}

// Runs again on each tick until bit 0x10000000 of the script flags is set. The condition tells whether it is.
int AnimScript__OpWaitActorReady(ts_Actor* ts, int thread, S32** pc) {
    int hasDebugWord = 0;
    ts_Thread* t = ts->threads[thread];
    if (t && t->script->labelText) {
        hasDebugWord = 1;
        (*pc)++;
    }
    unsigned ready = ts->scriptFlags & 0x10000000;
    if (ready) {
        ts->threads[thread]->condition = 1;
        return 0;
    }
    (*pc)--;
    if (hasDebugWord) (*pc)--;
    ts->threads[thread]->condition = ready;
    return 1;
}

// Has no effect.
int fn_802A71A4(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    return 0;
}

// Tests whether the animation of player 0 is over.
int AnimScript__OpTestAnimFinished(ts_Actor* ts, int thread, S32** pc) {
    SkipDebugWord(ts->threads[thread], pc);
    int finished = Animation__IsFinished(&ts->players[0]);
    if (finished) ts->threads[thread]->condition = 1;
    else ts->threads[thread]->condition = finished;
    return 0;
}

// Waits until the animation of player 0 is blended in and has reached a frame, or is over. Stack: frame, dropped after the wait.
int AnimScript__OpWaitAnimFrame(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    int hasDebugWord = 0;
    if (t && t->script->labelText) {
        hasDebugWord = 1;
        (*pc)++;
    }
    AnimPlayer* player = &ts->players[0];
    unsigned frame = ((S32*)t->stack)[t->sp];
    if (Animation__IsFinished(player) || (Animation__TryLoop(player) && (unsigned)fn_802AFFB4((char*)player) >= frame)) {
        t->sp--;
        return 0;
    }
    (*pc)--;
    if (hasDebugWord) (*pc)--;
    return 1;
}

// Waits until the animation of player 0 is over.
int fn_802A7350(ts_Actor* ts, int thread, S32** pc) {
    int hasDebugWord = 0;
    ts_Thread* t = ts->threads[thread];
    if (t && t->script->labelText) {
        hasDebugWord = 1;
        (*pc)++;
    }
    if (Animation__IsFinished(&ts->players[0])) return 0;
    (*pc)--;
    if (hasDebugWord) (*pc)--;
    return 1;
}

}
