// Start and end of the runtime: memory heaps, files, tasks and the profiler, with the settings for them.
#define OWNS_801B76F4
#include "game/functions.h"
#include "game/heap.h"

// Settings (written by fn_801AC00C before the start) and state of the runtime (descriptive name).
struct RuntimeInfo {
    U32 heapSize;                   // 0x00, 40 MB by default, then all of the free main memory
    S32 heapHandles;                // 0x04, only printed
    GP(void) heapBase;              // 0x08
    GP(MemHeap) mainHeap;           // 0x0C
    S32 heapReady;                  // 0x10
    S32 unk_014;                    // last argument of MemPool_Create for the main heap, which ignores it
    GP(MemHeap) virtualHeap;        // 0x18
    S32 unk_01C;                    // the same for the virtual heap
    U8 messageBufferValue;          // 0x20, for Debug__InitializeMessageBuffer
    S32 unk_024;                    // for fn_801B8620
    S32 openFiles;                  // 0x28, size of the pools of streams and of handles
    S32 archives;                   // 0x2C
    S32 tasks;                      // 0x30
    S32 profilerSections;           // 0x34
    S32 state;                      // 0x38, RuntimeState
};
SIZE_CHECK(RuntimeInfo, 0x3C);

enum RuntimeState {
    kRuntimeRunning = 0x87654321,
    kRuntimeStopped = 0x12345678
};

extern "C" {
extern RuntimeInfo gHeapInfo;
extern S16 lbl_80405F26;
extern GP(void) lbl_80406F50;       // address of the virtual memory, 0x7E000000
extern S32 lbl_80406F54;            // its size, 12 MB
void* OSGetArenaLo();
void* OSGetArenaHi();
void OSSetArenaLo(void* start);
void Debug__InitializeMessageBuffer(U8 value, int fillWithOnes);
void DebugPrintf(const char* format, ...);
int FileStream__InitializePools(int archives, int streams, int searchOrder);
void FileStream__ShutdownPools();
void fn_801B8A90(int handles);
int MemInit();

void fn_801B8620(int value) { lbl_80405F26 = value; }

int App__InitializeRuntime() {
    if (gHeapInfo.state == (int)kRuntimeRunning) return 1;
    gHeapInfo.state = kRuntimeRunning;
    if (!MemInit()) return 0;
    Debug__InitializeMessageBuffer(gHeapInfo.messageBufferValue, 1);
    fn_801B8620(gHeapInfo.unk_024);
    int archives = gHeapInfo.archives;
    int streams = gHeapInfo.openFiles;
    FileStream__InitializePools(archives, streams, fn_801AC524((int)gEngine));
    fn_801B8A90(gHeapInfo.openFiles);
    Task__InitializePool(gHeapInfo.tasks);
    fn_801BC648();
    Profiler_Init(gHeapInfo.profilerSections);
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
    MemHeap* heap = (MemHeap*)MemPool_Create((unsigned)gHeapInfo.heapBase, gHeapInfo.heapSize, 0, (int)"MAIN",
                                             gHeapInfo.heapHandles, 0, gHeapInfo.unk_014);
    gHeapInfo.heapReady = 1;
    gHeapInfo.mainHeap = heap;
    MemPool_SetCurrent((int)gHeapInfo.mainHeap);
    void* virtualBase = lbl_80406F50;
    int virtualSize = lbl_80406F54;
    VMAlloc(virtualBase, virtualSize);
    gHeapInfo.virtualHeap = (MemHeap*)MemPool_Create((unsigned)virtualBase, virtualSize, 0, (int)"VIRTUAL", 0xC00, 1,
                                                     gHeapInfo.unk_01C);
    char* base = (char*)gHeapInfo.heapBase;
    unsigned size = gHeapInfo.heapSize;
    char* last = base + size - 1;
    int handles = gHeapInfo.heapHandles;
    DebugPrintf("Layers heap: 0x%08x to 0x%08x, %d bytes, %d handles, %d bytes available for malloc\n", base, last, size,
                handles, fn_801B9E78(gHeapInfo.mainHeap));
    return 1;
}

void fn_801B8800() {
    fn_801BC884();
    Task__KillAll();
}

void App__ShutdownRuntime() {
    gHeapInfo.state = kRuntimeStopped;
    fn_801BCA60();
    fn_801BC6C0();
    Task__ShutdownPool();
    FileStream__ShutdownPools();
    if (gHeapInfo.heapBase) {
        free(gHeapInfo.heapBase);
        gHeapInfo.heapBase = 0;
    }
    gHeapInfo.mainHeap = 0;
}

void fn_801B888C(int size) { gHeapInfo.heapSize = size; }

void fn_801B8898(int handles) { gHeapInfo.heapHandles = handles; }

void fn_801B88A4(int value) { gHeapInfo.unk_014 = value; }

void fn_801B88B0(int value) { gHeapInfo.unk_01C = value; }

void fn_801B88BC(int files) { gHeapInfo.openFiles = files; }

// Has no effect: fn_801BADE4 is empty.
int fn_801B88C8() {
    if (gHeapInfo.virtualHeap) fn_801BADE4((int)gHeapInfo.virtualHeap);
    if (gHeapInfo.mainHeap) fn_801BADE4((int)gHeapInfo.mainHeap);
    return 1;
}

// Always 1, because fn_801BADEC returns 1 for any heap.
int App__HasMemoryHeaps() {
    int ok = 1;
    if (gHeapInfo.mainHeap) ok = fn_801BADEC((int)gHeapInfo.mainHeap);
    if (gHeapInfo.virtualHeap && gHeapInfo.virtualHeap != gHeapInfo.mainHeap) {
        int virtualOk = fn_801BADEC((int)gHeapInfo.virtualHeap);
        ok = (ok != 0) & (virtualOk != 0);
    }
    return ok;
}

// Statistics of the main heap: free bytes, free blocks, used bytes and used blocks (always 0). The parameters are the
// addresses of the results.
int fn_801B89A0(int freeBytes, int freeBlocks, int usedBytes, int usedBlocks) {
    return MemHeap__GetStats((int)gHeapInfo.mainHeap, freeBytes, freeBlocks, usedBytes, usedBlocks);
}

// Whether the main heap keeps track of its low-water mark.
int fn_801B89E4() { return fn_801BAD68((int)gHeapInfo.mainHeap); }

// Forgets the low-water mark of the main heap.
void fn_801B8A0C() { fn_801BAD74((int)gHeapInfo.mainHeap); }

// Fewest free bytes and most used bytes of the main heap so far. The parameters are the addresses of the results, or 0.
int fn_801B8A34(int leastFree, int mostUsed) {
    return MemHeap__GetLowWaterMark((int)gHeapInfo.mainHeap, leastFree, mostUsed);
}

int fn_801B8A68() { return fn_801B9E78(gHeapInfo.mainHeap); }
}
