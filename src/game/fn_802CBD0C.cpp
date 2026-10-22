#include "port/types.h"
extern "C" {
char* fn_802C97BC(int, int, int);
}
extern "C" char* fn_802CBD0C(int pa3, int pa4, int pa5) { return fn_802C97BC(pa3, pa4, pa5); }   // forwarder: all arguments and the result pass through (retlive --args 2026-10-07)
