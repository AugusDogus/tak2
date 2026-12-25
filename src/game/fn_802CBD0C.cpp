#include "port/types.h"
extern "C" {
char* BaseMenu__AddFunctionItem(int, int, int);
}
extern "C" char* fn_802CBD0C(int pa3, int pa4, int pa5) { return BaseMenu__AddFunctionItem(pa3, pa4, pa5); }   // forwarder: all arguments and the result pass through (retlive --args 2026-10-07)
