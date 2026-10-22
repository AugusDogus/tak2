#include "port/types.h"
extern "C" {
char* fn_802C9824(int, int, int, int);
}
extern "C" char* fn_802CBD2C(int pa3, int pa4, int pa5, int pa6) { return fn_802C9824(pa3, pa4, pa5, pa6); }   // forwarder: all arguments and the result pass through (retlive --args 2026-10-07)
