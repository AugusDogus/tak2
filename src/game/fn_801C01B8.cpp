#include "port/types.h"
extern "C" {
int Database__FindRecordByPath(int, void*);
}
extern "C" int fn_801C01B8(void* a) { return Database__FindRecordByPath(9, a); }
