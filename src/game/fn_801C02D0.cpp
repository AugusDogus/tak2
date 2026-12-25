#include "port/types.h"
extern "C" {
int Database__RegisterRecordByPath(void*, int, int);
}
extern "C" void fn_801C02D0(void* a, int b) { Database__RegisterRecordByPath(a, 20, b); }
