// The millisecond timer with the average frame time, and the profiler: named sections of the frame that are timed
// over the last 15 frames and drawn as bars.
#define OWNS_801BC4C0
#include "game/functions.h"
#include "game/engine.h"
#include "game/heap.h"
#include "game/variables.h"

// Start of the main memory, filled in by the console.
struct OSBootInfo {
    char unk_00[0xF8];
    U32 busClock;                   // 0xF8, in Hz
};
#define OS_TIMER_CLOCK (((OSBootInfo*)0x80000000)->busClock / 4)    // ticks of OSGetTime per second

enum {
    kTimedFrames = 15,              // length of lbl_803D49B8 and of ProfilerSection::ticks
    kHistoryFrames = 100,           // length of ProfilerSection::history
    kMinSections = PROFILE_DBL_PARSE + 1,
    kSectionColors = 6
};

extern "C" {
extern S32 lbl_8040564C;            // a recording is played back: the time is lbl_80405650
extern S32 lbl_80405650;            // milliseconds, from the recording
extern F32 gSecPerTick;             // average length of a frame in seconds, at most 0.1
extern U32 lbl_80405658;            // result of the last Timer__GetMilliseconds
extern S32 lbl_8040567C;            // the timer has never been started
extern S32 lbl_80405F44;            // next entry of lbl_803D49B8
extern long long lbl_80405F58;      // start of the timer, in ticks
extern U32 lbl_80405F60;            // milliseconds at the first start, never read
extern U32 lbl_803D49B8[kTimedFrames];  // times of the last frames, in milliseconds

extern GP(S32) lbl_80405660;        // the sections in the order of their registration
extern S32 lbl_80405664;            // sections allocated
extern S32 lbl_80405668;            // highest registered section + 1
extern S32 lbl_8040566C;            // current entry of ProfilerSection::ticks
extern S32 lbl_80405670;            // next entry of ProfilerSection::history
extern S32 lbl_80405674;            // the history has been filled once, never read
extern S32 lbl_80405678;            // sections were added since the legend was printed
extern S32 lbl_80405F64;            // sections registered

extern U32 lbl_803A6B1C[kSectionColors];                // colours of the bars, RGBA
extern GP(const char) lbl_803A6B34[kSectionColors];     // and their names

long long OSGetTime();
void Profiler__InitTimingBars();
int Profiler__SetName(int id, const char* name, int overlapping);
void Profiler__Start(int id);
void Profiler__Stop(int id);
void Profiler__AccumulateSection(int id);

// Starts the timer at 0.
void Timer__Init() {
    long long ticks = OSGetTime();
    gTimerLo_A = ticks;
    lbl_80405F58 = ticks;
    U32 now = Timer__GetMilliseconds();
    lbl_80405658 = now;
    if (lbl_8040567C) {
        lbl_80405F60 = now;
        lbl_8040567C = 0;
    }
    lbl_80405F44 = 0;
    for (int i = 0; i < kTimedFrames; i++) lbl_803D49B8[i] = now;
}

// The end of the timer: nothing to do.
void Timer__Shutdown() {}

// Milliseconds since the start of the timer, or the recorded time during a playback.
unsigned Timer__GetMilliseconds() {
    if (lbl_8040564C) return lbl_80405650;
    long long ticks = OSGetTime();
    gTimerLo_A = ticks;
    unsigned long long ms = (unsigned long long)(ticks - lbl_80405F58) / (OS_TIMER_CLOCK / 1000);
    lbl_80405658 = ms;
    return ms;
}

// Once per frame: averages the frame time over the last 15 frames.
void Timer__UpdateFrameDelta() {
    U32 now = Timer__GetMilliseconds();
    int i = lbl_80405F44;
    float seconds = (float)(now - lbl_803D49B8[i]) * (1.0f / (1000 * kTimedFrames));
    gSecPerTick = seconds;
    if (seconds > 0.1f) gSecPerTick = 0.1f;
    lbl_803D49B8[i] = now;
    lbl_80405F44 = i + 1;
    if (lbl_80405F44 == kTimedFrames) lbl_80405F44 = 0;
}

// `sections` is the number of sections to make room for. With 0 there is no profiler: nothing can be registered or timed.
void Profiler__Init(unsigned sections) {
    if (!sections) return;
    if (sections < kMinSections) lbl_80405664 = kMinSections;
    else lbl_80405664 = sections;
    gProfilerRecords = (ProfilerSection*)MemAlloc(lbl_80405664 * sizeof(ProfilerSection), 8);
    memset(gProfilerRecords, 0, lbl_80405664 * sizeof(ProfilerSection));
    lbl_80405660 = (S32*)MemAlloc(lbl_80405664 * sizeof(S32), 8);
    lbl_80405F64 = 0;
    gProfilerRunning = 0;
    lbl_80405678 = 0;
    lbl_8040566C = 0;
    lbl_80405670 = 0;
    lbl_80405674 = 0;
    Profiler__InitTimingBars();
}

// Forgets all times and all sections but the standard ones.
void Profiler__Reset() {
    memset(gProfilerRecords, 0, lbl_80405664 * sizeof(ProfilerSection));
    lbl_80405F64 = 0;
    gProfilerRunning = 0;
    lbl_80405678 = 0;
    lbl_8040566C = 0;
    lbl_80405670 = 0;
    lbl_80405674 = 0;
    Profiler__InitTimingBars();
}

// Registers the standard sections.
void Profiler__InitTimingBars() {
    lbl_80405668 = 0;
    Profiler__SetName(PROFILE_ENTIRE_LOOP, "Entire loop", 1);
    Profiler__SetName(PROFILE_RENDER_ASYNC, "Render Async", 0);
    Profiler__SetName(PROFILE_VSYNC, "Vsync", 0);
    Profiler__SetName(PROFILE_RENDER_IMMEDIATE, "Render (immediate)", 0);
    Profiler__SetName(PROFILE_COLLISION_TESTS, "Collision tests", 0);
    Profiler__SetName(PROFILE_SPRITE_RENDER, "Sprite Render", 0);
    Profiler__SetName(PROFILE_PARTICLE_RENDER, "Particle Render", 0);
    Profiler__SetName(PROFILE_WALK_SCENE_TREE, "Walk scene tree", 0);
    Profiler__SetName(PROFILE_RENDER_BUCKETS, "Render buckets", 0);
    Profiler__SetName(PROFILE_RENDER_SHADOWS, "Render shadows", 0);
    Profiler__SetName(PROFILE_CREATE_SHADOWS, "Create shadows", 0);
    Profiler__SetName(PROFILE_MASTER_LIST, "Master list", 0);
    Profiler__SetName(PROFILE_COPY_BONES, "Copy bones", 0);
    Profiler__SetName(PROFILE_MOTION_PROCESSING, "Motion Processing", 0);
    Profiler__SetName(PROFILE_SCRIPT_PROCESSING, "Script Processing", 0);
    Profiler__SetName(PROFILE_ANIMATED_HEIGHT_FIELDS, "Animated height fields", 0);
    Profiler__SetName(PROFILE_FILE_LOAD, "File load", 0);
    Profiler__SetName(PROFILE_DBL_PARSE, "DBL parse", 0);
}

// Frees the profiler.
void Profiler__Shutdown() {
    if (gProfilerRecords) {
        MemFree(gProfilerRecords);
        gProfilerRecords = 0;
    }
    if (lbl_80405660) {
        MemFree(lbl_80405660);
        lbl_80405660 = 0;
    }
}

// Once per frame: prints the legend of the bars if sections were added, files the times of the finished frame in the
// history and starts the next one.
void Profiler__Print() {
    int i;
    if (!gProfilerRecords) return;
    if (lbl_80405678) {
        DebugPrintf("Profiler timing bars:\n");
        CmdCon__Print(gConsole, "Profiler timing bars:");
        for (i = 0; i < lbl_80405F64; i++) {
            DebugPrintf("   %s: %s\n", lbl_803A6B34[i % kSectionColors], gProfilerRecords[lbl_80405660[i]].name);
            CmdCon__Print(gConsole, "   %s: %s", lbl_803A6B34[i % kSectionColors], gProfilerRecords[lbl_80405660[i]].name);
        }
        lbl_80405678 = 0;
    }
    if (gProfilerRunning) {
        Profiler__Stop(PROFILE_ENTIRE_LOOP);
        for (i = 0; i < lbl_80405668; i++) {
            gProfilerRecords[i].history[lbl_80405670] = gProfilerRecords[i].ticks[lbl_8040566C];
        }
        lbl_80405670++;
        if (lbl_80405670 >= kHistoryFrames) {
            lbl_80405670 = 0;
            lbl_80405674 = 1;
        }
    }
    gProfilerRunning = 1;
    lbl_8040566C++;
    if (lbl_8040566C >= kTimedFrames) lbl_8040566C = 0;
    for (i = 0; i < lbl_80405668; i++) gProfilerRecords[i].ticks[lbl_8040566C] = 0;
    gProfilerDepth = 0;
    Profiler__Start(PROFILE_ENTIRE_LOOP);
}

// Registers section `id`. Returns 0 if the id is out of range or taken.
int Profiler__SetName(int id, const char* name, int overlapping) {
    if (!gProfilerRecords) return 0;
    if (id >= lbl_80405664) return 0;
    if (strlen(gProfilerRecords[id].name) != 0) return 0;
    strncpy(gProfilerRecords[id].name, name, sizeof(gProfilerRecords[id].name));
    gProfilerRecords[id].overlapping = overlapping;
    lbl_80405660[lbl_80405F64++] = id;
    if (id + 1 > lbl_80405668) lbl_80405668 = id + 1;
    lbl_80405678 = 1;
    return 1;
}

// Starts timing section `id` (-1: none). The section that was running pauses until Profiler__Stop, unless `id` is an
// overlapping one.
void Profiler__Start(int id) {
    if (!gProfilerRecords || id == -1 || !gProfilerRunning) return;
    Timer__GetMilliseconds();
    if (gProfilerRecords[id].overlapping == 1) {
        gProfilerRecords[id].start = gTimerLo_A;
        return;
    }
    if (gProfilerDepth > 0) Profiler__AccumulateSection(gProfilerStack[gProfilerDepth - 1]);
    gProfilerStack[gProfilerDepth++] = id;
    gProfilerRecords[id].start = gTimerLo_A;
}

// Stops timing section `id` and resumes the one it interrupted.
void Profiler__Stop(int id) {
    if (!gProfilerRecords || id == -1 || !gProfilerRunning) return;
    Timer__GetMilliseconds();
    Profiler__AccumulateSection(id);
    if (gProfilerRecords[id].overlapping != 1) {
        gProfilerDepth--;
        if (gProfilerDepth > 0) gProfilerRecords[gProfilerStack[gProfilerDepth - 1]].start = gTimerLo_A;
    }
}

// Adds the time since the start of the section to the current frame.
void Profiler__AccumulateSection(int id) {
    int ticks = (S32)gTimerLo_A - (S32)gProfilerRecords[id].start;
    if (ticks < 0) ticks = 0;
    gProfilerRecords[id].ticks[lbl_8040566C] += ticks;
}

// Average time of a section in milliseconds per frame, without the frame in progress.
float Profiler__ComputeSectionTime(int id) {
    if (!gProfilerRecords) return 0.0f;
    U32 sum = 0;
    U32* ticks = gProfilerRecords[id].ticks;
    for (int i = 0; i < kTimedFrames; i++) {
        if (i != lbl_8040566C) sum += ticks[i];
    }
    return (float)sum * 1000.0f / ((float)OS_TIMER_CLOCK * (float)(kTimedFrames - 1));
}

// Number of bars to draw.
int Profiler__GetSectionCount() {
    if (!gProfilerRunning) return 0;
    return lbl_80405F64;
}

// Colour of a bar.
U32* Profiler__GetSectionColor(int bar) {
    return &lbl_803A6B1C[bar % kSectionColors];
}

// Length of a bar: 1 stands for 100 ms.
float Profiler__GetSectionLoad(int bar) {
    return Profiler__ComputeSectionTime(lbl_80405660[bar]) * 0.01f;
}
}
