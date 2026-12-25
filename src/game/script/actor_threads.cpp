// The AI script thread of an actor: loading and running it, calling its labels from the game, and actors found by name.
#define OWNS_801D5974
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/array.h"
#include "game/events.h"
#include "game/script.h"

extern "C" {
// Loads a compiled script into the AI thread; 0 if there is none. trace: prints each address that is processed.
int AnimScript__LoadActorThread(ts_Actor* ts, const char* name, int trace)
{
    int loaded = AnimScript__LoadThread(ts, TS_THREAD_AI, name, 0x25, 1);
    if (loaded && trace) ts->threads[TS_THREAD_AI]->flags |= TS_TRACE;
    return loaded;
}

// Runs the AI thread from its first entry point for one tick.
void AnimScript__RunActorThread(ts_Actor* ts)
{
    ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
    AnimScript__SetLabelAddress(ts, TS_THREAD_AI, 0);
    ts_Advance(ts, TS_THREAD_AI, 1);
}

// The CSimple with this name, without regard to case, or 0. Protagonists come first.
CActor* CActorMgr__FindSimpleByName(const char* name)
{
    ActorListNode* node;
    for (node = gActorMgr->protagonists.Next(0); node; node = gActorMgr->protagonists.Next(node)) {
        CActor* actor = node->actor;
        if (IsType(actor, kClass_Simple) && strcasecmp(actor->ts->info->name, name) == 0) return actor;
    }
    for (node = gActorMgr->nonProtagonists.Next(0); node; node = gActorMgr->nonProtagonists.Next(node)) {
        CActor* actor = node->actor;
        if (IsType(actor, kClass_Simple) && strcasecmp(actor->ts->info->name, name) == 0) return actor;
    }
    return 0;
}

// Adds every CSimple whose name starts with prefix to found; returns how many.
int CActorMgr__FindSimplesByPrefix(Array<GP(CActor)>* found, const char* prefix)
{
    int count = 0;
    int length = strlen(prefix);
    ActorListNode* node;
    for (node = gActorMgr->protagonists.Next(0); node; node = gActorMgr->protagonists.Next(node)) {
        CActor* actor = node->actor;
        if (IsType(actor, kClass_Simple) && strncasecmp(actor->ts->info->name, prefix, length) == 0) {
            count++;
            CActor* added = actor;
            found->Add(added);
        }
    }
    for (node = gActorMgr->nonProtagonists.Next(0); node; node = gActorMgr->nonProtagonists.Next(node)) {
        CActor* actor = node->actor;
        if (IsType(actor, kClass_Simple) && strncasecmp(actor->ts->info->name, prefix, length) == 0) {
            count++;
            CActor* added = actor;
            found->Add(added);
        }
    }
    return count;
}

// Tells the script about an event: runs the AI thread from a label with the event on its stack, then lets it go on where it
// was. The script answers with -1 to go on waiting, -2 to wake up at once, or the label to continue from.
void AnimScript__CallActorLabel(ts_Actor* ts, int label, int event, int data, int sender)
{
    ts_Thread* thread = ts->threads[TS_THREAD_AI];
    int paused = thread->flags & TS_PAUSED;
    if (!paused) {
        S32* pc = thread->pc;
        int ticksLeft = thread->ticksLeft;
        int condition = thread->condition;
        ts_PushInt(ts, TS_THREAD_AI, event);
        ts_PushInt(ts, TS_THREAD_AI, data);
        ts_PushInt(ts, TS_THREAD_AI, sender);
        AnimScript__SetLabelAddress(ts, TS_THREAD_AI, label);
        ts_Advance(ts, TS_THREAD_AI, 1);
        ts->threads[TS_THREAD_AI]->pc = pc;
        ts->threads[TS_THREAD_AI]->ticksLeft = ticksLeft;
        ts->threads[TS_THREAD_AI]->condition = condition;
        int next = ts_PopInt(ts, TS_THREAD_AI);
        switch (next) {
        case -1:
            break;
        case -2:
            ts->threads[TS_THREAD_AI]->ticksLeft = paused;      // 0
            break;
        default:
            thread = ts->threads[TS_THREAD_AI];
            thread->callSp = -1;
            thread->sp = -1;
            AnimScript__SetLabelAddress(ts, TS_THREAD_AI, next);
            break;
        }
    }
}

// The same with one argument, for the restore entry points. Returns the answer of the script; with jump set the thread
// continues from that label unless it is -1.
int AnimScript__CallActorLabelWithResult(ts_Actor* ts, int label, int arg, int jump)
{
    ts_Thread* thread = ts->threads[TS_THREAD_AI];
    S32* pc = thread->pc;
    int ticksLeft = thread->ticksLeft;
    ts_PushInt(ts, TS_THREAD_AI, arg);
    AnimScript__SetLabelAddress(ts, TS_THREAD_AI, label);
    ts_Advance(ts, TS_THREAD_AI, 1);
    ts->threads[TS_THREAD_AI]->pc = pc;
    ts->threads[TS_THREAD_AI]->ticksLeft = ticksLeft;
    int next = ts_PopInt(ts, TS_THREAD_AI);
    if (jump && next != -1) {
        thread = ts->threads[TS_THREAD_AI];
        thread->callSp = -1;
        thread->sp = -1;
        AnimScript__SetLabelAddress(ts, TS_THREAD_AI, next);
    }
    return next;
}

// Pops an actor; the script passes -1 for its own. maybeNull says that the script may pass 0, the result is the same without it.
CActor* ts_PopActor(ts_Actor* ts, int thread, int maybeNull)
{
    CActor* actor = (CActor*)ts_PopInt(ts, thread);
    if (maybeNull && actor == 0) return 0;
    if (actor == (CActor*)-1) actor = (CActor*)ts_GetActor(ts);
    return actor;
}
}
