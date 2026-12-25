// The application: runs one AppState at a time, ticks the frame clock and plays back recorded input.
#define OWNS_801AADF0
#include "game/functions.h"

// A value of GameApp::recording that the header does not list: the player ended the playback.
enum { kPlaybackStopped = 4 };

extern "C" {
extern S32 lbl_8040564C;            // Timer__GetMilliseconds returns lbl_80405650 instead of the real time
extern S32 lbl_80405650;            // recorded time in milliseconds
extern S32 lbl_803D5260[];
void* memcpy_plain(void* to, const void* from, unsigned long size) asm("memcpy");
char* LoadFile(const char* name, S32* outSize, S32* outError) asm("File__LoadToBuffer");
int GameApp__SetCurrentLoop(GameApp* self, AppState* state);
void GameApp__EndCurrentLoop(GameApp* self);

// Copies the recorded state of the input device and returns its size. The copy starts one word into the device and is
// one word too long at the end: it overwrites the vtable pointer, which this compiler puts behind the members.
int GameApp__ReadRecordedInput(GameApp* self, char* data) {
    memcpy_plain((char*)(InputDevice*)self->recordDevice + 4, data, 0xE8);
    return 0xE8;
}

// One frame of the playback. The file holds for each frame the state of the device and the time; time -1 ends it.
void GameApp__PlaybackRecordedFrameTime(GameApp* self) {
    if (self->recording == GameApp::kPlayback) {
        if (self->recordSize == 0) {
            S32 error[2];
            char* data = LoadFile(self->recordName, &self->recordSize, error);
            self->recordData = data;
            self->recordCursor = data;
            lbl_8040564C = 1;
        }
        int size = GameApp__ReadRecordedInput(self, self->recordCursor);
        int pos = self->recordPos;
        char* cursor = self->recordCursor;
        int timePos = pos + size;
        int end = self->recordSize;
        self->recordPos = timePos;
        char* next = cursor + size;
        self->recordCursor = next;
        int time = *(S32*)(cursor + size);
        lbl_80405650 = time;
        self->recordCursor = next + 4;
        self->recordPos = timePos + 4;
        if (timePos + 4 >= end || time == -1) {
            self->recording = GameApp::kPlaybackDone;
            MemFree(self->recordData);
            lbl_8040564C = 0;
            lbl_80405650 = lbl_803D5260[0];
        }
    }
}

// Sets the use of recorded input (GameApp::Recording, 0 for none) and starts the clock with a step of 17 ms.
void GameApp__SetRecording(GameApp* self, int recording, const char* name, InputDevice* device) {
    self->recording = recording;
    self->recordSize = 0;
    self->recordPos = 0;
    self->recordCursor = 0;
    self->recordData = 0;
    if (name) strcpy(self->recordName, name);
    self->recordDevice = device;
    gTime.Reset(17);
}
}

GameApp::GameApp() {
    state = 0;
    nextState = 0;
    quit = 0;
    GameApp__SetRecording(this, 0, 0, 0);
}

int GameApp::Init() {
    GameApp__EndCurrentLoop(this);
    nextState = 0;
    return 1;
}

// START ends a playback.
int GameApp::Update() {
    if (state) {
        if (recording == kPlayback) {
            if (recordDevice->IsPressed(PADKEY_START) || recordDevice->IsPressed(14)) recording = kPlaybackStopped;
            else GameApp__PlaybackRecordedFrameTime(this);
            gTime.Tick();
        } else {
            gTime.Tick();
        }
        if (!state->Update() || quit) GameApp__EndCurrentLoop(this);
    } else {
        gTime.Tick();
    }
    if (!state && nextState && !quit) {
        if (!GameApp__SetCurrentLoop(this, nextState)) return 0;
        nextState = 0;
    }
    return state != 0;
}

int GameApp::Shutdown() {
    GameApp__EndCurrentLoop(this);
    return 1;
}

extern "C" {
// Ends the running state and starts another, or none. Returns 0 if it cannot start.
int GameApp__SetCurrentLoop(GameApp* self, AppState* state) {
    GameApp__EndCurrentLoop(self);
    self->state = state;
    if (state) return state->Init();
    return 1;
}

// Ends the running state and lets the game choose the next one: mode -1 for none when the program ends.
void GameApp__EndCurrentLoop(GameApp* self) {
    if (self->state) {
        int mode = self->state->Exit();
        self->state = 0;
        if (self->quit) mode = -1;
        self->SetMode(mode);
    }
}
}
