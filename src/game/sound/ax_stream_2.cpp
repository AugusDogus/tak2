// AxStream, an ADPCM file that plays from two ARAM buffers while the disc refills them, and the sound bank of the GameCube driver.
#define OWNS_80263438
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"

const int kStreamAram = 0xF00000;       // ARAM address of the first buffer
const int kBufferSize = 0x4000;
const int kDiscError = 0x11;            // what DVD__MapStatusToFileError makes of a disc error

// AXPBADPCM, AXPBADPCMLOOP and AXPBSRC of the SDK.
struct AxAdpcm {
    AdpcmCoefs coefs;
    U16 gain, predScale, yn1, yn2;
};
struct AxAdpcmLoop {
    S16 predScale, yn1, yn2;
};
struct AxSampleRate {
    U16 ratioHi, ratioLo;               // 16.16
    U16 frac;
    U16 last[4];
};

// Head of an ARQRequest of the SDK.
struct AramRequest {
    GP(AramRequest) next;
    GP(AxStreamBuffer) owner;
};

extern "C" {
extern const S32 lbl_804070D0;          // -904, silence in units of the mixer (0.1 dB)
extern F32 lbl_80405790;                // 32000, output rate in Hz
extern char lbl_80381FF0[];             // vtable of AxStream
extern char lbl_80382048[];             // vtable of SoundBankGcn
extern char lbl_803826B8[];             // vtable of Stream

int DVDGetDriveStatus();
int DVDConvertPathToEntrynum(char* path);
int DVDReadAsyncPrio(void* file, void* dest, unsigned size, unsigned offset, void* callback, int priority);
void DCFlushRange(void* start, unsigned size);
void DCInvalidateRange(void* start, unsigned size);

void AxStream__StopVoice(AxStream* self);
void AxStream__ReadChunk(AxStreamBuffer* buffer, unsigned size);
void AxStream__UploadBuffer(AxStreamBuffer* buffer);
void AxStream__OnReadComplete(int result, AxStreamBuffer* file);
void AxStream__OnVoiceLost(void* voice);
void AxStream__OnUploadComplete(AramRequest* request);
void Path__ToForwardSlashes(const char* path, char* out);
}

// Volume 0..1 as input level of the mixer. Sound__VolumeToLogHundredths gives hundredths of a decibel, -10000 for silence.
static inline int MixerInput(float volume) { return lbl_804070D0 * Sound__VolumeToLogHundredths(volume) / -10000; }

int AxStream::Stop(int)
{
    if (voice) {
        playing = 0;
        playWhenReady = 0;
        AXSetVoiceState(voice, 0);
    }
    return 1;
}

// Stops the voice but remembers that the stream plays.
extern "C" void AxStream__StopVoice(AxStream* self)
{
    if (self->voice) AXSetVoiceState(self->voice, 0);
}

// A disc error halts the voice. It goes on when the disc is back and the interrupted reads are done.
int AxStream::Update()
{
    int discError = DVD__MapStatusToFileError(DVDGetDriveStatus(), kDiscError);
    if (discError) {
        if (!error && playing) {
            AxStream__StopVoice(this);
            if (buffers[0].reading) readsPending = readsPending + 1;
            if (buffers[1].reading) readsPending = readsPending + 1;
        }
    } else {
        if (error && !readsPending && playing) Play();
    }
    int active = 0;
    error = discError;
    if (playWhenReady || playing) active = 1;
    return active;
}

int AxStream::Stream_v05() { return 1; }

int AxStream::SetVolume(float volume)
{
    if (voice) MIXSetInput(voice, MixerInput(volume));
    return 1;
}

static inline void ConstructBase(AxStream* self, const char* name)
{
    OFF(void*, self, 0x28) = lbl_803826B8;
    strncpy(self->name, name, 0x1F);
    self->name[0x1F] = 0;
    self->opened = 0;
}

static inline int OpenBuffer(AxStream* self, int i)
{
    int entry = self->entry;
    AxStreamBuffer* b = &self->buffers[i];
    int aram = kStreamAram + i * kBufferSize;
    self->buffers[i].open = 0;
    self->buffers[i].reading = 0;
    self->buffers[i].uploading = 0;
    self->buffers[i].ready = 0;
    self->buffers[i].uploaded = 0;
    self->buffers[i].silent = 0;
    self->buffers[i].lastChunk = 0;
    self->buffers[i].finished = 0;
    self->buffers[i].data = 0;
    if (!DVDFastOpen(entry, b)) return 0;
    self->buffers[i].open = 1;
    b->self = b;
    self->buffers[i].aram = aram;
    self->buffers[i].stream = self;
    self->buffers[i].data = (char*)MemAlloc(kBufferSize, 0x20);
    if (!self->buffers[i].data) return 0;
    return 1;
}

