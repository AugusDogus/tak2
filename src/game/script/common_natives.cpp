// Script natives for every actor: debug prints, place, speed and current action of the actor itself and of others, pointers.
#define OWNS_801DE334
#include "game/functions.h"
#include "game/actor.h"
#include "game/engine.h"
#include "game/model.h"
#include "game/script.h"
#include "game/simple.h"

extern "C" {

// The retail game prints nothing: these natives only take their arguments off the stack.
void ScriptPrint(ts_Actor* ts, int thread) {
    int owned;
    char* text = ts_PopString(ts, thread, &owned);
    if (owned && text) delete[] text;
}

void ScriptPrintInt(ts_Actor* ts, int thread) {
    int owned;
    ts_PopInt(ts, thread);
    char* text = ts_PopString(ts, thread, &owned);
    if (owned && text) delete[] text;
}

void ScriptPrintFloat(ts_Actor* ts, int thread) {
    int owned;
    ts_PopFloat(ts, thread);
    char* text = ts_PopString(ts, thread, &owned);
    if (owned && text) delete[] text;
}

// Frees both strings or none, by the owned flag of `text`.
void ScriptPrintString(ts_Actor* ts, int thread) {
    int owned;
    char* value = ts_PopString(ts, thread, &owned);
    char* text = ts_PopString(ts, thread, &owned);
    if (owned) {
        if (text) delete[] text;
        if (value) delete[] value;
    }
}

void ScriptPrintConsole(ts_Actor* ts, int thread) {
    int owned;
    char* text = ts_PopString(ts, thread, &owned);
    if (owned && text) delete[] text;
}

void ScriptPrintIntConsole(ts_Actor* ts, int thread) {
    int owned;
    ts_PopInt(ts, thread);
    char* text = ts_PopString(ts, thread, &owned);
    if (owned && text) delete[] text;
}

void ScriptPrintFloatConsole(ts_Actor* ts, int thread) {
    int owned;
    ts_PopFloat(ts, thread);
    char* text = ts_PopString(ts, thread, &owned);
    if (owned && text) delete[] text;
}

// Frees both strings or none, by the owned flag of `text`.
void ScriptPrintStringConsole(ts_Actor* ts, int thread) {
    int owned;
    char* value = ts_PopString(ts, thread, &owned);
    char* text = ts_PopString(ts, thread, &owned);
    if (owned) {
        if (text) delete[] text;
        if (value) delete[] value;
    }
}

void ScriptAssertFalse(ts_Actor* ts, int thread) {
    int owned;
    char* text = ts_PopString(ts, thread, &owned);
    if (owned && text) delete[] text;
}

// The position of the model instance, not CActor::pos. Leaves z on top of the stack.
void GetPosition(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, ts->mtx.m[3][0]);
    ts_PushFloat(ts, thread, ts->mtx.m[3][1]);
    ts_PushFloat(ts, thread, ts->mtx.m[3][2]);
}

void GetPositionPointer(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)&ts->actorInfo.actor->pos); }

void GetYRotation(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, ((CSimple*)ts->actorInfo.actor)->angles.y); }

void GetYRotationActor(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, ((CSimple*)ts_PopActor(ts, thread, 0))->angles.y);
}

void GetDistanceSquared(ts_Actor* ts, int thread) {
    Segment s;
    Vec3f* a = &s.a;
    s.b.z = ts_PopFloat(ts, thread);
    s.b.y = ts_PopFloat(ts, thread);
    s.b.x = ts_PopFloat(ts, thread);
    a->z = ts_PopFloat(ts, thread);
    a->y = ts_PopFloat(ts, thread);
    s.a.x = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, LenSq((s.b.Ref() - *a).Ref()));
}

void GetVelocity(ts_Actor* ts, int thread) {
    Vec3f* vel = &ts->actorInfo.actor->vel;
    ts_PushFloat(ts, thread, vel->x);
    ts_PushFloat(ts, thread, vel->y);
    ts_PushFloat(ts, thread, vel->z);
}

void GetVelocityPointer(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)&ts->actorInfo.actor->vel); }

// An action is the script that the animation thread runs, with the sub-action in the low byte.
void GetAction(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, ts->threads[TS_THREAD_ANIM]->label); }

// The action of any thread (ts_ThreadId).
void GetSecondaryAction(ts_Actor* ts, int thread) {
    int other = ts_PopInt(ts, thread);
    ts_Thread* t = ts->threads[other];
    ts_PushInt(ts, thread, t->label);
}

void GetSubAction(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (U8)ts->threads[TS_THREAD_ANIM]->label); }

void GetActionNoSubAction(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, ts->threads[TS_THREAD_ANIM]->label & 0xFF00);
}

// Copies the text at an address into a string variable of the script. The variable's number arrives in a string slot.
void DeRefString(ts_Actor* ts, int thread) {
    int owned;
    char* variable = ts_PopString(ts, thread, &owned);
    const char* text = (const char*)ts_PopInt(ts, thread);
    Script__SetStringVariable(ts, thread, variable, text);
}

void StoreIntPointer(ts_Actor* ts, int thread) {
    int value = ts_PopInt(ts, thread);
    S32* p = (S32*)ts_PopInt(ts, thread);
    if (p) *p = value;
}

void StoreFloatPointer(ts_Actor* ts, int thread) {
    float value = ts_PopFloat(ts, thread);
    F32* p = (F32*)ts_PopInt(ts, thread);
    if (p) *p = value;
}

void GetGameSeconds(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, gTime.prevTime); }

void GetOtherActorAction(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, actor->ts->threads[TS_THREAD_ANIM]->label);
}

void GetOtherActorActionNoSubAction(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, actor->ts->threads[TS_THREAD_ANIM]->label & 0xFF00);
}

void GetOtherActorSubAction(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, (U8)actor->ts->threads[TS_THREAD_ANIM]->label);
}

void GetOtherActorActionFlags(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, actor->ts->scriptFlags);
}

// Frame of the animation on the first player.
void GetOtherActorFrame(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, AnimPlayer__GetFrame((char*)&actor->ts->players[0]));
}

// The actor's forward direction with the given length.
void GetOtherActorForwardVector(ts_Actor* ts, int thread) {
    Vec3f forward;
    Vec3f& r = forward;
    CActor* actor = ts_PopActor(ts, thread, 0);
    float length = ts_PopFloat(ts, thread);
    forward = actor->rot.Fwd();
    NormFast(forward);
    forward *= length;
    ts_PushFloat(ts, thread, forward.x);
    ts_PushFloat(ts, thread, r.y);
    ts_PushFloat(ts, thread, r.z);
}

void GetOtherActorVelocity(ts_Actor* ts, int thread) {
    Vec3f* vel = &ts_PopActor(ts, thread, 0)->vel;
    ts_PushFloat(ts, thread, vel->x);
    ts_PushFloat(ts, thread, vel->y);
    ts_PushFloat(ts, thread, vel->z);
}

// The result is a Bone*.
void GetOtherActorBone(ts_Actor* ts, int thread) {
    int owned;
    Bone* bone;
    CActor* actor = ts_PopActor(ts, thread, 0);
    char* name = ts_PopString(ts, thread, &owned);
    Skeleton__FindBoneByName(actor->ts->skeleton, &bone, name);
    ts_PushInt(ts, thread, (int)bone);
    if (owned && name) delete[] name;
}

}
