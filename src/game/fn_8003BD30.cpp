#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5D5C[];
extern char lbl_8034BA98[];             // "tak"
int fn_80190C20(const char*, const char*);   // strcmp
}
static inline int IsA(void* o, const TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }

// Find the actor command (type 2) whose actor has the given name ("tak": the player).
extern "C" char* fn_8003BD30(char* p, const char* name) {
    char* c = F(char*, p, 0x5c);
    if (c) {
        do {
            if (F(int, c, 0x18) == 2) {
                if (!fn_80190C20(name, lbl_8034BA98) && IsA(F(char*, c, 0x28), lbl_803C5D5C)) break;
                if (!fn_80190C20(name, F(char*, F(char*, F(char*, c, 0x28), 0x80), 0x94) + 0x20)) break;
            }
            c = F(char*, c, 0x4);
        } while (c);
    }
    return c;
}
