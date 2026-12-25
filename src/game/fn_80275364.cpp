#include "port/types.h"
struct Loader { char pad[0x14]; GP(char) data; GP(char) cur; S32 size; char pad20[0x74]; S32 failed; };
extern "C" {
extern Loader lbl_803D6DE0;
extern S32 lbl_803D6E74[];               // load error
void fn_801B9E58(int);                   // select heap
void* fn_801C02F8(const char*);          // archived file
int Compress__GetUnpackedSize(void*);                  // unpacked size
char* MemAlloc(int, int);             // aligned alloc
int fn_801CF2D0(void*, void*);          // extract
char* File__LoadToBuffer(const char*, S32*, S32*);   // read whole file
}
// Read file name into memory (from the archive when packed there); 1 on success.
extern "C" int Database__LoadFileBuffer(const char* name)
{
    Loader* l = &lbl_803D6DE0;
    int size;
    l->data = 0;
    fn_801B9E58(1);
    void* arc = fn_801C02F8(name);
    if (arc) {
        size = Compress__GetUnpackedSize(arc);
        l->data = MemAlloc(size, 0x20);
        fn_801B9E58(0);
        fn_801CF2D0(arc, l->data);
        l->failed = 0;
    } else {
        l->data = File__LoadToBuffer(name, &size, 0);
    }
    fn_801B9E58(0);
    if (!size) {
        lbl_803D6E74[0] = 2;
        return 0;
    }
    Loader* g = &lbl_803D6DE0;
    if (!g->data) {
        g->failed = 1;
        return 0;
    }
    g->cur = g->data;
    g->size = size;
    return 1;
}