// Opens the file once for each buffer, sets up the voice and starts to read the header. opened is 1 on success.
static inline void Construct(AxStream* self, const char* name, const char* path)
{
    ConstructBase(self, name);
    self->headerRead = 0;
    self->ready = 0;
    self->playWhenReady = 0;
    self->playing = 0;
    self->voice = 0;
    self->error = 0;
    self->readsPending = 0;
    OFF(void*, self, 0x28) = lbl_80381FF0;
    memset(&self->buffers[0], 0, sizeof(AxStreamBuffer));
    memset(&self->buffers[1], 0, sizeof(AxStreamBuffer));

    char dvdPath[0x100];
    Path__ToForwardSlashes(path, dvdPath);
    self->entry = DVDConvertPathToEntrynum(dvdPath);
    if (self->entry == -1) return;
    if (!OpenBuffer(self, 0)) return;
    if (!OpenBuffer(self, 1)) return;
    self->voice = (_AXVPB*)AXAcquireVoice(31, (void*)AxStream__OnVoiceLost, self);
    if (!self->voice) return;

    self->filePos = 0;
    self->fileEnd = self->buffers[0].fileLength;
    AxStream__ReadChunk(&self->buffers[0], sizeof(DspAdpcmHeader));
    MIXInitChannel(self->voice, 0, MixerInput(SoundDriver__GetMasterVolume()), -904, -904, 0x40, 0x7F, 0);

    // The voice loops over both buffers. Addresses count nibbles; the first two are the header of the ADPCM frame.
    AxVoiceAddr addr;
    addr.loop = 1;
    addr.format = 0;
    addr.loopHi = 0x1E0;
    addr.loopLo = 2;
    addr.endHi = 0x1E0;
    addr.endLo = 0xFFFF;
    addr.curHi = 0x1E0;
    addr.curLo = 2;
    AXSetVoiceType(self->voice, 1);
    AXSetVoiceAddr(self->voice, &addr);
    AXSetVoiceSrcType(self->voice, 1);
    AXSetVoiceState(self->voice, 0);
    self->voicePos = 0;
    self->position = -1;
    self->opened = 1;
}

// Constructor.
extern "C" AxStream* AxStream__Construct_80263604(AxStream* self, const char* name, const char* path)
{
    Construct(self, name, path);
    return self;
}

// Reads the next bytes of the file into the buffer, or fills it with silence after the end.
extern "C" void AxStream__ReadChunk(AxStreamBuffer* buffer, unsigned size)
{
    AxStream* stream = buffer->stream;
    unsigned remaining = stream->fileEnd - stream->filePos;
    if (remaining == 0) {
        memset(buffer->data, 0, kBufferSize);
        DCFlushRange(buffer->data, kBufferSize);
        DCInvalidateRange(buffer->data, kBufferSize);
        buffer->ready = 1;
        buffer->silent = 1;
        if (buffer->uploaded == 0) AxStream__UploadBuffer(buffer);
    } else {
        buffer->chunkSize = size;
        unsigned count = remaining;
        if (count > size) count = size;
        buffer->ready = 0;
        buffer->readSize = count;
        buffer->reading = 1;
        DVDReadAsyncPrio(buffer, buffer->data, (count + 0x1F) & ~0x1F, stream->filePos, (void*)AxStream__OnReadComplete, 2);
        stream->filePos = stream->filePos + buffer->readSize;
        if (buffer->readSize == remaining) buffer->lastChunk = 1;
    }
}

