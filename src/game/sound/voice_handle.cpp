// VoiceHandle, the reference to a Voice that outlives it, and the pool from which the handles come.
#define OWNS_8026A334
#include "game/functions.h"
#include "game/sound.h"

// Makes the pool: 256 handles, then 8 more each time it is empty.
extern "C" void VoiceHandle__CreatePool() { lbl_804057A8 = new NodePool<VoiceHandle>(8, 256); }

extern "C" void VoiceHandle__DestroyPool()
{
    delete lbl_804057A8;
    lbl_804057A8 = 0;
}

// Makes the pool anew; all handles become invalid.
extern "C" void VoiceHandle__ResetPool()
{
    VoiceHandle__DestroyPool();
    VoiceHandle__CreatePool();
}

// Constructor.
extern "C" VoiceHandle* VoiceHandle__Construct(VoiceHandle* self, Voice* voice)
{
    self->voice = voice;
    return self;
}

VoiceHandle::~VoiceHandle()
{
    if (voice) Voice__SetHandle(voice, 0);
}

extern "C" Voice* VoiceHandle__GetVoice(VoiceHandle* self) { return self->voice; }

// Called when the voice is gone.
extern "C" void VoiceHandle__ClearVoice(VoiceHandle* self) { self->voice = 0; }

// operator new of VoiceHandle; the size is not used.
extern "C" VoiceHandle* VoiceHandle__Alloc(int) { return lbl_804057A8->Alloc(); }

// The result of the test for a looped sample is not used.
void VoiceHandle::operator delete(void* p)
{
    VoiceHandle* handle = (VoiceHandle*)p;
    if (handle) {
        if (VoiceHandle__GetVoice(handle)) Voice__IsLooped_8026849C(VoiceHandle__GetVoice(handle));
        lbl_804057A8->Free(handle);
    }
}
