// Streams that the disc hardware plays by itself (.adp files). There can be only one at a time.
#define OWNS_8026184C
#include "game/functions.h"
#include "game/sound.h"
#include "game/offset.h"

// The parts of the SDK's DVDCommandBlock and DVDFileInfo that are used here.
struct DvdCommandBlock {
    char unk_00[0x2C];
    GP(void) userData;
};
SIZE_CHECK(DvdCommandBlock, 0x30);
struct DvdFileInfo {
    DvdCommandBlock block;
    char unk_30[0xC];
};
SIZE_CHECK(DvdFileInfo, 0x3C);

enum { kDvdResultCanceled = -3 };       // DVD_RESULT_CANCELED

extern "C" {
extern S32 lbl_804057A4;
extern DvdFileInfo lbl_80404C60;            // file of the stream
extern DvdCommandBlock lbl_80404C9C;         // for the status requests
extern char lbl_80382070[];             // vtable of DvdStream
extern char lbl_803826B8[];             // vtable of Stream

int DVDCancel(void* command);
int DVDClose(DvdFileInfo* file);
int DVDGetDriveStatus();
int DVDConvertPathToEntrynum(const char* path);
void AISetStreamVolLeft(int volume);
void AISetStreamVolRight(int volume);
void AISetStreamPlayState(int on);

void DvdStream__PrepareCallback(int result, DvdFileInfo* file);
void DvdStream__CommandCallback(int result, DvdCommandBlock* command);
void DvdStream__ConvertPath(const unsigned char* from, unsigned char* to);
}

// The library functions with their real types.
int PrepareStream(DvdFileInfo* file, int length, int offset, void (*callback)(int, DvdFileInfo*)) asm("DVDPrepareStreamAsync");
int GetStreamStatus(DvdCommandBlock* command, void (*callback)(int, DvdCommandBlock*)) asm("DVDGetStreamErrorStatusAsync");
int GetStreamSampleCount() asm("AIGetStreamSampleCount");

// lbl_804057A4 is never read.
extern "C" void fn_80262DAC(int value) { lbl_804057A4 = value; }

inline Stream::~Stream() {}

DvdStream::~DvdStream()
{
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    if (statusPending) DVDCancel(&lbl_80404C9C);
    if (prepared) {
        DVDCancel(&lbl_80404C60);
        DVDCancelStreamAsync(&lbl_80404C60, 0);
    }
    if (fileOpen) DVDClose(&lbl_80404C60);
}

// Starts now if the stream is prepared, otherwise in the callback.
int DvdStream::Play()
{
    playing = 1;
    if (prepared) {
        AIResetStreamSampleCount(this);
        AISetStreamVolLeft(volume);
        AISetStreamVolRight(volume);
        AISetStreamPlayState(1);
    }
    return 1;
}

int DvdStream::GetPosition() { return GetStreamSampleCount(); }

int DvdStream::Stop(int a)
{
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    return 1;
}

// Checks the drive, asks for the stream status and prepares the stream again after an error. 0 when it has ended.
int DvdStream::Update()
{
    int status = DVD__MapStatusToFileError(DVDGetDriveStatus(), kFileFatal);
    if (status) prepared = 0;
    if (prepareResult) {
        prepared = 0;
        status = kFileFatal;
    }
    if (statusReady) {
        int result = streamStatus;
        if (result == -1) {
            prepared = 0;
            status = kFileFatal;
        } else if (prepared != 0 && result <= 1 && result >= 0) {
            playing = result == 1;
        }
    }
    statusReady = 0;
    error = status;
    if (playing && prepared && !statusPending && !status) {
        statusPending = 1;
        statusReady = 0;
        GetStreamStatus(&lbl_80404C9C, DvdStream__CommandCallback);
    }
    if (!prepared && !preparing && !statusPending && !error) {
        prepareResult = 0;
        preparing = 1;
        PrepareStream(&lbl_80404C60, 0, 0, DvdStream__PrepareCallback);
    }
    return playing;
}

int DvdStream::Stream_v05() { return 1; }

int DvdStream::SetVolume(float v)
{
    volume = (int)(v * 255.0f);
    AISetStreamVolLeft(volume);
    AISetStreamVolRight(volume);
    return 1;
}

// Constructor. Stream::opened tells whether the file could be opened.
extern "C" DvdStream* DvdStream__Construct_802630E8(DvdStream* self, const char* path, int looped)
{
    char dvdPath[256];
    OFF(void*, self, 0x28) = lbl_803826B8;
    strncpy(self->name, path, 0x1F);
    self->name[0x1F] = 0;
    OFF(void*, self, 0x28) = lbl_80382070;
    DvdStream__ConvertPath((const unsigned char*)path, (unsigned char*)dvdPath);
    self->statusPending = 0;
    self->looped = looped;
    self->playing = 0;
    self->prepared = 0;
    self->fileOpen = 0;
    self->error = 0;
    self->statusReady = 0;
    self->prepareResult = 0;
    self->streamStatus = 0;
    self->volume = 128;
    self->entry = DVDConvertPathToEntrynum(dvdPath);
    if (self->entry == -1) {
        self->opened = 0;
        return self;
    }
    int ok = DVDFastOpen(self->entry, &lbl_80404C60);
    if (ok) {
        self->fileOpen = 1;
        lbl_80404C9C.userData = self;
        lbl_80404C60.block.userData = self;
        self->preparing = 1;
        ok = PrepareStream(&lbl_80404C60, 0, 0, DvdStream__PrepareCallback);
    }
    if (!ok) self->opened = ok;
    else self->opened = 1;
    return self;
}

extern "C" void DvdStream__PrepareCallback(int result, DvdFileInfo* file)
{
    DvdStream* stream = (DvdStream*)file->block.userData;
    stream->preparing = 0;
    stream->prepareResult = result;
    if (result == 0) {
        stream->prepared = 1;
        stream->Play();
        if (!stream->looped) DVDStopStreamAtEndAsync(file, 0);
    }
}

extern "C" void DvdStream__CommandCallback(int result, DvdCommandBlock* command)
{
    DvdStream* stream = (DvdStream*)command->userData;
    stream->statusPending = 0;
    if (result != kDvdResultCanceled) stream->statusReady = 1;
    stream->streamStatus = result;
}

// Copies a path and turns its backslashes into slashes.
extern "C" void DvdStream__ConvertPath(const unsigned char* from, unsigned char* to)
{
    for (; *from; from++, to++) {
        if (*from == '\\') *to = '/';
        else *to = *from;
    }
    *to = 0;
}
