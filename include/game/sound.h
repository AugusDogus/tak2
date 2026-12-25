#ifndef GAME_SOUND_H
#define GAME_SOUND_H
#include "port/types.h"
#include "game/array.h"
#include "game/collision.h"
#include "game/check.h"
#include "game/files.h"                  // DvdFileInfo
#include "game/list.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/ring.h"
#include "math/vec.h"

// The classes stand in the order of the original, which decides the order of their vtables and of the copies of their inline members in
// the sound unit. Those members are in game/inline/sound_classes.h.

struct Mtx44;
class CActor;

class AmbientMixer;
class AxStream;
class SfxPlayer;
class Sfx3DPlayer;
class SoundBank;
class SoundDriver;
class SoundDriverGcn;
class SoundGroup;
class SoundOcclusion;
class Stream;
class Voice;
class VoiceReclaim;
struct EnvZoneDef;
struct MusicTrackDef;
struct RayMeshPair;
struct SoundBankSample;
struct SoundChannel;
struct SoundSample;
struct VoiceHandle;

// ---------------------------------------------------------------------------------------------
// Enums

// Results of SfxPlayer::GetKind, SoundGroup::GetKind and Voice::GetKind.
enum SoundKind {
    kSound2D = 0,
    kSound3D = 1
};

// Voice::state
enum VoiceState {
    kVoiceNew = 0,
    kVoicePlaying = 1,
    kVoiceStopped = 2,          // lost its channel, may be started again
    kVoiceFinished = 3          // SoundGroup__Update releases it
};

// SfxPlayer::state
enum SfxPlayerState {
    kPlayerOpen = 0,
    kPlayerFinishing = 1,       // waits for its voices to end
    kPlayerDone = 2             // CSoundMgr deletes it
};

// Index into gVoiceReclaimPolicies, last argument of Audio__CreateSoundGroup2D and Audio__CreateSoundGroup3D.
enum VoiceReclaimPolicy {
    kReclaimNone = 0,
    kReclaimFirst = 1,
    kReclaimRandom = 2,
    kReclaimQuietest = 3,
    kReclaimFarthest = 4
};

// Sfx3DPlayer::frameMode
enum SfxFrameMode {
    kFrameNone = 0,
    kFrameFollow = 1,           // the voices move with the frame at the source pointers
    kFrameFrozen = 2            // the last frame was copied, its owner may go away
};

// StreamQueue::fadeMode and AmbientMixer::state
enum StreamFadeMode {
    kStreamFadeIn = 0,
    kStreamFadeOut = 1,
    kStreamSteady = 2
};
enum AmbientState {
    kAmbientIdle = 0,
    kAmbientFadeIn = 1,
    kAmbientPlaying = 2,
    kAmbientFadeOut = 3
};

// StreamRequest::kind
enum StreamRequestKind {
    kStreamDvd = 0,             // DvdStream (.adp)
    kStreamUnsupported = 1,
    kStreamDelay = 2,           // only waits StreamRequest::delay ms
    kStreamAx = 3               // AxStream (.dsp)
};

// SoundVariation::mode
enum SoundVariationMode {
    kVariationRandom = 1,
    kVariationShuffle = 2,      // each entry once before any repeats
    kVariationSequential = 3    // next entry, one time in five a random one
};

// Reverb environments; the names are the strings that EaxEnvironment__FromName compares.
enum EaxEnvironment {
    kEaxNone = 0,
    kEaxPaddedCell = 2,
    kEaxRoom = 3,
    kEaxBathroom = 4,
    kEaxLivingRoom = 5,
    kEaxStoneRoom = 6,
    kEaxAuditorium = 7,
    kEaxConcertHall = 8,
    kEaxCave = 9,
    kEaxArena = 10,
    kEaxHangar = 11,
    kEaxCarpetedHallway = 12,
    kEaxHallway = 13,
    kEaxStoneCorridor = 14,
    kEaxAlley = 15,
    kEaxForest = 16,
    kEaxCity = 17,
    kEaxMountains = 18,
    kEaxQuarry = 19,
    kEaxPlain = 20,
    kEaxParkingLot = 21,
    kEaxSewerPipe = 22,
    kEaxUnderwater = 23
};

// ---------------------------------------------------------------------------------------------
// Hardware voices and sample formats

extern "C" {
extern const S32 kSampleFlag1;
extern const S32 kSampleFlag2;
extern const S32 kSampleFlag4;
extern const S32 kSampleDriverChannels;     // 0x10, the driver keeps the channels
extern const S32 kSampleFlag10000;
extern const S32 kSampleFlag20000;
extern const S32 kSampleFlag10000000;
extern const S32 kSampleFlag80000000;
extern const S32 kDefaultSampleFlags;       // 0x10007, unless the file says otherwise
}

// Sample encoding: flags (kSampleDriverChannels.. are its bits) and rate in Hz. Descriptive name.
struct SampleFormat {
    S32 flags;
    S32 rate;

    SampleFormat() { flags = kDefaultSampleFlags; rate = 22050; }
    SampleFormat(S32 f, S32 r) { flags = f; rate = r; }
    SampleFormat& operator=(const SampleFormat& o) { flags = o.flags; rate = o.rate; return *this; }

    int HasDriverChannels() { return HasFlag(kSampleDriverChannels); }
    void SetFlag10000(int on) { SetFlag(kSampleFlag10000, on); }
    void SetFlag20000(int on) { SetFlag(kSampleFlag20000, on); }
    void SetFlag10000000(int on) { SetFlag(kSampleFlag10000000, on); }

    // Behind the members that call them, which therefore do not have them inline.
    int HasFlag(int mask)
    {
        if (flags & mask) return 1;
        return 0;
    }
    void SetFlag(int mask, int on)
    {
        if (on) flags |= mask;
        else flags &= ~mask;
    }
};
SIZE_CHECK(SampleFormat, 0x8);

struct AdpcmCoefs {
    U16 a[8][2];
};
SIZE_CHECK(AdpcmCoefs, 0x20);

// AXPBADDR of the SDK. The addresses count nibbles.
struct AxVoiceAddr {
    U16 loop, format;
    U16 loopHi, loopLo;
    U16 endHi, endLo;
    U16 curHi, curLo;
};
SIZE_CHECK(AxVoiceAddr, 0x10);

// AXPBADPCM of the SDK: the decoder of a voice.
struct AxVoiceAdpcm {
    AdpcmCoefs coefs;
    U16 gain, predScale, yn1, yn2;
};
SIZE_CHECK(AxVoiceAdpcm, 0x28);

// AXPBADPCMLOOP of the SDK: the state of the decoder at the start of the loop.
struct AxVoiceAdpcmLoop {
    U16 predScale, yn1, yn2;
};
SIZE_CHECK(AxVoiceAdpcmLoop, 0x6);

// AXPBSRC of the SDK: the sample rate conversion of a voice.
struct AxVoiceSrc {
    U16 ratioHi, ratioLo;       // source rate / output rate, 16.16
    U16 currentAddressFrac;
    U16 lastSamples[4];
};
SIZE_CHECK(AxVoiceSrc, 0xE);

// AXPB::state of the SDK, set by AXSetVoiceState.
enum AxVoiceState {
    kAxVoiceStop = 0,
    kAxVoiceRun = 1
};

// AXVPB of the SDK, a hardware voice. Only the members that the game reads have names; all are in sdk/dolphin/ax.h.
struct _AXVPB {
    char unk_000[0x14];
    GP(void) userContext;       // 0x014, last argument of AXAcquireVoice
    char unk_018[0x12E];
    U16 state;                  // 0x146, pb.state, AxVoiceState
    char unk_148[0x5E];
    AxVoiceAddr addr;           // 0x1A6, pb.addr
    char unk_1B6[0x76];

    U32 Position() { return *(U32*)&addr.curHi; }
};
SIZE_CHECK(_AXVPB, 0x22C);
OFFSET_CHECK(_AXVPB, state, 0x146);
OFFSET_CHECK(_AXVPB, addr, 0x1A6);

// The end of AXFX_REVERBSTD of the SDK.
struct ReverbSettings {
    F32 coloration;
    F32 mix;
    F32 time;                   // seconds
    F32 damping;
    F32 preDelay;               // seconds
};
SIZE_CHECK(ReverbSettings, 0x14);

// AXFX_REVERBSTD of the SDK.
struct ReverbEffect {
    char work[0x13C];
    U8 tempDisable;             // 0x13C
    ReverbSettings settings;    // 0x140
};
SIZE_CHECK(ReverbEffect, 0x154);

