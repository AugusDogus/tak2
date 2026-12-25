#include "port/types.h"
extern "C" {
int Database__RegisterRecordByPath(void*, int, int);
}
extern "C" int fn_801C0280(void* a, int b) { Database__RegisterRecordByPath(a, 18, b); }
