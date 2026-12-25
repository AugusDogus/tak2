#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H
// The "ts" animation script interpreter: compiled scripts, their threads, and the actor instance that runs them.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/animation.h"
#include "game/model.h"

class CActor;
struct ts_Actor;

// Script time runs at 300 ticks per second, 10 for each animation frame.
enum { kScriptTicksPerSecond = 300 };

// Type tag of a script stack slot or variable (names are descriptive).
enum ts_Type {
    TS_NONE = 0,
    TS_INT = 1,
    TS_FLOAT = 2,
    TS_STRING = 3,        // points into the script or to static text, never freed
    TS_TEMP_STRING = 4,   // heap string: whoever pops it frees it
    TS_HEAP_STRING = 5,   // heap string owned by a variable
    TS_SAVED_ACTOR = 6,   // only in save data: an actor pointer replaced by the actor's save id
    TS_SAVED_OBJECT = 7   // only in save data: a database object replaced by its linked value
};

// Thread numbers; the names Anim, Anim2, Anim3 and AI are in the binary (0x803A92E0).
enum ts_ThreadId {
    TS_THREAD_ANIM = 0,
    TS_THREAD_ANIM2 = 1,
    TS_THREAD_ANIM3 = 2,
    TS_THREAD_AI = 3,
    TS_THREAD_COUNT = 4
};

// ts_Thread::flags
enum {
    TS_TRACE = 0x01,      // print each address that is processed
    TS_STARTED = 0x02,    // set for the animation threads and when the AI thread is run
    TS_TRACE2 = 0x04,     // traces like TS_TRACE
    TS_PAUSED = 0x08      // ts_Advance does nothing
};

typedef void (*ts_NativeFn)(ts_Actor* ts, int thread, int arg);

// Reference from a script to a native function, resolved by name hash when a thread is created.
struct ts_Import {
    S32 nameHash;
    S32 unk_4;
};

// Declaration of a script variable.
struct ts_VarDef {
    S32 nameHash;
    S32 unk_4;
    S32 unk_8;
    F32 initial;          // 0x0C, holds an integer or a string address for the other types
    S32 type;             // 0x10, ts_Type
};

// Compiled script (database types 0x25 and 0x26). The loader turns the offsets into pointers.
struct ts_Script {
    U32 magic;            // 0xFEEDBEEF
    S32 stackSize;        // 0x04
    S32 callDepth;        // 0x08
    U32 codeSize;         // 0x0C, in bytes
    S32 importCount;      // 0x10
    U32 varCount;         // 0x14
    U32 stringCount;      // 0x18
    U32 labelCount;       // 0x1C
    GP(S32) code;         // 0x20, starts with the table of entry offsets
    GP(ts_Import) imports; // 0x24
    GP(ts_VarDef) vars;   // 0x28
    GP(S32) strings;      // 0x2C, addresses into stringText
    GP(char) stringText;  // 0x30
    GP(U32) labels;       // 0x34
    GP(char) labelText;   // 0x38, when present every opcode is followed by one debug word
};

// One running script (name is descriptive).
struct ts_Thread {
    U32 magic;            // 0xBEEFFEED
    U8 flags;             // 0x04
    S8 saved;             // 0x05, non-zero: written to and read from save data
    S8 preRestoreEntry;   // 0x06, entry called before the state is restored, -1 for none
    S8 postRestoreEntry;  // 0x07, entry called after the state is restored, -1 for none
    S8 sp;                // 0x08, index of the top slot, -1 when empty
    S8 callSp;            // 0x09
    S16 label;            // 0x0A, current script id: entry in the high byte, sub-action in the low byte
    GP(S32) pc;           // 0x0C, null when the thread is not running
    S32 ticksLeft;        // 0x10
    S32 condition;        // 0x14, result of the last compare or test
    S32 source;           // 0x18, database object of the script file
    GP(ts_Script) script; // 0x1C
    GP(S32) natives;      // 0x20, address of each imported function
    GP(S32) nativeArgs;   // 0x24
    GP(F32) vars;         // 0x28
    GP(U8) varTypes;      // 0x2C
    GP(F32) stack;        // 0x30
    GP(U8) stackTypes;    // 0x34
    GP(S32) callStack;    // 0x38
    S32 stateSize;        // 0x3C, bytes at state: variables, stacks and their types
    S32 stringSize;       // 0x40, bytes of heap strings in the last save
    GP(char) state;       // 0x44