// ARQRequest of the SDK: a queued transfer to or from ARAM.
struct AramRequest {
    GP(AramRequest) next;
    GP(void) owner;             // second argument of ARQPostRequest
    char unk_08[0x18];
};
SIZE_CHECK(AramRequest, 0x20);

// Head of a .dsp file (the SDK's DSPADPCM tool writes it).
struct DspAdpcmHeader {
    U32 sampleCount;
    U32 nibbleCount;
    U32 sampleRate;
    U16 loop, format;
    U32 loopStart, loopEnd, current;
    AdpcmCoefs coefs;           // 0x1C
    U16 gain, predScale, yn1, yn2;
    U16 loopPredScale, loopYn1, loopYn2;
    U16 pad[11];
};
SIZE_CHECK(DspAdpcmHeader, 0x60);

// Heap cell through which samples reach the driver. Descriptive name.
struct SoundDriverRef {
    GP(SoundDriverGcn) driver;
};

// Voice of the sound hardware in the driver's used or free list. Descriptive name.
struct AxVoiceNode {
    GP(AxVoiceNode) next;
    GP(AxVoiceNode) prev;
    GP(_AXVPB) voice;
};
SIZE_CHECK(AxVoiceNode, 0xC);

// ---------------------------------------------------------------------------------------------
// Sound banks ("SMOD" files, version 0x1004)

struct SoundBankSample {
    S32 offset;                 // from SoundBankData::sampleBase
    S32 size;
    S32 flags;                  // bit 0: looped
    GP(SoundSample) sample;     // made by SoundBank::LoadFromImage
};
SIZE_CHECK(SoundBankSample, 0x10);

// One playable sound: a sample and its random ranges. Name from the function names, not original.
struct SoundDef {
    GP(char) name;
    GP(SoundBankSample) sample;
    S8 minVolume, maxVolume;    // percent
    S8 minPitch, maxPitch;      // quarter semitones
    S8 panReduction;            // percent
    S8 innerRadius;             // percent of the range, full volume within it
    S8 unk_0E[2];
    U8 range;                   // 0x10, replaces Sound3DParams::range unless 0
    U8 unk_11[3];
};
SIZE_CHECK(SoundDef, 0x14);
OFFSET_CHECK(SoundDef, range, 0x10);

// Name that picks one of several sounds. Descriptive name.
struct SoundVariation {
    GP(char) name;
    S32 mode;                   // SoundVariationMode
    S32 count;
    U32 last;                   // shuffle: mask of the used entries; sequential: index
    GP(GP(SoundDef)) entries;
};
SIZE_CHECK(SoundVariation, 0x14);

// Relocated table block of a bank file. Descriptive name.
struct SoundBankData {
    S32 unk_00[2];
    S32 sampleCount;            // 0x08
    S32 soundCount;
    S32 variationCount;
    GP(SoundBankSample) samples;        // 0x14
    GP(SoundDef) sounds;                // sorted by name
    GP(SoundVariation) variations;      // sorted by name
    S32 sampleBase;             // 0x20, from the start of the file
};
SIZE_CHECK(SoundBankData, 0x24);
OFFSET_CHECK(SoundBankData, samples, 0x14);

// Head of a bank file.
struct SoundBankFile {
    S32 magic;                  // 'SMOD'
    S32 version;                // 0x1004
    char unk_08[0x18];
    S32 tableSize;              // 0x20
};
SIZE_CHECK(SoundBankFile, 0x24);

// Loaded bank, vtable 0x80382A40. Name from the function names, not original.
class SoundBank {
public:
    GP(SoundDriver) driver;
    S32 unloaded;               // SoundDriver::FreeUnloadedBanks may delete it
    GP(SoundBankData) data;
    // vtable pointer at 0x0C

    SoundBank(SoundDriver* driver);
    virtual int LoadTables(void* tables, int size);     // slot 0, 0x8025E670
    virtual int LoadFromImage(SoundBankFile* file);     // slot 1, 0x8025E894
    virtual ~SoundBank();                               // slot 2, 0x8025E378
};
SIZE_CHECK(SoundBank, 0x10);

// ---------------------------------------------------------------------------------------------
// Driver

// Ear of a view, vtable 0x80382A20. The function names call it a level scope. Descriptive name.
class SoundListener {
public:
    GP(Mtx44) view;
    Vec3f pos;                  // 0x04
    F32 time;
    Vec3f vel;                  // 0x14
    F32 speed;
    // vtable pointer at 0x24

    SoundListener(Mtx44* view);
    virtual void Update();                              // slot 0, 0x8025DFCC
    virtual ~SoundListener();                           // slot 1, 0x8026B4CC
};
SIZE_CHECK(SoundListener, 0x28);
OFFSET_CHECK(SoundListener, vel, 0x14);

// A sample playing on one hardware voice. Name from the function names, not original.
struct SoundChannel {
    F32 volume;
    F32 pan;                    // -1 left, 1 right
    F32 pitch;                  // semitones
    S32 sampleRate;
    S32 paused;                 // 0x10
    GP(SoundSample) sample;
    S32 unk_18;
    GP(AxVoiceNode) node;       // 0x1C
    S32 reverbOn;
    S32 dryOn;
    GP(SoundChannel) prev;      // 0x28
    GP(SoundChannel) next;

    SoundChannel();                         // not in the game
    SoundChannel(SoundSample* sample, AxVoiceNode* node);
    ~SoundChannel();                        // 0x8026298C, gives the node back

    float ReverbSend() { return reverbOn ? 1.0f : 0.0f; }
    float DrySend() { return dryOn ? 1.0f : 0.0f; }
};
SIZE_CHECK(SoundChannel, 0x30);
OFFSET_CHECK(SoundChannel, node, 0x1C);

// Abstract sound hardware, vtable 0x803828B0. Name from the function names, not original.
class SoundDriver {
public:
    RingRef<SoundBank> banks;
    S32 outputMode;             // 0x08, 1: stereo
    S32 listenerCount;
    GP(SoundListener) listeners[4];         // 0x10
    char path[0x40];            // 0x20
    // vtable pointer at 0x60

    SoundDriver();
    virtual ~SoundDriver();                             // slot 0, 0x8025EEB8
    virtual int Initialize(int unused) = 0;                  // slot 1
    virtual int Shutdown();                             // slot 2, 0x8025F050
    virtual int SetSampleRate(int rate, int unused) = 0;        // slot 3
    virtual int GetOutputMode();                        // slot 4, 0x8025EFEC
    virtual int SetOutputMode(int mode);                // slot 5, 0x8025EFF4
    virtual int SupportsOutputMode(int mode) = 0;       // slot 6
    virtual int GetMaxChannels() = 0;                   // slot 7
    virtual unsigned GetTime();                         // slot 8, 0x8025F088, ms
    virtual void Update();                              // slot 9, 0x8025F0A8
    virtual int StreamExists(const char* name) = 0;     // slot 10
    virtual Stream* OpenStream(const char* name, SampleFormat* format, int looped, int ax) = 0;     // slot 11
    virtual int SoundDriver_v12();                      // slot 12, 0x8026B500
    virtual SoundBank* LoadBank(const char* name);           // slot 13, 0x8025F114
    virtual int GetBankCount();                         // slot 14, 0x8025F378
    virtual int UnloadBank(SoundBank* bank);            // slot 15, 0x8025F384
    virtual int UnloadAllBanks();                       // slot 16, 0x8025F3D8
    virtual SoundSample* CreateSample(SoundBank* bank, void* data, int size) = 0;   // slot 17
    virtual SoundDef* FindSound(const char* name, GP(SoundBank)* bank);             // slot 18, 0x8025FE88
    virtual int PushListener(Mtx44* view);            // slot 19, 0x8025F480, adds a listener
    virtual int PopAllListeners();                    // slot 20, 0x8025F50C
    virtual int GetListenerCount();                     // slot 21, 0x8025F58C
    virtual SoundListener* GetListener(int i);          // slot 22, 0x8025F594
    virtual SoundListener* NearestListener(Vec3f* pos); // slot 23, 0x8025F5A4
    virtual float ListenerDistanceSq(Vec3f* pos);       // slot 24, 0x8025F6D4
    virtual void PauseChannels();                       // slot 25, 0x8025F85C
    virtual void ResumeChannels();                      // slot 26, 0x8025F918
    virtual void BeginEnvironments();                   // slot 27, 0x8026B508
    virtual void AddEnvironment(int env);               // slot 28, 0x8026B50C
    virtual void EndEnvironments();                     // slot 29, 0x8026B510
    virtual int SetReverbEnvironment(int env, float gain) = 0;                      // slot 30
    virtual int GetMusicTrackCount();                   // slot 31, 0x8026B514
    virtual MusicTrackDef* GetMusicTrackDef(int i);     // slot 32, 0x8026B51C
    virtual const char* GetAxStreamExtension() = 0;     // slot 33
    virtual const char* GetDvdStreamExtension() = 0;    // slot 34
    virtual const char* GetBankDirectory() = 0;         // slot 35
    virtual const char* GetStreamDirectory() = 0;       // slot 36
    virtual void SuspendForMovie();                     // slot 37, 0x8026B524
    virtual void ResumeAfterMovie();                    // slot 38, 0x8026B528
    virtual SoundBank* CreateBank();                    // slot 39, 0x8025FC6C
    virtual void FreeUnloadedBanks();                   // slot 40, 0x8025FCA4
    virtual void DestroyBank(SoundBank* bank);          // slot 41, 0x8025FE48
    virtual SoundListener* CreateListener(Mtx44* view); // slot 42, 0x8025F7E4
    virtual void DestroyListener(SoundListener* listener);                        // slot 43, 0x8025F81C
};
SIZE_CHECK(SoundDriver, 0x64);
OFFSET_CHECK(SoundDriver, listeners, 0x10);
OFFSET_CHECK(SoundDriver, path, 0x20);

