// Start and end of the runtime: memory heaps, files, tasks and the profiler, with the settings for them.
#include "game/functions.h"
#include "game/heap.h"

RuntimeInfo gHeapInfo = {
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
    if (gHeapInfo.state == (int)kRuntimeRunning) return 1;
    gHeapInfo.state = kRuntimeRunning;
    if (!MemInit()) return 0;
    Debug__InitializeMessageBuffer(gHeapInfo.messageBufferValue, 1);
    App__SetUnusedValue(gHeapInfo.unusedValue);
    int archives = gHeapInfo.archives;
    int streams = gHeapInfo.openFiles;
    FileStream__InitializePools(archives, streams, Platform__GetFileSearchOrder(gEngine));
    FileHandle__InitializePool(gHeapInfo.openFiles);
    Task__InitializePool(gHeapInfo.tasks);
    Timer__Init();
    Profiler__Init(gHeapInfo.profilerSections);
    return 1;
}

// Creates the main heap in all of the memory that is still free, and a second heap in virtual memory.
int MemInit() {
    int exists = gHeapInfo.mainHeap != 0;
    if (exists) return 1;
    gHeapInfo.heapBase = OSGetArenaLo();
    void* arenaEnd = OSGetArenaHi();
    gHeapInfo.heapSize = (char*)arenaEnd - (char*)gHeapInfo.heapBase;
    OSSetArenaLo(arenaEnd);
    MemHeap__InitializeSystem();
    MemHeap* heap = MemPool__Create((unsigned)gHeapInfo.heapBase, gHeapInfo.heapSize, 0, "MAIN",
                                   gHeapInfo.heapHandles, 0, gHeapInfo.mainHeapPools);
    gHeapInfo.heapReady = 1;
    gHeapInfo.mainHeap = heap;
    MemPool__SetCurrent(gHeapInfo.mainHeap);
    void* virtualBase = kVirtualHeapBase;
    int virtualSize = kVirtualHeapSize;
    VMAlloc(virtualBase, virtualSize);
    gHeapInfo.virtualHeap = MemPool__Create((unsigned)virtualBase, virtualSize, 0, "VIRTUAL", 0xC00, 1,
                                           gHeapInfo.virtualHeapPools);
    char* base = (char*)gHeapInfo.heapBase;
    unsigned size = gHeapInfo.heapSize;
    char* last = base + size - 1;
    int handles = gHeapInfo.heapHandles;
    DebugPrintf("Layers heap: 0x%08x to 0x%08x, %d bytes, %d handles, %d bytes available for malloc\n", base, last, size,
                handles, MemHeap__GetSize(gHeapInfo.mainHeap));
    return 1;
}

void App__ResetRuntime() {
    Profiler__Reset();
    Task__KillAll();
}

void App__ShutdownRuntime() {
    gHeapInfo.state = kRuntimeStopped;
    Profiler__Shutdown();
    Timer__Shutdown();
    Task__ShutdownPool();
    FileStream__ShutdownPools();
    if (gHeapInfo.heapBase) {
        free(gHeapInfo.heapBase);
        gHeapInfo.heapBase = 0;
    }
    gHeapInfo.mainHeap = 0;
}

void App__SetHeapSize(int size) { gHeapInfo.heapSize = size; }

void App__SetHeapHandles(int handles) { gHeapInfo.heapHandles = handles; }

void App__SetMainHeapPools(const void* pools) { gHeapInfo.mainHeapPools = pools; }

void App__SetVirtualHeapPools(const void* pools) { gHeapInfo.virtualHeapPools = pools; }

void App__SetMaxOpenFiles(int files) { gHeapInfo.openFiles = files; }

// Has no effect: MemHeap__Check is empty.
int App__CheckMemoryHeaps() {
    if (gHeapInfo.virtualHeap) MemHeap__Check(gHeapInfo.virtualHeap);
    if (gHeapInfo.mainHeap) MemHeap__Check(gHeapInfo.mainHeap);
    return 1;
}

// Always 1, because MemHeap__IsValid returns 1 for any heap.
int App__HasMemoryHeaps() {
    int ok = 1;
    if (gHeapInfo.mainHeap) ok = MemHeap__IsValid(gHeapInfo.mainHeap);
    if (gHeapInfo.virtualHeap && gHeapInfo.virtualHeap != gHeapInfo.mainHeap) {
        int virtualOk = MemHeap__IsValid(gHeapInfo.virtualHeap);
        ok = (ok != 0) & (virtualOk != 0);
    }
    return ok;
}

// Statistics of the main heap. The number of used blocks is always 0.
int MainHeap__GetStats(S32* outFreeBytes, S32* outFreeBlocks, S32* outUsedBytes, S32* outUsedBlocks) {
    return MemHeap__GetStats(gHeapInfo.mainHeap, outFreeBytes, outFreeBlocks, outUsedBytes, outUsedBlocks);
}

// Whether the main heap keeps track of its low-water mark.
int MainHeap__IsLowWaterTracked() { return MemHeap__IsLowWaterTracked(gHeapInfo.mainHeap); }

// Forgets the low-water mark of the main heap.
void MainHeap__ResetLowWaterMark() { MemHeap__ResetLowWaterMark(gHeapInfo.mainHeap); }

// Fewest free bytes and most used bytes of the main heap so far. Either result may be 0.
int MainHeap__GetLowWaterMark(S32* leastFree, S32* mostUsed) {
    return MemHeap__GetLowWaterMark(gHeapInfo.mainHeap, leastFree, mostUsed);
}

int MainHeap__GetSize() { return MemHeap__GetSize(gHeapInfo.mainHeap); }
}

// The virtual memory, which is in the auxiliary RAM.
void* const kVirtualHeapBase = (void*)0x7E000000;
const S32 kVirtualHeapSize = 12 * 1024 * 1024;
const S32 kVirtualHeapCache = 0x180000;     // main memory that holds its pages