    float PopFloat() { return stack[sp--]; }
    int PopInt() { return *(S32*)&stack[sp--]; }
    // A push that writes the value first, as the push opcodes do.
    void Push(float v, int type) { sp++; stack[sp] = v; stackTypes[sp] = type; }
    void PushType(int type) { sp++; stackTypes[sp] = type; }
    // The arithmetic opcodes work on addresses of slots.
    F32* Pop() { F32* q = &stack[sp]; sp--; return q; }
    F32* Top() { return &stack[sp]; }
    void SetType(int type) { stackTypes[sp] = type; }
};
SIZE_CHECK(ts_Import, 0x8);
SIZE_CHECK(ts_VarDef, 0x14);
SIZE_CHECK(ts_Script, 0x3C);
SIZE_CHECK(ts_Thread, 0x48);
OFFSET_CHECK(ts_Thread, label, 0xA);
OFFSET_CHECK(ts_Thread, script, 0x1C);
OFFSET_CHECK(ts_Thread, stack, 0x30);

// Script and animation instance of an actor (original name, from a string).
struct ts_Actor : public Instance {
    InstanceInfo actorInfo;       // 0xB0, Instance::info points here
    GP(ts_Thread) threads[TS_THREAD_COUNT]; // 0xF0
    GP(ts_Actor) self;            // 0x100
    U32 scriptFlags;              // 0x104, set and tested by script opcodes; 0x20000000: ts_StartScript does nothing
    AnimPlayer players[4];        // 0x108
    GP(AnimMixerEntry) mixerEntries[4]; // 0x158, one for each player
    GP(AnimationTable) animations; // 0x168, the active one of animationSlots
    GP(AnimationTable) animationSlots[2]; // 0x16C
    GP(AnimMixer) mixer;          // 0x174
    S32 startedAnim[4];           // 0x178, arguments of the last animation started on each player
    S32 startedFlags[4];          // 0x188
    S32 startedFrame[4];          // 0x198
    ModelRef modelSlots[3];       // 0x1A8
    S32 modelSlotState[3];        // 0x1C0

    const char* Name() const { return actorInfo.name; }
    // Address of a script offset; the offset itself when the thread does not exist.
    U32 CodeAddress(int thread, U32 offset) {
        ts_Thread* t = threads[thread];
        if (t) return (U32)PORT_ADDR(t->script->code) + offset;
        return offset;
    }
};
SIZE_CHECK(ts_Actor, 0x1CC);
OFFSET_CHECK(ts_Actor, actorInfo, 0xB0);
OFFSET_CHECK(ts_Actor, threads, 0xF0);
OFFSET_CHECK(ts_Actor, scriptFlags, 0x104);
OFFSET_CHECK(ts_Actor, players, 0x108);
OFFSET_CHECK(ts_Actor, mixer, 0x174);
OFFSET_CHECK(ts_Actor, modelSlots, 0x1A8);

// Interpreter entry: returns 1 to stop until the next tick, 0 to go on. pc points after the opcode.
typedef int (*ts_OpcodeFn)(ts_Actor* ts, int thread, S32** pc);

// Native functions by name hash, filled by ts_RegisterNative.
struct ts_NativeEntry {
    S32 nameHash;
    S32 arg;
    S32 fn;               // address of a ts_NativeFn
};
struct ts_NativeTable {
    S32 count;
    ts_NativeEntry entries[1100];
};
SIZE_CHECK(ts_NativeTable, 0x3394);

// Bytes allocated by script threads, by use.
struct ts_MemoryStats {
    S32 threads;
    S32 natives;
    S32 nativeArgs;
    S32 vars;
    S32 stacks;
    S32 callStacks;
    S32 total;
};

// Source of the save ids of actors.
struct IdGenerator {
    S32 first;
    S32 next;
    S32 enabled;          // 0x08, otherwise every id is 0x7FFFFFFF
    S32 initialised;      // 0x0C
};
SIZE_CHECK(IdGenerator, 0x10);

extern "C" {
extern ts_NativeTable gNativeTable;
extern IdGenerator gScriptSystem;
extern ts_OpcodeFn lbl_803A9094[140];     // opcode handlers
extern ts_MemoryStats lbl_803A92C4;
extern F32 lbl_803D5C18[200];             // copy of the variables while they are written to save data
extern GFN(int, lbl_80405840, (CActor*)); // true for an actor that must not be saved by reference
}

#endif