// The GameCube driver, vtable 0x80382740. Descriptive name.
class SoundDriverGcn : public SoundDriver {
public:
    GP(SoundDriverRef) ref;     // 0x64
    S32 aramStart;
    S32 aramSilence;            // 0x6C, 0x400 zero bytes, loop address of samples without a loop
    S32 aramTop;                // 0x70
    S32 aramSize;
    S32 aramEnd;
    AxVoiceNode nodes[64];      // 0x7C
    S32 reverbEnvironment;      // 0x37C, EaxEnvironment
    F32 reverbGain;
    GP(AxStream) axStream;      // 0x384
    ReverbEffect reverb;        // 0x388, its settings come from gReverbPresets
    List<SoundChannel> channels;       // 0x4DC, channels of samples with format flag 0x10
    List<AxVoiceNode> usedNodes;       // 0x4EC
    List<AxVoiceNode> freeNodes;       // 0x4FC

    SoundDriverGcn();
    static void SetRatio(AxVoiceSrc& src, float ratio);
    virtual ~SoundDriverGcn();                          // slot 0, 0x80261388
    virtual int Initialize(int unused);                      // slot 1, 0x8026157C
    virtual int Shutdown();                             // slot 2, 0x80261728
    virtual int SetSampleRate(int rate, int unused);         // slot 3, 0x8026176C
    virtual int GetOutputMode();                        // slot 4, 0x8026181C
    virtual int SetOutputMode(int mode);                // slot 5, 0x8026184C
    virtual int SupportsOutputMode(int mode);           // slot 6, 0x802618C0
    virtual int GetMaxChannels();                       // slot 7, 0x802618E0
    virtual void Update();                              // slot 9, 0x802618E8
    virtual int StreamExists(const char* name);         // slot 10, 0x802619E4
    virtual Stream* OpenStream(const char* name, SampleFormat* format, int looped, int ax);         // slot 11, 0x80261A90
    virtual SoundSample* CreateSample(SoundBank* bank, void* data, int size);       // slot 17, 0x80261BE0
    virtual void PauseChannels();                       // slot 25, 0x80261CD4
    virtual void ResumeChannels();                      // slot 26, 0x80261D20
    virtual int SetReverbEnvironment(int env, float gain);                          // slot 30, 0x80261DF0
    virtual const char* GetAxStreamExtension();         // slot 33, 0x8026B52C, ".dsp"
    virtual const char* GetDvdStreamExtension();        // slot 34, 0x8026B538, ".adp"
    virtual const char* GetBankDirectory();             // slot 35, 0x8026B544, "sound\"
    virtual const char* GetStreamDirectory();           // slot 36, 0x8026B550, "data_gcn\stream\"
    virtual SoundBank* CreateBank();                    // slot 39, 0x80261D6C
    virtual void DestroyBank(SoundBank* bank);          // slot 41, 0x80261DA4
};
SIZE_CHECK(SoundDriverGcn, 0x50C);
OFFSET_CHECK(SoundDriverGcn, nodes, 0x7C);
OFFSET_CHECK(SoundDriverGcn, axStream, 0x384);
OFFSET_CHECK(SoundDriverGcn, reverb, 0x388);
OFFSET_CHECK(SoundDriverGcn, channels, 0x4DC);

// ---------------------------------------------------------------------------------------------
// Samples

// ADPCM sample in ARAM, vtable 0x80382728. Descriptive name.
class SoundSampleData {
public:
    GP(SoundDriverRef) ref;
    SampleFormat format;
    U32 start;                  // 0x0C, ARAM address in nibbles
    AxVoiceAddr addr;           // 0x10
    AxVoiceAdpcm adpcm;         // 0x20
    AxVoiceAdpcmLoop adpcmLoop; // 0x48
    // vtable pointer at 0x50

    SoundSampleData(SoundDriverRef* ref, const DspAdpcmHeader* header, U32 aram, const SampleFormat* format);
    virtual ~SoundSampleData();             // slot 0, 0x80262D78
};
SIZE_CHECK(SoundSampleData, 0x54);
OFFSET_CHECK(SoundSampleData, adpcm, 0x20);
OFFSET_CHECK(SoundSampleData, adpcmLoop, 0x48);

// Sample with the channels that play it, vtable 0x80382710. Descriptive name.
struct SoundSample : public SoundSampleData {
    List<SoundChannel> channels;       // 0x54

    SoundSample(SoundDriverRef* ref, const DspAdpcmHeader* header, U32 aram, const SampleFormat* format)
        : SoundSampleData(ref, header, aram, format) {}
    virtual ~SoundSample();                 // slot 0, 0x8026B55C
};
SIZE_CHECK(SoundSample, 0x64);
OFFSET_CHECK(SoundSample, channels, 0x54);

// ---------------------------------------------------------------------------------------------
// Streams

// Music or speech from the disc, vtable 0x803826B8. Descriptive name.
class Stream {
public:
    char name[0x20];
    S32 opened;                 // 0x20
    S32 entry;                  // DVD entry number
    // vtable pointer at 0x28

    Stream(const char* name);
    virtual ~Stream();                                  // slot 0, 0x8026B62C
    virtual int Play() = 0;                             // slot 1
    virtual int Stop(int unused) = 0;                        // slot 2
    virtual int Update() = 0;                           // slot 3, 0 when the stream has ended
    virtual int GetPosition() = 0;                      // slot 4, samples or nibbles played, negative before the start
    virtual int Stream_v05() = 0;                       // slot 5
    virtual int SetVolume(float volume) = 0;            // slot 6
    virtual int SetEffectSend(float reverb, float dry); // slot 7, 0x8026B660
    virtual int GetError() = 0;                         // slot 8
};
SIZE_CHECK(Stream, 0x2C);

// ---------------------------------------------------------------------------------------------
// Voices and groups

// Reference to a Voice that outlives it. The game and its scripts keep it in an S32, 0 for no sound. Name from the function names, not original.
struct VoiceHandle {
    GP(Voice) voice;            // 0 when the voice is gone

    VoiceHandle(Voice* voice);
    ~VoiceHandle();                         // 0x8026A5CC
    void* operator new(unsigned size);    // from gVoiceHandlePool
    void operator delete(void* p);          // 0x8026A9B0, back to gVoiceHandlePool
};
SIZE_CHECK(VoiceHandle, 0x4);

// One started sound of a player, vtable 0x80382648. Name from the function names, not original.
class Voice {
public:
    GP(SfxPlayer) player;
    GP(SoundDef) def;
    GP(SoundChannel) channel;   // 0x08
    S32 oneShot;                // the sample is not looped
    S32 looped;                 // 0x10
    S32 retryDelay;             // ms
    S32 nextRetry;
    S32 locked;                 // 0x1C, > 0: never reclaimed
    S32 state;                  // 0x20, VoiceState
    U32 nextUpdate;
    U32 startTime;              // 0x28
    F32 randomVolume;
    F32 randomPitch;            // 0x30
    F32 volume;
    F32 reverb;                 // 0x38
    F32 dry;
    F32 pitch;                  // 0x40
    S32 paused;
    GP(VoiceHandle) handle;     // 0x48
    GP(Voice) prev;
    GP(Voice) next;             // 0x50
    // vtable pointer at 0x54

