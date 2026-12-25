#include "port/types.h"
struct P { char pad[8]; S32 f8; };
struct O { S32 a; S32 f4; };
extern "C" {
extern S32 lbl_804070B0;
extern S32 lbl_804070AC;
extern S32 lbl_804070B4;
void SoundFlags__Set(void*, int, int);
}
extern "C" void SoundDriver__InitSampleFormat(O* o, P* p)
{
    o->f4 = p->f8;
    SoundFlags__Set(o, lbl_804070B0, 0);
    SoundFlags__Set(o, lbl_804070AC, 1);
    SoundFlags__Set(o, lbl_804070B4, 1);
}
