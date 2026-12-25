#include "port/types.h"
extern "C" {
int Database__FindRecordByPath(int, void*);
}
extern "C" int fn_801C02A8(void* a) { return Database__FindRecordByPath(18, a); }
