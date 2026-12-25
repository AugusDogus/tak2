#include "port/types.h"
extern "C" {
struct FileRef { GP(void) mem; GP(void) arc; };
extern FileRef lbl_80405F74;             // last lookup
void* fn_801C01B8(const char*);          // in-memory file
void* fn_801C0208(const char*);          // archived file
}
// Look name up as an in-memory file, else in the archives; 0 when neither has it.
extern "C" FileRef* Model__FindLoaded(const char* name)
{
    lbl_80405F74.mem = fn_801C01B8(name);
    if (lbl_80405F74.mem) lbl_80405F74.arc = 0;
    else lbl_80405F74.arc = fn_801C0208(name);
    if (lbl_80405F74.mem || lbl_80405F74.arc) return &lbl_80405F74;
    return 0;
}
