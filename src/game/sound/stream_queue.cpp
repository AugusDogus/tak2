// StreamQueue: plays queued music or speech streams one after the other, with fades.
#define OWNS_80260044
#include "game/functions.h"
#include "game/sound.h"

extern "C" {
void StreamQueue__Kill(StreamQueue* self);
int StreamQueue__AddRequest(StreamQueue* self, float fadeIn, const char* name, int looped, float reverb, StreamCallback onStart, StreamCallback onStop,
                void* user, int kind);
void StreamQueue__ExtractBaseName(StreamQueue* self, const char* path, char* out);
void StreamQueue__ApplyVolume(StreamQueue* self);
int StreamQueue__StartNext(StreamQueue* self);
void StreamQueue__StopCurrent(StreamQueue* self);

extern S32 lbl_8040578C;                    // kStreamAx
extern S32 lbl_804070BC;                    // SampleFormat::flags of a stream
}

inline FadeCurve::~FadeCurve() {}
inline FadeInCurve::~FadeInCurve() {}
inline FadeOutCurve::~FadeOutCurve() {}

StreamQueue::~StreamQueue()
{
    StreamQueue::Shutdown();
}

int StreamQueue::Initialize(SoundDriver* d)
{
    driver = d;
    return 1;
}

void StreamQueue::Shutdown()
{
    StreamQueue__Kill(this);
}

// Sets the directory of the stream names; 0: names are complete paths.
extern "C" void StreamQueue__SetPath(StreamQueue* self, const char* dir)
{
    if (dir == 0) {
        self->hasPath = 0;
        return;
    }
    self->hasPath = 1;
    strcpy(self->path, dir);
    if (self->path[strlen(self->path) - 1] != '\\') strcat(self->path, "\\");
}

// Appends a directory to the path; 0: names are complete paths.
extern "C" void StreamQueue__AppendPath(StreamQueue* self, const char* dir)
{
    if (!dir) {
        self->hasPath = 0;
    } else {
        self->hasPath = 1;
        char* path = self->path;
        strcat(path, dir);
        int last = strlen(path);
        last--;
        if (path[last] != '\\') strcat(path, "\\");
    }
}

// Whether the driver has a stream of this name.
extern "C" int StreamQueue__StreamExists(StreamQueue* self, const char* name)
{
    PORT_TEMP0(char, path[0x40]);
    if (self->hasPath == 0) {
        strcpy(path, name);
    } else {
        strcpy(path, self->path);
        StreamQueue__ExtractBaseName(self, name, path + strlen(path));
    }
    return self->driver->StreamExists(path);
}

// Fades the current stream out from its present level; 0 if none plays.
extern "C" int StreamQueue__FadeOut(StreamQueue* self, float seconds)
{
    if (self->stream == 0) return 0;
    float level;
    if (self->fadeMode == kStreamFadeIn)
        level = self->fadeIn.Get(self->Now());
    else if (self->fadeMode == kStreamFadeOut)
        level = self->fadeOut.Get(self->Now());
    else
        level = 1.0f;
    self->fadeMode = kStreamFadeOut;

    self->fadeOut.SetLength(seconds);
    self->fadeOut.scale = level;
    self->fadeOut.Go(self->Now());
    return 1;
}

// Stops the current stream and empties the queue.
extern "C" void StreamQueue__Kill(StreamQueue* self)
{
    StreamQueue__StopCurrent(self);
    self->requests.DeleteAll();
    self->paused = 0;
    self->fadeMode = kStreamSteady;
    self->nextUpdate = 0;
}

extern "C" void StreamQueue__ClearPending(StreamQueue* self)
{
    self->requests.DeleteAll();
}

// Sets the volume of the queue, 0 to 1.
extern "C" int StreamQueue__SetVolume(StreamQueue* self, float volume)
{
    float v = Clamp(volume, 0.0f, 1.0f);
    if (self->volume != v) {
        self->volume = v;
        StreamQueue__ApplyVolume(self);
    }
    return 1;
}

extern "C" int StreamQueue__SetPaused(StreamQueue* self, int paused)
{
    if (paused == self->paused) return paused;
    Stream* stream = self->stream;
    self->paused = paused;
    if (stream) {
        if (paused) stream->Stop(0);
        else stream->Play();
    }
    return self->paused;
}

// Whether a fade has run for its whole length at `now` (ms).
template <class Fade> static inline bool FadeEnded(Fade& fade, unsigned now)
{
    float left = (float)now * 0.001f - fade.start;
    left = left - fade.length;
    return left > 0.0f;
}

// Reports the start of the stream, ends it after its last sample or its fade out, and starts the next request.
void StreamQueue::Update()
{
    if (onStart) {
        if (started == 0 && stream && stream->GetPosition() >= 0) {
            onStart(user, stream);
            onStart = 0;
            started = 1;
        }
    }
    if (paused == 0) {
        if (delayFrames > 0) {
            delayFrames--;
        } else {
            if (driver->GetTime() < nextUpdate) return;
            if ((stream && !stream->Update()) || (fadeMode == kStreamFadeOut && FadeEnded(fadeOut, driver->GetTime()))) StreamQueue__StopCurrent(this);
            if (stream == 0) {
                nextUpdate = StreamQueue__StartNext(this);
            } else {
                if (fadeMode != kStreamSteady) StreamQueue__ApplyVolume(this);
                if (fadeMode == kStreamFadeIn && FadeEnded(fadeIn, driver->GetTime())) fadeMode = kStreamSteady;
                unsigned now = driver->GetTime();
                unsigned next = now + 30;
                if (fadeMode == kStreamSteady) next = now + 100;
                nextUpdate = next;
            }
        }
    }
}

