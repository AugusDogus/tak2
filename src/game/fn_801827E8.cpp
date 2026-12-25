#include "port/types.h"
extern "C" {
void MidAirDashLaunch(int);
}
extern "C" void ScriptThunk_MidAirDashLaunch(int a, int b, int c) { MidAirDashLaunch(c); }
