#include "port/types.h"
extern "C" {
int Database__FindRecordByPath(int, void*);
}
extern "C" int fn_801C02F8(void* a) { return Database__FindRecordByPath(20, a); }