    Voice(SfxPlayer* player, SoundDef* def);
    virtual ~Voice();                                   // slot 0, 0x80268434
    virtual int GetKind() = 0;                          // slot 1, SoundKind
    virtual int Start();                                // slot 2, 0x80268614, 0: out of range
    virtual void Update(unsigned now);                  // slot 3, 0x8026865C
    virtual int PlayChannel(int now);                   // slot 4, 0x80268854
    virtual void RandomizeVariation();                  // slot 5, 0x80268A1C
    virtual float ComputeVolume();                      // slot 6, 0x80268A5C
    virtual float ComputePitch();                       // slot 7, 0x80268AD8
    virtual void ApplyVolume();                         // slot 8, 0x80268B18
    virtual void ApplyEffectSend();                     // slot 9, 0x80268B6C
    virtual void ApplyPitch();                          // slot 10, 0x80268C28
    virtual void ApplyAll();                            // slot 11, 0x80268C7C
};
SIZE_CHECK(Voice, 0x58);
OFFSET_CHECK(Voice, state, 0x20);
OFFSET_CHECK(Voice, volume, 0x34);
OFFSET_CHECK(Voice, handle, 0x48);

// Voices that share a number of channels, vtable 0x80382618. Name from "Sound Group %s used a maximum of %d voices of %d".
class SoundGroup {
public:
    GP(SoundDriver) driver;
    char name[0x40];
    GP(VoiceReclaim) reclaim;   // 0x44
    List<Voice> voices;    // 0x48
    S32 maxChannels;            // 0x58
    S32 peakChannels;
    S32 reclaimCount;           // times that no channel was free
    // vtable pointer at 0x64

    SoundGroup(const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim);
    virtual int GetKind() = 0;                          // slot 0, SoundKind
    virtual Voice* NewVoice(SfxPlayer* player, SoundDef* def) = 0;                  // slot 1
    virtual void FreeVoice(Voice* voice) = 0;           // slot 2
    virtual ~SoundGroup();                              // slot 3, 0x80268DB8
};
SIZE_CHECK(SoundGroup, 0x68);
OFFSET_CHECK(SoundGroup, voices, 0x48);

// Second name of a group. Descriptive name.
struct SoundGroupAlias {
    char name[0x40];
    GP(SoundGroup) group;

    SoundGroupAlias(const char* name, SoundGroup* group);
    ~SoundGroupAlias() {}
};
SIZE_CHECK(SoundGroupAlias, 0x44);

// ---------------------------------------------------------------------------------------------
// Players

// Makes and controls the voices of one owner, vtable 0x803825E0. Name from the function names, not original.
class SfxPlayer {
public:
    char name[0x20];
    GP(SoundDriver) driver;     // 0x20
    GP(SoundGroup) group;
    S32 state;                  // 0x28, SfxPlayerState
    F32 volume;
    F32 pitch;                  // 0x30
    GP(SfxPlayer) prev;
    GP(SfxPlayer) next;         // 0x38
    // vtable pointer at 0x3C

    SfxPlayer(const char* name, SoundDriver* driver, SoundGroup* group);
    virtual int GetKind() = 0;                          // slot 0, SoundKind
    virtual VoiceHandle* CreateVoiceForSound(const char* name);                     // slot 1, 0x80264854
    virtual int Activate();                             // slot 2, 0x80264B68, no new voices: ends with the last one
    virtual void Update();                              // slot 3, 0x80264BB8
    virtual ~SfxPlayer();                               // slot 4, 0x802647F4
};
SIZE_CHECK(SfxPlayer, 0x40);
OFFSET_CHECK(SfxPlayer, driver, 0x20);
OFFSET_CHECK(SfxPlayer, prev, 0x34);

// Voice with a fixed pan, vtable 0x80382570. Name from the function names, not original.
class Voice2D : public Voice {
public:
    F32 pan;                    // 0x58

    Voice2D(SfxPlayer* player, SoundDef* def);
    virtual ~Voice2D();                                 // slot 0, 0x80267670
    virtual int GetKind();                              // slot 1, 0x802676A0
    virtual void ApplyAll();                            // slot 11, 0x8026772C
};
SIZE_CHECK(Voice2D, 0x5C);

// vtable 0x80382538. Name from the function names, not original.
class Sfx2DPlayer : public SfxPlayer {
public:
    Sfx2DPlayer(const char* name, SoundDriver* driver, SoundGroup* group);
    virtual int GetKind();                              // slot 0, 0x8026B668
    virtual ~Sfx2DPlayer();                             // slot 4, 0x80263FAC
};
SIZE_CHECK(Sfx2DPlayer, 0x40);

// Effect of one surface type on a sound behind it. Descriptive name.
struct SurfaceOcclusion {
    F32 volume;
    F32 pitch;
};
SIZE_CHECK(SurfaceOcclusion, 0x8);

// Distance, doppler and occlusion settings. Name from the function names, not original.
struct Sound3DParams {
    F32 reverb;                 // first value of Voice::reverb
    F32 dry;
    F32 range;                  // 0x08, silent beyond it
    F32 panScale;
    F32 unk_10;
    S32 doppler;                // on or off
    F32 speedOfSound;           // 0x18, 343
    S32 updateInterval;         // ms
    GP(SoundOcclusion) occlusion;           // 0x20
    S32 loopOcclusionDelay;     // ms between the tests of a looped voice
    S32 occlusionDelay;         // 0x28, the same for other voices, 0: test once

    Sound3DParams();
};
SIZE_CHECK(Sound3DParams, 0x2C);

// Voice at a position, vtable 0x803824C8. Name from the function names, not original.
class Voice3D : public Voice {
public:
    Vec3f pos;                  // 0x58
    Vec3f vel;
    GP(const Vec3f) posSource;  // 0x70, copied to pos at each update
    GP(const Vec3f) velSource;
    Vec3f worldPos;             // 0x78
    Vec3f worldVel;
    F32 panReductionOffset;     // 0x90, added to SoundDef::panReduction
    F32 innerRadiusOffset;      // 0x94, added to SoundDef::innerRadius
    F32 range;                  // 0x98, 0: use Sound3DParams::range
    F32 distanceGain;
    F32 pan;                    // 0xA0
    F32 dopplerPitch;           // semitones
    F32 occlusionVolume;        // 0xA8
    F32 occlusionPitch;         // scales dopplerPitch
    U32 nextOcclusionTest;      // 0xB0

    Voice3D(SfxPlayer* player, SoundDef* def);
    virtual ~Voice3D();                                 // slot 0, 0x80267850
    virtual int GetKind();                              // slot 1, 0x80267880
    virtual int Start();                                // slot 2, 0x80267AA4
    virtual void Update(unsigned now);                  // slot 3, 0x80267AF0
    virtual int PlayChannel(int now);                   // slot 4, 0x80267A1C
    virtual void RandomizeVariation();                  // slot 5, 0x80267B70
    virtual float ComputeVolume();                      // slot 6, 0x80267BC4
    virtual float ComputePitch();                       // slot 7, 0x80267C00
    virtual void ApplyVolume();                         // slot 8, 0x80267D18
    virtual void ApplyPitch();                          // slot 10, 0x80267D38
    virtual void ApplyAll();                            // slot 11, 0x80267D58
};
SIZE_CHECK(Voice3D, 0xB4);
OFFSET_CHECK(Voice3D, posSource, 0x70);
OFFSET_CHECK(Voice3D, range, 0x98);
OFFSET_CHECK(Voice3D, nextOcclusionTest, 0xB0);

// Player whose voices may move with a frame, vtable 0x80382490. Name from the function names, not original.
class Sfx3DPlayer : public SfxPlayer {
public:
    Sound3DParams params;       // 0x40
    S32 frameMode;              // 0x6C, SfxFrameMode
    Mtx33 frameRot;             // 0x70
    GP(const Mtx33) frameRotSource; // 0x94
    Vec3f framePos;             // 0x98
    GP(const Vec3f) framePosSource; // 0xA4
    GP(const Vec3f) frameVelSource; // 0xA8

    Sfx3DPlayer(const char* name, SoundDriver* driver, SoundGroup* group);
    virtual int GetKind();                              // slot 0, 0x8026B670
    virtual int Activate();                             // slot 2, 0x80264324
    virtual void Update();                              // slot 3, 0x80264304
    virtual ~Sfx3DPlayer();                             // slot 4, 0x802640AC
};
SIZE_CHECK(Sfx3DPlayer, 0xAC);
OFFSET_CHECK(Sfx3DPlayer, frameMode, 0x6C);
OFFSET_CHECK(Sfx3DPlayer, framePosSource, 0xA4);