// The playing stream and the waiting requests.
static inline int CountRequests(List<StreamRequest>& requests) { return requests.count; }
static inline int CountStreams(StreamQueue* self) { return (self->stream != 0) + CountRequests(self->requests); }

// Queues a stream (kind: StreamRequestKind); 0 if there is no such stream.
extern "C" int StreamQueue__AddRequest(StreamQueue* self, float fadeIn, const char* name, int looped, float reverb, StreamCallback onStart,
                           StreamCallback onStop, void* user, int kind)
{
    if (!name || !*name) return 0;
    StreamRequest* request = new StreamRequest;
    if (!request) return 0;
    request->kind = kind;
    if (self->hasPath == 0) {
        strcpy(request->name, name);
    } else {
        strcpy(request->name, self->path);
        StreamQueue__ExtractBaseName(self, name, request->name + strlen(request->name));
    }
    request->looped = looped;
    request->reverb = reverb;
    request->fadeIn = fadeIn;
    request->onStart = onStart;
    request->onStop = onStop;
    request->user = user;
    request->delay = 0;
    if (!self->driver->StreamExists(request->name)) {
        delete request;
        return 0;
    }
    if (CountStreams(self) == 0) self->nextUpdate = 0;
    self->requests.AddTail(request);
    return 1;
}

// Copies the file name of a path without its directory and extension.
extern "C" void StreamQueue__ExtractBaseName(StreamQueue*, const char* path, char* out)
{
    int i = (int)strlen(path) - 1;
    while (i > 0 && path[i] != '\\') i--;
    if (path[i] == '\\') i++;
    unsigned char c = path[i];
    int n = 0;
    while (1) {
        signed char ch = c;
        if (ch == 0 || ch == '.') break;
        out[n] = c;
        i++;
        c = path[i];
        n++;
    }
    out[n] = 0;
}

// Gives the stream its volume: queue, track and fade.
extern "C" void StreamQueue__ApplyVolume(StreamQueue* self)
{
    float v = self->volume * self->trackVolume;
    if (self->fadeMode == kStreamFadeIn)
        v *= self->fadeIn.Get(self->Now());
    else if (self->fadeMode == kStreamFadeOut)
        v *= self->fadeOut.Get(self->Now());
    if (self->stream) self->stream->SetVolume(v);
}

// Starts the first request; returns the time of the next update in ms.
extern "C" int StreamQueue__StartNext(StreamQueue* self)
{
    StreamRequest* request = self->requests.head;
    if (!request) return self->driver->GetTime() + 30000;
    int wait;
    if (request->kind == kStreamDelay) {
        wait = request->delay;
    } else {
        self->trackVolume = 1.0f;
        self->onStart = request->onStart;
        self->onStop = request->onStop;
        self->user = request->user;
        SampleFormat format;
        format.Set(lbl_804070BC, 22050);
        self->started = 0;
        self->stream = 0;
        if (request->kind == kStreamDvd) {
            self->stream = self->driver->OpenStream(request->name, &format, request->looped, 0);
        } else if (request->kind == 1) {        // not supported
        } else if (request->kind == kStreamAx) {
            self->stream = self->driver->OpenStream(request->name, &format, request->looped, 1);
        }
        if (!self->stream) {
            wait = 5000;
        } else {
            if (Abs(request->fadeIn) < 0.0000001f) {
                self->fadeMode = kStreamSteady;
                wait = 100;
            } else {
                self->fadeMode = kStreamFadeIn;
                self->fadeIn.SetLength(request->fadeIn);
                self->fadeIn.Go(self->Now());
                wait = 30;
            }
            StreamQueue__ApplyVolume(self);
            self->stream->SetEffectSend(request->reverb, 1.0f);
            self->stream->Play();
        }
    }
    if (request->looped == 0) {
        if (self->cycle == 0) {
            self->requests.Delete(request);
        } else {
            self->requests.Remove(request);
            self->requests.AddTail(request);
        }
    }
    return self->driver->GetTime() + wait;
}

// Stops and deletes the current stream after telling its owner.
extern "C" void StreamQueue__StopCurrent(StreamQueue* self)
{
    if (self->stream) {
        if (self->onStop) {
            self->onStop(self->user, self->stream);
            self->onStop = 0;
        }
        self->stream->SetVolume(0.0f);
        self->stream->Stop(0);
        delete self->stream;
        self->stream = 0;
    }
    self->fadeMode = kStreamSteady;
}

// Error of the current stream, 0 if none plays.
int StreamQueue::GetStreamError()
{
    return stream ? stream->GetError() : 0;
}

// DialogStreamQueue::Queue
extern "C" void DialogStreamQueue__Queue(DialogStreamQueue* self, const char* name, int looped, float fadeIn, float reverb)
{
    StreamQueue__AddRequest(self, fadeIn, name, looped, reverb, 0, 0, 0, lbl_8040578C);
}

// Queues speech with callbacks for its start and end.
extern "C" int DialogStreamQueue__QueueWithCallbacks(DialogStreamQueue* self, const char* name, StreamCallback onStart, StreamCallback onStop, void* user, int looped,
                           float fadeIn, float reverb)
{
    return StreamQueue__AddRequest(self, fadeIn, name, looped, reverb, onStart, onStop, user, lbl_8040578C);
}
