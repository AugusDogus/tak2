// VoiceHandle, the reference to a Voice that outlives it, and the pool from which the handles come.
#define OWNS_8026A334
#include "game/functions.h"
#include "game/sound.h"

// Makes the pool: 256 handles, then 8 more each time it is empty.
extern "C" void fn_8026A334() { lbl_804057A8 = new NodePool<VoiceHandle>(8, 256); }

extern "C" void fn_8026A4F0()
{
    delete lbl_804057A8;
    lbl_804057A8 = 0;
}

// Makes the pool anew; all handles become invalid.
extern "C" void fn_8026A5A0()
{
    fn_8026A4F0();
    fn_8026A334();
}

// Constructor.
extern "C" VoiceHandle* fn_8026A5C4(VoiceHandle* self, Voice* voice)
{
    self->voice = voice;
    return self;
}

VoiceHandle::~VoiceHandle()
{
    if (voice) fn_80268844(voice, 0);
}

extern "C" Voice* fn_8026A61C(VoiceHandle* self) { return self->voice; }

// Called when the voice is gone.
extern "C" void fn_8026A624(VoiceHandle* self) { self->voice = 0; }

// operator new of VoiceHandle; the size is not used.
extern "C" VoiceHandle* fn_8026A630(int) { return lbl_804057A8->Alloc(); }

// The result of the test for a looped sample is not used.
void VoiceHandle::operator delete(void* p)
{
    VoiceHandle* handle = (VoiceHandle*)p;
    if (handle) {
        if (fn_8026A61C(handle)) fn_8026849C(fn_8026A61C(handle));
        lbl_804057A8->Free(handle);
    }
}
