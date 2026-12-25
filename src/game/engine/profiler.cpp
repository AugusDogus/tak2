// The millisecond timer with the average frame time, and the profiler: named sections of the frame that are timed
// over the last 15 frames and drawn as bars.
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
    kTimedFrames = 15,              // length of gFrameStartTimes and of ProfilerSection::ticks
    kHistoryFrames = 100,           // length of ProfilerSection::history
    kMinSections = PROFILE_DBL_PARSE + 1,
    kSectionColors = 6
};

extern "C" {
extern S32 gTimerNeverStarted;            // the timer has never been started
extern S32 gNextFrameStart;            // next entry of gFrameStartTimes
extern long long gTimerStart;      // start of the timer, in ticks
extern U32 gFirstTimerStart;            // milliseconds at the first start, never read
extern U32 gFrameStartTimes[kTimedFrames];  // times of the last frames, in milliseconds

extern GP(S32) gProfilerOrder;        // the sections in the order of their registration
extern S32 gProfilerCapacity;            // sections allocated
extern S32 gProfilerSectionEnd;            // highest registered section + 1
extern S32 gProfilerFrame;            // current entry of ProfilerSection::ticks
extern S32 gProfilerHistoryPos;            // next entry of ProfilerSection::history
extern S32 gProfilerHistoryFull;            // the history has been filled once, never read
extern S32 gProfilerLegendChanged;            // sections were added since the legend was printed
extern S32 gProfilerSectionCount;            // sections registered

extern U32 kProfilerColors[kSectionColors];                // colours of the bars, RGBA
extern GP(const char) kProfilerColorNames[kSectionColors];     // and their names

// Starts the timer at 0.
void Timer__Init() {
    long long ticks = OSGetTime();
    gTimerLo_A = ticks;
    gTimerStart = ticks;
    U32 now = Timer__GetMilliseconds();
    gLastTime = now;
    if (gTimerNeverStarted) {
        gFirstTimerStart = now;
        gTimerNeverStarted = 0;
    }
    gNextFrameStart = 0;
    for (int i = 0; i < kTimedFrames; i++) gFrameStartTimes[i] = now;
}

// The end of the timer: nothing to do.
void Timer__Shutdown() {}

// Milliseconds since the start of the timer, or the recorded time during a playback.
unsigned Timer__GetMilliseconds() {
    if (gUseRecordedTime) return gRecordedTime;
    long long ticks = OSGetTime();
    gTimerLo_A = ticks;
    unsigned long long ms = (unsigned long long)(ticks - gTimerStart) / (OS_TIMER_CLOCK / 1000);
    gLastTime = ms;
    return ms;
}

// Once per frame: averages the frame time over the last 15 frames.
void Timer__UpdateFrameDelta() {
    U32 now = Timer__GetMilliseconds();
    int i = gNextFrameStart;
    float seconds = (float)(now - gFrameStartTimes[i]) * (1.0f / (1000 * kTimedFrames));
    gSecPerTick = seconds;
    if (seconds > 0.1f) gSecPerTick = 0.1f;
    gFrameStartTimes[i] = now;
    gNextFrameStart = i + 1;
    if (gNextFrameStart == kTimedFrames) gNextFrameStart = 0;
}

// `sections` is the number of sections to make room for. With 0 there is no profiler: nothing can be registered or timed.
void Profiler__Init(unsigned sections) {
    if (!sections) return;
    if (sections < kMinSections) gProfilerCapacity = kMinSections;
    else gProfilerCapacity = sections;
    gProfilerRecords = (ProfilerSection*)MemAlloc(gProfilerCapacity * sizeof(ProfilerSection), 8);
    memset(gProfilerRecords, 0, gProfilerCapacity * sizeof(ProfilerSection));
    gProfilerOrder = (S32*)MemAlloc(gProfilerCapacity * sizeof(S32), 8);
    gProfilerSectionCount = 0;
    gProfilerRunning = 0;
    gProfilerLegendChanged = 0;
    gProfilerFrame = 0;
    gProfilerHistoryPos = 0;
    gProfilerHistoryFull = 0;
    Profiler__InitTimingBars();
}

// Forgets all times and all sections but the standard ones.
void Profiler__Reset() {
    memset(gProfilerRecords, 0, gProfilerCapacity * sizeof(ProfilerSection));
    gProfilerSectionCount = 0;
    gProfilerRunning = 0;
    gProfilerLegendChanged = 0;
    gProfilerFrame = 0;
    gProfilerHistoryPos = 0;
    gProfilerHistoryFull = 0;
    Profiler__InitTimingBars();
}

// Registers the standard sections.
void Profiler__InitTimingBars() {
    gProfilerSectionEnd = 0;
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
    if (gProfilerOrder) {
        MemFree(gProfilerOrder);
        gProfilerOrder = 0;
    }
}

// Once per frame: prints the legend of the bars if sections were added, files the times of the finished frame in the
// history and starts the next one.
void Profiler__Print() {
    int i;
    if (!gProfilerRecords) return;
    if (gProfilerLegendChanged) {
        DebugPrintf("Profiler timing bars:\n");
        CmdCon__Print(gConsole, "Profiler timing bars:");
        for (i = 0; i < gProfilerSectionCount; i++) {
            DebugPrintf("   %s: %s\n", kProfilerColorNames[i % kSectionColors], gProfilerRecords[gProfilerOrder[i]].name);
            CmdCon__Print(gConsole, "   %s: %s", kProfilerColorNames[i % kSectionColors], gProfilerRecords[gProfilerOrder[i]].name);
        }
        gProfilerLegendChanged = 0;
    }
    if (gProfilerRunning) {
        Profiler__Stop(PROFILE_ENTIRE_LOOP);
        for (i = 0; i < gProfilerSectionEnd; i++) {
            gProfilerRecords[i].history[gProfilerHistoryPos] = gProfilerRecords[i].ticks[gProfilerFrame];
        }
        gProfilerHistoryPos++;
        if (gProfilerHistoryPos >= kHistoryFrames) {
            gProfilerHistoryPos = 0;
            gProfilerHistoryFull = 1;
        }
    }
    gProfilerRunning = 1;
    gProfilerFrame++;
    if (gProfilerFrame >= kTimedFrames) gProfilerFrame = 0;
    for (i = 0; i < gProfilerSectionEnd; i++) gProfilerRecords[i].ticks[gProfilerFrame] = 0;
    gProfilerDepth = 0;
    Profiler__Start(PROFILE_ENTIRE_LOOP);
}

// Registers section `id`. Returns 0 if the id is out of range or taken.
int Profiler__SetName(int id, const char* name, int overlapping) {
    if (!gProfilerRecords) return 0;
    if (id >= gProfilerCapacity) return 0;
    if (strlen(gProfilerRecords[id].name) != 0) return 0;
    strncpy(gProfilerRecords[id].name, name, sizeof(gProfilerRecords[id].name));
    gProfilerRecords[id].overlapping = overlapping;
    gProfilerOrder[gProfilerSectionCount++] = id;
    if (id + 1 > gProfilerSectionEnd) gProfilerSectionEnd = id + 1;
    gProfilerLegendChanged = 1;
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
    gProfilerRecords[id].ticks[gProfilerFrame] += ticks;
}

// Average time of a section in milliseconds per frame, without the frame in progress.
float Profiler__ComputeSectionTime(int id) {
    if (!gProfilerRecords) return 0.0f;
    U32 sum = 0;
    U32* ticks = gProfilerRecords[id].ticks;
    for (int i = 0; i < kTimedFrames; i++) {
        if (i != gProfilerFrame) sum += ticks[i];
    }
    return (float)sum * 1000.0f / ((float)OS_TIMER_CLOCK * (float)(kTimedFrames - 1));
}

// Number of bars to draw.
int Profiler__GetSectionCount() {
    if (!gProfilerRunning) return 0;
    return gProfilerSectionCount;
}

// Colour of a bar.
U32* Profiler__GetSectionColor(int bar) {
    return &kProfilerColors[bar % kSectionColors];
}

// Length of a bar: 1 stands for 100 ms.
float Profiler__GetSectionLoad(int bar) {
    return Profiler__ComputeSectionTime(gProfilerOrder[bar]) * 0.01f;
}
}
