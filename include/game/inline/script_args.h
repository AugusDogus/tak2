#ifndef GAME_INLINE_SCRIPT_ARGS_H
#define GAME_INLINE_SCRIPT_ARGS_H
// Arguments and results of the functions that scripts call. The last argument is on top of the stack.
#include "game/functions.h"
#include "game/actor.h"
#include "game/floater.h"
#include "game/script.h"
#include "game/simple.h"

// The actor that the script runs on.
static inline CActor* SelfActor(ts_Actor* ts) { return ts->actorInfo.actor; }
static inline CSimple* SelfSimple(ts_Actor* ts) { return (CSimple*)(CActor*)ts->actorInfo.actor; }
static inline CFloater* SelfFloater(ts_Actor* ts) { return (CFloater*)(CActor*)ts->actorInfo.actor; }
static inline CMover* SelfMover(ts_Actor* ts) { return (CMover*)(CActor*)ts->actorInfo.actor; }

static inline CSimple* PopSimple(ts_Actor* ts, int thread) { return (CSimple*)ts_PopActor(ts, thread, 0); }
static inline CFloater* PopFloater(ts_Actor* ts, int thread) { return (CFloater*)ts_PopActor(ts, thread, 0); }
static inline CMover* PopMover(ts_Actor* ts, int thread) { return (CMover*)ts_PopActor(ts, thread, 0); }

static inline void PopVector(ts_Actor* ts, int thread, Vec3f& v)
{
    v.z = ts_PopFloat(ts, thread);
    v.y = ts_PopFloat(ts, thread);
    v.x = ts_PopFloat(ts, thread);
}

static inline void PushVector(ts_Actor* ts, int thread, const Vec3f& v)
{
    ts_PushFloat(ts, thread, v.x);
    ts_PushFloat(ts, thread, v.y);
    ts_PushFloat(ts, thread, v.z);
}

// Frees a string from ts_PopString.
static inline void FreeString(char* text, int owned) { if (owned && text) delete[] text; }
#endif
