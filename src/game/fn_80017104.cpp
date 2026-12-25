#include "port/types.h"
extern "C" {
extern GP(char) gCameraMgr;              // camera
void fn_802154A0(void*);
}

// Script: fn_802154A0(camera).
extern "C" void Camera__StopShake(void) { fn_802154A0(gCameraMgr); }
