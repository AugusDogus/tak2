// Start and end of the global lists of the runtime (open disc files and tasks), and queries on the header of a heap block.
#define OWNS_801BC4C0
#include "game/functions.h"
#include "game/files.h"
#include "game/heap.h"
#include "game/list.h"

inline void* operator new(unsigned, void* at) { return at; }

extern "C" {
extern List<DvdFile> openDiscFiles asm("lbl_803D40B4");     // game/files.h has it as a DvdFileList
extern List<Task> lbl_803D40C4;     // the active tasks
extern List<Task> lbl_803D40D4;     // the free tasks
extern List<Task> lbl_803D40E4;     // the tasks that ended, until their stack is freed

unsigned MemBlock__GetAlignment(const MemBlock* block);

// Constructs the lists if `construct` is set, else destroys them. The compiler of the original made this function and
// its two callers below from the definitions of the lists; 0xFFFF is the default priority of a global object.
void Runtime__ConstructGlobalLists(int construct, int priority) {
    if (priority != 0xFFFF) return;
    if (construct) {
        new (&openDiscFiles) List<DvdFile>(0);
        new (&lbl_803D40C4) List<Task>(0);
        new (&lbl_803D40D4) List<Task>(0);
        new (&lbl_803D40E4) List<Task>(0);
    } else {
        lbl_803D40E4.~List<Task>();
        lbl_803D40D4.~List<Task>();
        lbl_803D40C4.~List<Task>();
        openDiscFiles.~List<DvdFile>();
    }
}

// Bytes to skip after the header until the payload is aligned.
unsigned MemBlock__AlignmentPadding(const MemBlock* block) {
    unsigned padding = 0;
    unsigned align = MemBlock__GetAlignment(block);
    unsigned rest = ((unsigned)block + sizeof(block->hdr)) % align;
    if (rest) padding = align - rest;
    return padding;
}

// Size of the payload.
int MemBlock__GetSize(const MemBlock* block) {
    return block->Size();
}

int MemBlock__GetSizePlusPadding(const MemBlock* block) {
    int size = block->Size();
    unsigned padding = 0;
    unsigned align = MemBlock__GetAlignment(block);
    unsigned rest = ((unsigned)block + sizeof(block->hdr)) % align;
    if (rest) padding = align - rest;
    return size + padding;
}

// Alignment - 1.
unsigned MemBlock__GetAlignMask(const MemBlock* block) {
    return ~(~0u << (block->hdr >> 27));
}

// Alignment of the payload in bytes.
unsigned MemBlock__GetAlignment(const MemBlock* block) {
    return 1u << (block->hdr >> 27);
}

// Called at the start of the program.
void Runtime__InitGlobals() {
    Runtime__ConstructGlobalLists(1, 0xFFFF);
}

// Called at the end of the program.
void Runtime__DestroyGlobals() {
    Runtime__ConstructGlobalLists(0, 0xFFFF);
}
}