// Sends the buffer to ARAM. The stream stops if the disc was too slow.
extern "C" void AxStream__UploadBuffer(AxStreamBuffer* buffer)
{
    AxStream* stream = buffer->stream;
    if (buffer == &stream->buffers[0]) {
        // The voice needs the frame header at the loop start.
        U8* data = (U8*)buffer->data;
        PORT_TEMP0(AxAdpcmLoop, loop);
        short zero = 0;
        loop.predScale = *data;
        loop.yn1 = zero;
        loop.yn2 = zero;
        AXSetVoiceAdpcmLoop(stream->voice, &loop);
    }
    if (buffer->ready == 0) {
        stream->Stop(0);
    } else {
        buffer->uploading = 1;
        ARQPostRequest(buffer->request, buffer, 0, 1, (int)buffer->data, buffer->aram, kBufferSize, (void*)AxStream__OnUploadComplete);
    }
}

static inline U32 ToFixed16(float x) { return (U32)(x * 65536.0f); }

// A read from the disc is done. result is the number of bytes or a negative error.
// The first read is the header: it sets up the decoder and starts the reads of both buffers.
extern "C" void AxStream__OnReadComplete(int result, AxStreamBuffer* file)
{
    AxStreamBuffer* buffer = file->self;
    AxStream* stream = buffer->stream;
    buffer->reading = 0;
    if (result < 0) {
        if (result == -1) stream->error = kDiscError;
        if (stream->playing) AxStream__StopVoice(stream);
        return;
    }
    if (buffer->readSize < buffer->chunkSize) {
        memset(buffer->data + buffer->readSize, 0, buffer->chunkSize - buffer->readSize);
        DCFlushRange(buffer->data, kBufferSize);
        DCInvalidateRange(buffer->data, kBufferSize);
    }
    buffer->ready = 1;
    if (!stream->headerRead) {
        AxAdpcm adpcm;
        AxSampleRate rate;
        memset(&rate, 0, sizeof(rate));
        stream->headerRead = 1;
        stream->header = *(DspAdpcmHeader*)buffer->data;
        adpcm.coefs = stream->header.coefs;
        adpcm.gain = stream->header.gain;
        adpcm.predScale = stream->header.predScale;
        adpcm.yn1 = stream->header.yn1;
        adpcm.yn2 = stream->header.yn2;
        U32 ratio = ToFixed16((float)stream->header.sampleRate / lbl_80405790);
        rate.ratioHi = ratio >> 16;
        rate.ratioLo = ratio;
        AXSetVoiceAdpcm(stream->voice, &adpcm);
        AXSetVoiceSrc(stream->voice, &rate);
        AxStream__ReadChunk(&stream->buffers[0], kBufferSize);
        AxStream__ReadChunk(&stream->buffers[1], kBufferSize);
    } else {
        if (!buffer->uploaded) AxStream__UploadBuffer(buffer);
        if (stream->readsPending > 0) {
            stream->readsPending--;
            if (stream->readsPending == 0 && stream->playing) stream->Play();
        }
    }
}

// The voice was taken away by one of a higher priority.
extern "C" void AxStream__OnVoiceLost(void* voice)
{
    AxStream* stream = OFF(AxStream*, voice, 0x14);     // userContext of the AXVPB
    stream->playing = 0;
    stream->voice = 0;
}

// A buffer has arrived in ARAM: starts a waiting stream once both have, and reads the next part of the file.
extern "C" void AxStream__OnUploadComplete(AramRequest* request)
{
    AxStreamBuffer* buffer = request->owner;
    AxStream* stream = buffer->stream;
    if (buffer->uploaded == 0) buffer->uploaded = 1;
    if (stream->ready == 0) {
        int ready = 0;
        if (stream->buffers[0].uploaded && stream->buffers[1].uploaded) ready = 1;
        stream->ready = ready;
        if (ready && stream->playWhenReady) stream->Play();
    }
    if (buffer->lastChunk) buffer->finished = 1;
    AxStream__ReadChunk(buffer, kBufferSize);
    buffer->uploading = 0;
}

// Copies a path with slashes in place of the backslashes.
extern "C" void Path__ToForwardSlashes(const char* path, char* out)
{
    const U8* in = (const U8*)path;
    U8 c = *in;
    while (c) {
        if (c == '\\') *out = '/';
        else *out = c;
        c = *++in;
        out++;
    }
    *out = 0;
}

// Constructor.
extern "C" SoundBankGcn* SoundBankGcn__Construct_80263E80(SoundBankGcn* self, SoundDriverGcn* driver)
{
    SoundBank__Construct(self, driver);
    OFF(void*, self, 0xC) = lbl_80382048;
    self->aramMark = driver->aramTop;
    return self;
}

SoundBankGcn::~SoundBankGcn() {}