// Player that has at most one voice per sound name, vtable 0x80382458. Name from the function names, not original.
class ActorSfxPlayer : public Sfx3DPlayer {
public:
    ActorSfxPlayer(const char* name, SoundDriver* driver, SoundGroup* group);
    virtual VoiceHandle* CreateVoiceForSound(const char* name);                     // slot 1, 0x80264548
    virtual ~ActorSfxPlayer();                          // slot 4, 0x802644B0
};
SIZE_CHECK(ActorSfxPlayer, 0xAC);

// ---------------------------------------------------------------------------------------------
// Environment sounds

// Record of a level's zone table (database type 0x601). Descriptive name.
struct EnvZoneDef {
    S32 flags;                  // bit 0: stereo background
    Vec3f halfSize;
    Vec3f pos;                  // 0x10
    Mtx33 rot;                  // 0x1C
    char environment[0x20];     // 0x40, an EaxEnvironment name
    F32 reverbGain;             // 0x60
    char ambientName[0x20];
    F32 ambientVolume;          // 0x84
    S32 minDelay, maxDelay;
    F32 fadeIn;                 // 0x90
    F32 fadeOut;
    F32 falloff;                // 0x98, part of the box in which the reverb decreases
};
SIZE_CHECK(EnvZoneDef, 0x9C);
OFFSET_CHECK(EnvZoneDef, environment, 0x40);

// Background sound of a zone. Name from the function names, not original.
struct AmbientTrack {
    char name[0x20];            // "" for none
    S32 stereo;                 // 0x20, plays name + "L" and name + "R"
    F32 volume;
    S32 minDelay, maxDelay;     // 0x28, ms between plays, both 0: looped
    F32 fadeIn;                 // 0x30, seconds
    F32 fadeOut;

    AmbientTrack() {}
    AmbientTrack(const EnvZoneDef* def);
};
SIZE_CHECK(AmbientTrack, 0x38);

// Box with a reverb and a background sound, vtable 0x80382418. Descriptive name.
class EnvZone : public ZoneBox {
public:
    F32 volume;                 // 0x60, the smallest zone wins
    S32 environment;            // EaxEnvironment
    F32 reverbGain;
    S32 hasFalloff;             // 0x6C
    F32 innerRadius;            // full gain within it
    F32 falloffScale;           // 1 / width of the falloff
    AmbientTrack ambient;       // 0x78

    EnvZone(int id, const ObbShape* box, int environment, float reverbGain, const AmbientTrack* ambient, float falloff);
    virtual ~EnvZone();                                 // slot 0, 0x8026B678
    virtual int IsActive();                             // slot 4, 0x8026B6AC
};
SIZE_CHECK(EnvZone, 0xB0);
OFFSET_CHECK(EnvZone, ambient, 0x78);

// One sound that an EnvSoundSpawner asks for. Descriptive name.
struct EnvSoundSpawn {
    Vec3f pos;
    Vec3f vel;
    F32 volume;                 // 0x18
    F32 pitch;
    F32 panReductionOffset;
    F32 innerRadiusOffset;
};
SIZE_CHECK(EnvSoundSpawn, 0x28);

// Decides when and where a scattered sound plays, vtable 0x80382AA8. Descriptive name.
class EnvSoundSpawner {
public:
    // vtable pointer at 0x00
    virtual ~EnvSoundSpawner();                         // slot 0, 0x8026B9DC
    virtual int Spawn(SoundListener* listener, unsigned now, EnvSoundSpawn* out) = 0;                   // slot 1
};
SIZE_CHECK(EnvSoundSpawner, 0x4);

// Random places around the listener, vtable 0x803823F8, never created. Descriptive name.
class RandomSoundSpawner : public EnvSoundSpawner {
public:
    F32 height;                 // 0x04
    F32 radius;
    S32 minDelay, maxDelay;     // 0x0C, ms
    F32 volume;                 // 0x14
    F32 volumeVariation;
    F32 pitch;                  // 0x1C
    F32 pitchVariation;
    F32 panReductionOffset;
    F32 innerRadiusOffset;      // 0x28
    U32 nextSpawn;

    virtual ~RandomSoundSpawner();                      // slot 0, 0x8026B6B4
    virtual int Spawn(SoundListener* listener, unsigned now, EnvSoundSpawn* out);   // slot 1, 0x8026590C
};
SIZE_CHECK(RandomSoundSpawner, 0x30);

// Record of a level's emitter table (database type 0x600). Descriptive name.
struct EnvSoundDef {
    S32 unk_00;
    char name[0x20];            // 0x04
    Vec3f pos;                  // 0x24
    F32 range;                  // 0x30, 0: Sound3DParams::range
    S32 minDelay, maxDelay;     // seconds
    F32 volume;                 // 0x3C
    F32 pitch;
    F32 panReductionOffset;
    F32 innerRadiusOffset;      // 0x48
};
SIZE_CHECK(EnvSoundDef, 0x4C);
OFFSET_CHECK(EnvSoundDef, pos, 0x24);

// vtable 0x803823D0. Name from the function names, not original.
class EnvSoundSource {
public:
    char name[0x20];
    GP(VoiceHandle) voice;      // 0x20, only while a looped sound plays
    S32 enabled;
    // vtable pointer at 0x28

    EnvSoundSource(const char* name);
    virtual ~EnvSoundSource();                          // slot 0, 0x80265AF8
    virtual int GetKind() = 0;               // slot 1
    virtual void StopVoice();                           // slot 2, 0x80265B44

    int HasVoice() const { return voice != 0; }
};
SIZE_CHECK(EnvSoundSource, 0x2C);

// Fixed emitter with a hearing range, vtables 0x803823A8 and 0x80382368. Descriptive name.
class EnvSoundEmitter : public EnvSoundSource, public ZoneSphere {
public:
    F32 volume;                 // 0x44
    F32 pitch;
    F32 panReductionOffset;
    F32 innerRadiusOffset;      // 0x50
    S32 minDelay, maxDelay;     // ms between plays, both 0: looped
    U32 nextPlay;               // 0x5C, ms

    EnvSoundEmitter(int id, const char* name, const Vec3f* pos, float range, float volume, float pitch, float panReductionOffset,
                    float innerRadiusOffset, int minDelay, int maxDelay);
    virtual ~EnvSoundEmitter();                         // slot 0, 0x8026B6E8
    virtual int GetKind();                   // slot 1, 0x8026B724
    virtual int IsActive();                             // zone slot 4, 0x8026B72C

    int IsTimed() const { return minDelay != 0 && maxDelay != 0; }
};
SIZE_CHECK(EnvSoundEmitter, 0x60);
OFFSET_CHECK(EnvSoundEmitter, volume, 0x44);
OFFSET_CHECK(EnvSoundEmitter, nextPlay, 0x5C);

// Scattered sound of a spawner, vtable 0x80382340, never created. Name from the function names, not original.
class EnvSoundPoint : public EnvSoundSource {
public:
    char unk_2C[8];
    GP(EnvSoundSpawner) spawner;            // 0x34
    EnvSoundSpawn spawn;        // 0x38
    GP(EnvSoundPoint) prev;     // 0x60
    GP(EnvSoundPoint) next;

    EnvSoundPoint(const char* name);        // not in the game
    virtual ~EnvSoundPoint();                           // slot 0, 0x80265F3C
    virtual int GetKind();                   // slot 1, 0x8026B734
};
SIZE_CHECK(EnvSoundPoint, 0x68);
OFFSET_CHECK(EnvSoundPoint, spawn, 0x38);
OFFSET_CHECK(EnvSoundPoint, next, 0x64);

// ---------------------------------------------------------------------------------------------
// Fade curves

// Time curve with an amplitude, vtable 0x80382318. Descriptive name.
class FadeCurve {
public:
    F32 scale;
    F32 start;
    // vtable pointer at 0x08

    FadeCurve();                            // from 0 on, full amplitude
    virtual ~FadeCurve();                   // slot 0, 0x8026B73C
    virtual void SetStart(float now);       // slot 1, 0x8026B770
    virtual float Evaluate(float t) = 0;    // slot 2

    float Get(float now) { return scale * Evaluate(now - start); }
};
SIZE_CHECK(FadeCurve, 0xC);

