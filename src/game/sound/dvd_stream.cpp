// Streams that the disc hardware plays by itself (.adp files). There can be only one at a time.
#include "game/functions.h"
#include "game/files.h"
#include "game/sound.h"
#include "game/offset.h"

enum { kDvdResultCanceled = -3 };       // DVD_RESULT_CANCELED

extern "C" {
extern S32 lbl_804057A4;                    // never read
extern DvdFileInfo gDvdStreamFile;            // file of the stream
extern DvdCommandBlock gDvdStreamStatusBlock;        // for the status requests
extern const char dvdStreamVtable[] asm("_vt.9DvdStream");
extern const char streamVtable[] asm("_vt.6Stream");

int DVDCancel(DvdCommandBlock* block);
int DVDClose(DvdFileInfo* file);
int DVDGetDriveStatus();
int DVDConvertPathToEntrynum(const char* path);
}

extern "C" void fn_80262DAC(int value) { lbl_804057A4 = value; }

inline Stream::~Stream() {}

DvdStream::~DvdStream()
{
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    if (statusPending) DVDCancel(&gDvdStreamStatusBlock);
    if (prepared) {
        DVDCancel(&gDvdStreamFile.block);
        DVDCancelStreamAsync(&gDvdStreamFile.block, 0);
    }
    if (fileOpen) DVDClose(&gDvdStreamFile);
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

int DvdStream::GetPosition() { return AIGetStreamSampleCount(); }

int DvdStream::Stop(int unused)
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
        DVDGetStreamErrorStatusAsync(&gDvdStreamStatusBlock, DvdStream__StatusCallback);
    }
    if (!prepared && !preparing && !statusPending && !error) {
        prepareResult = 0;
        preparing = 1;
        DVDPrepareStreamAsync(&gDvdStreamFile, 0, 0, DvdStream__PrepareCallback);
    }
    return playing;
}

int DvdStream::Stream_v05() { return 1; }

int DvdStream::SetVolume(float level)
{
    volume = (int)(level * 255.0f);
    AISetStreamVolLeft(volume);
    AISetStreamVolRight(volume);
    return 1;
}

// Constructor. Stream::opened tells whether the file could be opened.
extern "C" DvdStream* DvdStream__Construct(DvdStream* self, const char* path, int looped)
{
    char dvdPath[256];
    OFF(const char*, self, 0x28) = streamVtable;
    strncpy(self->name, path, sizeof(self->name) - 1);
    self->name[sizeof(self->name) - 1] = 0;
    OFF(const char*, self, 0x28) = dvdStreamVtable;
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
    int ok = DVDFastOpen(self->entry, &gDvdStreamFile);
    if (ok) {
        self->fileOpen = 1;
        gDvdStreamStatusBlock.userData = self;
        gDvdStreamFile.block.userData = self;
        self->preparing = 1;
        ok = DVDPrepareStreamAsync(&gDvdStreamFile, 0, 0, DvdStream__PrepareCallback);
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
        if (!stream->looped) DVDStopStreamAtEndAsync(&file->block, 0);
    }
}

extern "C" void DvdStream__StatusCallback(int result, DvdCommandBlock* command)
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
