// VoiceHandle, the reference to a Voice that outlives it, and the pool from which the handles come.
#include "game/functions.h"
#include "game/sound.h"

// Makes the pool: 256 handles, then 8 more each time it is empty.
extern "C" void VoiceHandle__CreatePool() { gVoiceHandlePool = new NodePool<VoiceHandle>(8, 256); }

extern "C" void VoiceHandle__DestroyPool()
{
    delete gVoiceHandlePool;
    gVoiceHandlePool = 0;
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
extern "C" VoiceHandle* VoiceHandle__Alloc(int size) { return gVoiceHandlePool->Alloc(); }

// The result of the test for a looped sample is not used.
void VoiceHandle::operator delete(void* p)
{
    VoiceHandle* handle = (VoiceHandle*)p;
    if (handle) {
        if (VoiceHandle__GetVoice(handle)) Voice__IsSampleLooped(VoiceHandle__GetVoice(handle));
        gVoiceHandlePool->Free(handle);
    }
}