// Curve that takes length seconds. The code has no trace of its vtable, but its constructor and destructor run between those of
// FadeCurve and of the two curves below. Descriptive name.
class TimedCurve : public FadeCurve {
public:
    S32 unk_0C;
    F32 length;                 // 0x10

    TimedCurve();                           // takes one second
    virtual ~TimedCurve();

    void SetLength(float l) { length = l; }
    void Go(float now) { SetStart(now); }
};
SIZE_CHECK(TimedCurve, 0x14);

// Falls from 1 to 0 over length seconds, vtable 0x803822F0. Descriptive name.
class FadeOutCurve : public TimedCurve {
public:
    FadeOutCurve();
    bool IsDone(float now);                 // whether it has run for its whole length
    virtual ~FadeOutCurve();                // slot 0, 0x8026B778
    virtual float Evaluate(float t);        // slot 2, 0x802670C4
};
SIZE_CHECK(FadeOutCurve, 0x14);

// Rises from 0 to 1 over length seconds, vtable 0x803822C8. Descriptive name.
class FadeInCurve : public TimedCurve {
public:
    FadeInCurve();
    bool IsDone(float now);                 // whether it has run for its whole length
    virtual ~FadeInCurve();                 // slot 0, 0x8026B7AC
    virtual float Evaluate(float t);        // slot 2, 0x80267114
};
SIZE_CHECK(FadeInCurve, 0x14);

// ---------------------------------------------------------------------------------------------
// Environment sound player

// Fades between the background sounds. Name from the function names, not original.
class AmbientMixer {
public:
    GP(SfxPlayer) player;
    GP(VoiceHandle) left;       // or the only voice
    GP(VoiceHandle) right;
    S32 state;                  // 0x0C, AmbientState
    FadeInCurve fadeIn;         // 0x10
    FadeOutCurve fadeOut;       // 0x24
    AmbientTrack current;       // 0x38
    AmbientTrack pending;       // 0x70
    U32 nextTrigger;            // 0xA8, ms, 0 for a looped track

    AmbientMixer();
    ~AmbientMixer();                        // 0x80264D64
};
SIZE_CHECK(AmbientMixer, 0xAC);
OFFSET_CHECK(AmbientMixer, current, 0x38);
OFFSET_CHECK(AmbientMixer, pending, 0x70);

// Search result, sorted by zone id.
struct ZoneHits {
    GP(GP(Zone)) data;
    S32 count;

    EnvSoundEmitter* At(int i) const { return (EnvSoundEmitter*)(Zone*)data[i]; }
    EnvSoundEmitter* Get(int i) const { return (EnvSoundEmitter*)(i < count ? (Zone*)data[i] : 0); }
};
SIZE_CHECK(ZoneHits, 0x8);

// Emitters that one listener hears, now and at the last update. Descriptive name.
struct EnvSourceLists {
    ZoneHits lists[2];
    GP(ZoneHits) now;      // 0x10
    GP(ZoneHits) old;
    S32 capacity;               // 0x18
};
SIZE_CHECK(EnvSourceLists, 0x1C);

// Player of the environment sounds ("SfxEnv"), vtable 0x80382290. Name from the function names, not original.
class SfxEnvPlayer : public Sfx3DPlayer {
public:
    S32 skipUpdate;             // 0xAC, once after the start
    GP(ZoneGrid) zones;    // 0xB0, of EnvZone
    S32 nextZoneId;
    GP(GP(EnvZone)) foundZones; // 0xB8
    S32 foundCapacity;
    S32 defaultEnvironment;     // 0xC0, EaxEnvironment
    F32 defaultReverbGain;
    S32 environment;            // 0xC8, in the driver
    F32 reverbGain;
    AmbientMixer mixer;         // 0xD0
    GP(ZoneGrid) emitters; // 0x17C, of EnvSoundEmitter
    S32 nextEmitterId;
    EnvSourceLists sources[4];  // 0x184, for each listener
    List<EnvSoundPoint> points;        // 0x1F4
    U32 nextUpdate;             // 0x204, ms
    S32 paused;                 // 0x208

    SfxEnvPlayer(const char* name, SoundDriver* driver, SoundGroup* group);
    virtual void Update();                              // slot 3, 0x802666E0
    virtual ~SfxEnvPlayer();                            // slot 4, 0x80266210
};
SIZE_CHECK(SfxEnvPlayer, 0x20C);
OFFSET_CHECK(SfxEnvPlayer, zones, 0xB0);
OFFSET_CHECK(SfxEnvPlayer, mixer, 0xD0);
OFFSET_CHECK(SfxEnvPlayer, emitters, 0x17C);
OFFSET_CHECK(SfxEnvPlayer, points, 0x1F4);
OFFSET_CHECK(SfxEnvPlayer, paused, 0x208);

// ---------------------------------------------------------------------------------------------
// Stream queues

typedef void (*StreamCallback)(void* user, Stream* stream);

// Entry of a StreamQueue. Descriptive name.
struct StreamRequest {
    S32 kind;                   // StreamRequestKind
    char name[0x44];
    S32 delay;                  // 0x48, ms
    F32 fadeIn;                 // seconds
    S32 looped;                 // 0x50
    F32 reverb;
    GFN(void, onStart, (void* user, Stream* stream));   // 0x58
    GFN(void, onStop, (void* user, Stream* stream));
    GP(void) user;
    GP(StreamRequest) prev;     // 0x64
    GP(StreamRequest) next;
};
SIZE_CHECK(StreamRequest, 0x6C);
OFFSET_CHECK(StreamRequest, looped, 0x50);
OFFSET_CHECK(StreamRequest, prev, 0x64);

// Plays queued streams one after the other, vtable 0x80382250. Name from the function names, not original.
class StreamQueue {
public:
    GP(SoundDriver) driver;
    S32 hasPath;
    char path[0x40];            // 0x08, prefix of the stream names
    F32 volume;                 // 0x48
    F32 trackVolume;
    S32 fadeMode;               // 0x50, StreamFadeMode
    FadeInCurve fadeIn;         // 0x54
    FadeOutCurve fadeOut;       // 0x68
    S32 cycle;                  // 0x7C, started requests go to the end of the queue
    GP(Stream) stream;          // 0x80
    S32 paused;
    S32 delayFrames;            // 0x88
    U32 nextUpdate;             // ms
    GFN(void, onStart, (void* user, Stream* stream));   // 0x90
    GFN(void, onStop, (void* user, Stream* stream));
    GP(void) user;              // 0x98
    S32 started;                // onStart has been called
    List<StreamRequest> requests;      // 0xA0
    // vtable pointer at 0xB0

    StreamQueue();
    virtual ~StreamQueue();                             // slot 0, 0x80260044
    virtual int Initialize(SoundDriver* d);             // slot 1, 0x80260120
    virtual void Shutdown();                            // slot 2, 0x8026012C
    virtual void Queue(const char* name, int looped, float fadeIn, float reverb) = 0;   // slot 3
    virtual void Update();                              // slot 4, 0x802606C8
    virtual int GetStreamError();                       // slot 5, 0x80261108
};
SIZE_CHECK(StreamQueue, 0xB4);
OFFSET_CHECK(StreamQueue, volume, 0x48);
OFFSET_CHECK(StreamQueue, fadeIn, 0x54);
OFFSET_CHECK(StreamQueue, stream, 0x80);
OFFSET_CHECK(StreamQueue, requests, 0xA0);

// Part of a MusicTrack. Descriptive name.
struct MusicTrackPart {
    S32 kind;
    char name[0x40];
    S32 unk_44;
    char unk_48[0x40];
    S32 unk_88;
};
SIZE_CHECK(MusicTrackPart, 0x8C);

// Entry of MusicStreamQueue::tracks. Descriptive name.
struct MusicTrack {
    S32 unk_00;
    char name[0x40];
    S32 id;                     // 0x44
    S32 partCount;
    GP(MusicTrackPart) parts;   // 0x4C
};
SIZE_CHECK(MusicTrack, 0x50);

// What SoundDriver::GetMusicTrackDef returns; no driver of this game has any. Descriptive names.
struct MusicTrackPartDef {
    char name[0x40];
    S32 unk_40;
    S32 unk_44;
};
SIZE_CHECK(MusicTrackPartDef, 0x48);
struct MusicTrackDef {
    char name[0x40];
    S32 id;                     // 0x40
    S32 partCount;
    GP(MusicTrackPartDef) parts;
};
SIZE_CHECK(MusicTrackDef, 0x4C);

