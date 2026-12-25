#include "port/types.h"
extern "C" {
int TextureMgr__CaptureScreenTexture(void);
}
extern "C" int fn_802B7D20(void) { return TextureMgr__CaptureScreenTexture(); }
