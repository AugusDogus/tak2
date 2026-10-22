#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x4];
    virtual int v0();
};
extern "C" int fn_8011D788(char* p) { return F(V*, p, 0x18)->v0(); }
