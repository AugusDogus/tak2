#include "port/types.h"
extern "C" {
int Database__FindRecordByPath(int, void*);
}
extern "C" int fn_801C0208(void* a) { return Database__FindRecordByPath(13, a); }
