#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int ActorSfxPlayer__StopSound(int, int);
}
extern "C" int fn_8023DBB0(char* p, int pa4) { return ActorSfxPlayer__StopSound(F(int, p, 0x4), pa4); }