// Queue of DVD streams, vtable 0x80382210. Name from the function names, not original.
class MusicStreamQueue : public StreamQueue {
public:
    Array<MusicTrack> tracks;   // 0xB4

    MusicStreamQueue();
    virtual ~MusicStreamQueue();                        // slot 0, 0x8025DB50
    virtual int Initialize(SoundDriver* d);             // slot 1, 0x8025DBA8
    virtual void Shutdown();                            // slot 2, 0x8025DBEC
    virtual void Queue(const char* name, int looped, float fadeIn, float reverb);       // slot 3, 0x8025DC20
};
SIZE_CHECK(MusicStreamQueue, 0xCC);
OFFSET_CHECK(MusicStreamQueue, tracks, 0xB4);

// Queue of AX streams (kind gDialogStreamKind, which is kStreamAx), vtable 0x803821D0. Descriptive name.
class DialogStreamQueue : public StreamQueue {
public:
    DialogStreamQueue() {}
    virtual ~DialogStreamQueue();                       // slot 0, 0x8026B7E0
    virtual void Queue(const char* name, int looped, float fadeIn, float reverb);       // slot 3, 0x80261150
};
SIZE_CHECK(DialogStreamQueue, 0xB4);

// ---------------------------------------------------------------------------------------------
// Pools of voices, and who loses a channel

// Chooses the voice that loses its channel, one object per policy in gVoiceReclaimPolicies. Name from the function names, not original.
class VoiceReclaim {
public:
    // vtable pointer at 0x00
    virtual Voice* Pick(SoundDriver* driver, Voice* first, Voice* candidate) = 0;   // slot 0
};
SIZE_CHECK(VoiceReclaim, 0x4);
class VoiceReclaimNone : public VoiceReclaim {
public:
    virtual Voice* Pick(SoundDriver* driver, Voice* first, Voice* candidate);       // 0x802672B0, vtable 0x803821B8
};
class VoiceReclaimFirst : public VoiceReclaim {
public:
    virtual Voice* Pick(SoundDriver* driver, Voice* first, Voice* candidate);       // 0x802672B8, vtable 0x803821A0
};
class VoiceReclaimRandom : public VoiceReclaim {
public:
    virtual Voice* Pick(SoundDriver* driver, Voice* first, Voice* candidate);       // 0x80267318, vtable 0x80382188
};
class VoiceReclaimQuietest : public VoiceReclaim {
public:
    virtual Voice* Pick(SoundDriver* driver, Voice* first, Voice* candidate);       // 0x802673A0, vtable 0x80382170
};
class VoiceReclaimFarthest : public VoiceReclaim {
public:
    virtual Voice* Pick(SoundDriver* driver, Voice* first, Voice* candidate);       // 0x802674D0, vtable 0x80382158
};

// vtable 0x80382128. Name from the function names, not original.
class SoundGroup2D : public SoundGroup {
public:
    NodePool<Voice2D> pool;    // 0x68

    SoundGroup2D(const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim);
    virtual int GetKind();                              // slot 0, 0x8026986C
    virtual Voice* NewVoice(SfxPlayer* player, SoundDef* def);                      // slot 1, 0x80269874
    virtual void FreeVoice(Voice* voice);               // slot 2, 0x80269C18
    virtual ~SoundGroup2D();                            // slot 3, 0x802697B0
};
SIZE_CHECK(SoundGroup2D, 0x78);

// vtable 0x803820F8. Name from the function names, not original.
class SoundGroup3D : public SoundGroup {
public:
    NodePool<Voice3D> pool;    // 0x68

    SoundGroup3D(const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim);
    virtual int GetKind();                              // slot 0, 0x80269F30
    virtual Voice* NewVoice(SfxPlayer* player, SoundDef* def);                      // slot 1, 0x80269F38
    virtual void FreeVoice(Voice* voice);               // slot 2, 0x8026A2DC
    virtual ~SoundGroup3D();                            // slot 3, 0x80269E74
};
SIZE_CHECK(SoundGroup3D, 0x78);

// ---------------------------------------------------------------------------------------------
// Occlusion

// Finds the surfaces between a sound and the ear, vtable 0x803820C8. Descriptive name.
class SoundOcclusion {
public:
    SurfaceOcclusion surfaces[256];
    // vtable pointer at 0x800

    SoundOcclusion();
    virtual ~SoundOcclusion();                          // slot 0, 0x8026B05C
    virtual int Begin(const Vec3f* from, const Vec3f* to) = 0;                      // slot 1, 0: nothing in between
    virtual int Next(Vec3f* pos, unsigned char* surface) = 0;                       // slot 2, 0: no more surfaces
    virtual void End();                                 // slot 3, 0x8026B810
};
SIZE_CHECK(SoundOcclusion, 0x804);

// Occlusion by a ray through the collision world, vtable 0x8037A2F8. Descriptive name.
class CollisionSoundOcclusion : public SoundOcclusion {
public:
    GP(RayMeshPair) pair;       // 0x804, the test of the ray against the level, with the surfaces it hits
    S32 cursor;                 // next hit

    CollisionSoundOcclusion() asm("CollisionSoundOcclusion__ctor");
    virtual ~CollisionSoundOcclusion();                 // slot 0, 0x801C1024
    virtual int Begin(const Vec3f* from, const Vec3f* to);                          // slot 1, 0x801C1054
    virtual int Next(Vec3f* pos, unsigned char* surface);                           // slot 2, 0x801C1298
    virtual void End();                                 // slot 3, 0x801C132C
};
SIZE_CHECK(CollisionSoundOcclusion, 0x80C);

// ---------------------------------------------------------------------------------------------
// Streams and banks of the GameCube driver

// Stream of the disc hardware (.adp), vtable 0x80382070. Name from the function names, not original.
class DvdStream : public Stream {
public:
    S32 fileOpen;               // 0x2C
    S32 looped;
    S32 preparing;
    S32 prepared;               // 0x38
    S32 playing;
    volatile S32 statusPending; // 0x40, written by the DVD callbacks
    volatile S32 statusReady;
    S32 prepareResult;
    S32 streamStatus;           // 0x4C
    S32 error;
    U8 volume;                  // 0x54

    DvdStream(const char* path, int looped);
    virtual ~DvdStream();                               // slot 0, 0x80262DB4
    virtual int Play();                                 // slot 1, 0x80262E74
    virtual int Stop(int unused);                            // slot 2, 0x80262EF0
    virtual int Update();                               // slot 3, 0x80262F28
    virtual int GetPosition();                          // slot 4, 0x80262ED0
    virtual int Stream_v05();                           // slot 5, 0x80263088
    virtual int SetVolume(float volume);                // slot 6, 0x80263090
    virtual int GetError();                             // slot 8, 0x8026B814
};
SIZE_CHECK(DvdStream, 0x58);
OFFSET_CHECK(DvdStream, statusPending, 0x40);
OFFSET_CHECK(DvdStream, volume, 0x54);

// Bank that remembers the ARAM top from before its samples, vtable 0x80382048. Descriptive name.
class SoundBankGcn : public SoundBank {
public:
    S32 aramMark;               // 0x10

    SoundBankGcn(SoundDriverGcn* driver);
    virtual ~SoundBankGcn();                            // slot 2, 0x80263EC8
};
SIZE_CHECK(SoundBankGcn, 0x14);

// Half of the ring buffer of an AxStream. Descriptive name.
struct AxStreamBuffer {
    DvdFileInfo file;           // its user data is the buffer
    GP(char) data;              // 0x3C, 0x4000 bytes
    AramRequest request;        // 0x40, its owner is the buffer
    U32 chunkSize;              // 0x60
    U32 readSize;
    S32 aram;                   // 0x68
    S32 ready;                  // data has been read
    S32 open;
    S32 reading;                // 0x74
    S32 uploaded;               // at least once
    S32 silent;                 // filled with zeros after the end of the file
    S32 lastChunk;              // 0x80
    S32 finished;
    volatile S32 uploading;     // 0x88
    GP(AxStream) stream;
};
SIZE_CHECK(AxStreamBuffer, 0x90);
OFFSET_CHECK(AxStreamBuffer, chunkSize, 0x60);
OFFSET_CHECK(AxStreamBuffer, stream, 0x8C);

