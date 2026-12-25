#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Elem {
    char pad[0x198];
    virtual void Destroy(int);      // vtable +0x8
};
extern "C" {
extern char lbl_80370760[];             // vtable
extern char lbl_80373740[];             // base vtable
void CMenuItem_dtor(void*, int);           // member destructors
void CTextItem_dtor(void*, int);
}

// Destructor of the class built by fn_8003C2E8 (members in reverse order).
extern "C" void fn_8003C384(char* p, int flags) {
    F(char*, p, 0x0) = lbl_80370760;
    CMenuItem_dtor(p + 0xd48, 2);
    CMenuItem_dtor(p + 0xbac, 2);
    char* end = p + 0xa10;
    CMenuItem_dtor(end, 2);
    
    if ((p + 0x53c) && (p + 0x53c) != end) {
        char* q = end;
        do {
            q -= 0x19c;
            ((Elem*)q)->Destroy(0);
        } while ((p + 0x53c) != q);
    }
    CMenuItem_dtor(p + 0x3a0, 2);
    CMenuItem_dtor(p + 0x204, 2);
    CTextItem_dtor(p + 0x18, 2);
    F(char*, p, 0x0) = lbl_80373740;
    if (flags & 1) ::operator delete(p);
}
