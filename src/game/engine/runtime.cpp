// Start and end of the runtime: memory heaps, files, tasks and the profiler, with the settings for them.
#include "game/functions.h"
#include "game/heap.h"

RuntimeInfo gRuntimeInfo = {
    40 * 1024 * 1024,               // heapSize
    200,                            // heapHandles
    0, 0, 0, 0, 0, 0,
    1,                              // messageBufferValue
    1,                              // unusedValue
    1,                              // openFiles
    8,                              // archives
    32,                             // tasks
    50,                             // profilerSections
    kRuntimeStopped
};

S16 gUnusedAppValue;                // never read
static S32 sUnusedState;            // nothing uses it

extern "C" {
extern void* const kVirtualHeapBase;
extern const S32 kVirtualHeapSize;
extern const S32 kVirtualHeapCache;
void* OSGetArenaLo();
void* OSGetArenaHi();
void OSSetArenaLo(void* start);

void App__SetUnusedValue(int value) { gUnusedAppValue = value; }

int App__InitializeRuntime() {
    if (gRuntimeInfo.state == (int)kRuntimeRunning) return 1;
    gRuntimeInfo.state = kRuntimeRunning;
    if (!MemInit()) return 0;
    Debug__InitializeMessageBuffer(gRuntimeInfo.messageBufferValue, 1);
    App__SetUnusedValue(gRuntimeInfo.unusedValue);
    int archives = gRuntimeInfo.archives;
    int streams = gRuntimeInfo.openFiles;
    FileStream__InitializePools(archives, streams, Platform__GetFileSearchOrder(gEngine));
    FileHandle__InitializePool(gRuntimeInfo.openFiles);
    Task__InitializePool(gRuntimeInfo.tasks);
    Timer__Init();
    Profiler__Init(gRuntimeInfo.profilerSections);
    return 1;
}

// Creates the main heap in all of the memory that is still free, and a second heap in virtual memory.
int MemInit() {
    int exists = gRuntimeInfo.mainHeap != 0;
    if (exists) return 1;
    gRuntimeInfo.heapBase = OSGetArenaLo();
    void* arenaEnd = OSGetArenaHi();
    gRuntimeInfo.heapSize = (char*)arenaEnd - (char*)gRuntimeInfo.heapBase;
    OSSetArenaLo(arenaEnd);
    MemHeap__InitializeSystem();
    MemHeap* heap = MemPool__Create((unsigned)gRuntimeInfo.heapBase, gRuntimeInfo.heapSize, 0, "MAIN",
                                   gRuntimeInfo.heapHandles, 0, gRuntimeInfo.mainHeapPools);
    gRuntimeInfo.heapReady = 1;
    gRuntimeInfo.mainHeap = heap;
    MemPool__SetCurrent(gRuntimeInfo.mainHeap);
    void* virtualBase = kVirtualHeapBase;
    int virtualSize = kVirtualHeapSize;
    VMAlloc(virtualBase, virtualSize);
    gRuntimeInfo.virtualHeap = MemPool__Create((unsigned)virtualBase, virtualSize, 0, "VIRTUAL", 0xC00, 1,
                                           gRuntimeInfo.virtualHeapPools);
    char* base = (char*)gRuntimeInfo.heapBase;
    unsigned size = gRuntimeInfo.heapSize;
    char* last = base + size - 1;
    int handles = gRuntimeInfo.heapHandles;
    DebugPrintf("Layers heap: 0x%08x to 0x%08x, %d bytes, %d handles, %d bytes available for malloc\n", base, last, size,
                handles, MemHeap__GetSize(gRuntimeInfo.mainHeap));
    return 1;
}

void App__ResetRuntime() {
    Profiler__Reset();
    Task__KillAll();
}

void App__ShutdownRuntime() {
    gRuntimeInfo.state = kRuntimeStopped;
    Profiler__Shutdown();
    Timer__Shutdown();
    Task__ShutdownPool();
    FileStream__ShutdownPools();
    if (gRuntimeInfo.heapBase) {
        free(gRuntimeInfo.heapBase);
        gRuntimeInfo.heapBase = 0;
    }
    gRuntimeInfo.mainHeap = 0;
}

void App__SetHeapSize(int size) { gRuntimeInfo.heapSize = size; }

void App__SetHeapHandles(int handles) { gRuntimeInfo.heapHandles = handles; }

void App__SetMainHeapPools(const void* pools) { gRuntimeInfo.mainHeapPools = pools; }

void App__SetVirtualHeapPools(const void* pools) { gRuntimeInfo.virtualHeapPools = pools; }

void App__SetMaxOpenFiles(int files) { gRuntimeInfo.openFiles = files; }

// Has no effect: MemHeap__Check is empty.
int App__CheckMemoryHeaps() {
    if (gRuntimeInfo.virtualHeap) MemHeap__Check(gRuntimeInfo.virtualHeap);
    if (gRuntimeInfo.mainHeap) MemHeap__Check(gRuntimeInfo.mainHeap);
    return 1;
}

// Always 1, because MemHeap__IsValid returns 1 for any heap.
int App__HasMemoryHeaps() {
    int ok = 1;
    if (gRuntimeInfo.mainHeap) ok = MemHeap__IsValid(gRuntimeInfo.mainHeap);
    if (gRuntimeInfo.virtualHeap && gRuntimeInfo.virtualHeap != gRuntimeInfo.mainHeap) {
        int virtualOk = MemHeap__IsValid(gRuntimeInfo.virtualHeap);
        ok = (ok != 0) & (virtualOk != 0);
    }
    return ok;
}

// Statistics of the main heap. The number of used blocks is always 0.
void MainHeap__GetStats(S32* outFreeBytes, S32* outFreeBlocks, S32* outUsedBytes, S32* outUsedBlocks) {
    MemHeap__GetStats(gRuntimeInfo.mainHeap, outFreeBytes, outFreeBlocks, outUsedBytes, outUsedBlocks);
}

// Whether the main heap keeps track of its low-water mark.
int MainHeap__IsLowWaterTracked() { return MemHeap__IsLowWaterTracked(gRuntimeInfo.mainHeap); }

// Forgets the low-water mark of the main heap.
void MainHeap__ResetLowWaterMark() { MemHeap__ResetLowWaterMark(gRuntimeInfo.mainHeap); }

// Fewest free bytes and most used bytes of the main heap so far. Either result may be 0.
int MainHeap__GetLowWaterMark(S32* leastFree, S32* mostUsed) {
    return MemHeap__GetLowWaterMark(gRuntimeInfo.mainHeap, leastFree, mostUsed);
}

int MainHeap__GetSize() { return MemHeap__GetSize(gRuntimeInfo.mainHeap); }
}

// The virtual memory, which is in the auxiliary RAM.
void* const kVirtualHeapBase = (void*)0x7E000000;
const S32 kVirtualHeapSize = 12 * 1024 * 1024;
const S32 kVirtualHeapCache = 0x180000;     // main memory that holds its pages