// Stream that is decoded by a hardware voice from ARAM (.dsp), vtable 0x80381FF0. Name from the function names, not original.
class AxStream : public Stream {
public:
    GP(SoundDriverGcn) driver;  // 0x2C
    AxStreamBuffer buffers[2];  // 0x30
    DspAdpcmHeader header;      // 0x150
    U32 voicePos;               // 0x1B0, address of the voice in the last audio frame, in nibbles
    S32 position;               // nibbles played, -1 before the start; wrong after the first pass through both buffers
    U32 filePos;                // 0x1B8
    U32 fileEnd;
    GP(_AXVPB) voice;           // 0x1C0
    S32 headerRead;
    S32 ready;                  // 0x1C8, both buffers have been uploaded
    S32 playWhenReady;
    S32 playing;                // 0x1D0
    S32 error;
    S32 readsPending;           // 0x1D8, before it resumes after a disc error

    AxStream(const char* name, const char* path, int looped);
    virtual ~AxStream();                                // slot 0, 0x802632D0
    virtual int Play();                                 // slot 1, 0x802633CC
    virtual int Stop(int unused);                            // slot 2, 0x80263438
    virtual int Update();                               // slot 3, 0x802634AC
    virtual int GetPosition();                          // slot 4, 0x80263430
    virtual int Stream_v05();                           // slot 5, 0x8026359C
    virtual int SetVolume(float volume);                // slot 6, 0x802635A4
    virtual int SetEffectSend(float reverb, float dry); // slot 7, 0x8026B824
    virtual int GetError();                             // slot 8, 0x8026B81C
};
SIZE_CHECK(AxStream, 0x1DC);
OFFSET_CHECK(AxStream, header, 0x150);
OFFSET_CHECK(AxStream, voice, 0x1C0);
OFFSET_CHECK(AxStream, readsPending, 0x1D8);

// ---------------------------------------------------------------------------------------------
// Never created

// sin(rate * t), vtable 0x80381FC8, never created. Descriptive name.
class SineCurve : public FadeCurve {
public:
    F32 rate;

    SineCurve(float rate);                  // not in the game
    virtual ~SineCurve();                   // slot 0, 0x8026B868
    virtual float Evaluate(float t);        // slot 2, 0x8026709C
};
SIZE_CHECK(SineCurve, 0x10);

// ---------------------------------------------------------------------------------------------
// Sound manager

// CEngine + 0x4E0, gSound. The function names call it Audio. Name by analogy with CGfxMgr, not original.
class CSoundMgr {
public:
    MusicStreamQueue music;     // 0x000, path "music"
    DialogStreamQueue dialog;   // 0x0CC, path "dialog"
    GP(SoundDriver) driver;     // 0x180
    S32 paused;
    RingRef<SoundGroup> groups;       // 0x188
    RingRef<SoundGroupAlias> aliases; // 0x190
    NodePool<SoundGroup2D> pool2D;         // 0x198
    NodePool<SoundGroup3D> pool3D;         // 0x1A8
    NodePool<SoundGroupAlias> aliasPool;   // 0x1B8
    List<SfxPlayer> players;           // 0x1C8
    char path[0x40];            // 0x1D8, copied to SoundDriver::path

    CSoundMgr();
    ~CSoundMgr();                           // 0x8025B014
};
SIZE_CHECK(CSoundMgr, 0x218);
OFFSET_CHECK(CSoundMgr, dialog, 0xCC);
OFFSET_CHECK(CSoundMgr, driver, 0x180);
OFFSET_CHECK(CSoundMgr, groups, 0x188);
OFFSET_CHECK(CSoundMgr, pool2D, 0x198);
OFFSET_CHECK(CSoundMgr, players, 0x1C8);

// ---------------------------------------------------------------------------------------------
// Speech (the sounds of an actor, CActorSoundEmitter, are in game/actor.h)

// Speech of the avatar (+0x6394) and of a floater (+0x9AC), vtable 0x8037B858. Name from the function names, not original.
class AvatarVoice {
public:
    GP(CActor) actor;           // 0: 2D sounds
    F32 reverb;                 // of all lines
    S32 sound;                  // 0x08, handle
    S32 streaming;              // the dialog queue plays its stream
    F32 streamVolume;           // 0x10
    F32 savedVolume;            // of the dialog queue
    // vtable pointer at 0x18

    AvatarVoice(CActor* actor);                                         // 0x801C9E10
    virtual ~AvatarVoice();                                             // slot 0, 0x801C9E40
    virtual int IsBusy(int priority, int stream);                       // slot 1, 0x801CA1B8, 1: it may speak
    virtual int Cancel(int priority);                                   // slot 2, 0x801CA248
    virtual int PlaySound(const char* name, CActor* actor, float volume, float reverb);     // slot 3, 0x801CA2A8, the handle
    virtual int PlayStream(const char* name, float volume, float reverb);                   // slot 4, 0x801CA328
};
SIZE_CHECK(AvatarVoice, 0x1C);

// ---------------------------------------------------------------------------------------------
// Voice-over table ("VoiceOverDB")

// VoiceOverEntry::mode
enum VoiceOverMode {
    kVoiceOverRandom = 0,
    kVoiceOverRandomIteration = 1,          // "Random_Iteration"
    kVoiceOverSequential = 2,               // "Sequential", stays at the last line
    kVoiceOverSequentialLoop = 3            // "Sequential_Loop"
};

// Flags of CWorld__PlayVoiceOver. Without one it is kVoiceOverInterrupt.
enum VoiceOverFlag {
    kVoiceOverInterrupt = 0x1,              // stops the line that runs
    kVoiceOverWait = 0x2,                   // comes after the lines that run or wait; the code does not test it
    kVoiceOverIfSilent = 0x4,               // only if none runs or waits
    kVoiceOverOnce = 0x8,                   // this and the next five limit how often it is heard, see VoiceOverScope
    kVoiceOverOncePerLevel = 0x10,
    kVoiceOverOncePerLoad = 0x20,
    kVoiceOverThrice = 0x40,
    kVoiceOverThricePerLevel = 0x80,
    kVoiceOverThricePerLoad = 0x100,
    kVoiceOverCounted = 0x1F8,
    kVoiceOverYields = 0x200,               // the next line without this flag stops it
    kVoiceOverReverb = 0x400,
    kVoiceOverNoDucking = 0x800             // the music stays loud
};

// The value of a persistent entry "voiceover" is the scope and, in the low byte, how often the line was played.
enum VoiceOverScope {
    kVoiceOverScopeGame = 0x100,            // never forgotten
    kVoiceOverScopeLevel = 0x200,           // the count starts again when a level loads
    kVoiceOverScopeLoad = 0x300,            // and when a saved game is read
    kVoiceOverScopeMask = 0xFF00
};

// One group of lines. Descriptive name.
struct VoiceOverEntry {
    char name[0x10];
    S32 mode;                   // 0x10, VoiceOverMode
    S32 current;
    S32 start;
    S32 step;
    Array<GP(char)> lines;      // 0x20
};
SIZE_CHECK(VoiceOverEntry, 0x38);
OFFSET_CHECK(VoiceOverEntry, lines, 0x20);

struct VoiceOverDB : Array<GP(VoiceOverEntry)> {
    VoiceOverDB();
    ~VoiceOverDB();             // does not free the groups
};
SIZE_CHECK(VoiceOverDB, 0x18);

// ---------------------------------------------------------------------------------------------

extern "C" {
extern GP(CSoundMgr) gSound;
extern GP(Sfx2DPlayer) gSfx2DPlayer;                     // "Sfx2D"
extern GP(Sfx3DPlayer) gSfx3DPlayer;                     // "Sfx3D"
extern GP(SfxEnvPlayer) gSfxEnvPlayer;                   // "SfxEnv"
extern F32 gMasterVolume;                               // of all sound effects
extern VoiceOverDB gVoiceOver;
extern GP(SoundDriverGcn) gSoundDriver;                 // the driver, for the audio interrupt
extern GP(NodePool<VoiceHandle>) gVoiceHandlePool;          // pool of the handles
extern GP(VoiceReclaim) gVoiceReclaimPolicies[5];                // by VoiceReclaimPolicy
extern CollisionSoundOcclusion gSoundOcclusion;            // occlusion of the 3D and the environment sounds
extern GP(SoundBank) gSfx3DBank;                      // bank of the 3D sounds
extern GP(SoundBank) gSfx2DBank;                      // bank of the 2D sounds
extern S32 gSoundOcclusionEnabled;                                // occlusion on or off

extern F32 gSoundOutputRate;                                // output rate in Hz, 32000
extern F32 gSoundPitchOffset;                                // semitones added to every pitch, 0
extern F32 gSoundPanScale;                                // scale of every pan, set by SoundDriver__SetOutputModeGain
extern const S32 kMixSilence;                                // -904, silence of the MIX library, in 0.1 dB
}

#endif
