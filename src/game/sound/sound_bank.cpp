// SoundBank, a loaded bank file: its tables, the search for a sound by name, the random ranges of a sound.
#include "game/functions.h"
#include "game/sound.h"

enum {
    kSoundBankMagic = 0x534D4F44,       // 'SMOD'
    kSoundBankVersion = 0x1004
};

// Flags of a SampleFormat. The inline members in the header read them from memory. Those with a number have no known meaning.
const S32 kSampleFlag1 = 1;
const S32 kSampleFlag2 = 2;
const S32 kSampleFlag4 = 4;
const S32 kSampleDriverChannels = 0x10;
const S32 kSampleFlag10000 = 0x10000;
const S32 kSampleFlag20000 = 0x20000;
const S32 kSampleFlag10000000 = 0x10000000;
const S32 kSampleFlag80000000 = 0x80000000;
const S32 kDefaultSampleFlags = kSampleFlag10000 | kSampleFlag1 | kSampleFlag2 | kSampleFlag4;

// No code uses these four; the names say only their values.
extern const S32 kSampleFlags80010001 = kSampleFlag80000000 | kSampleFlag10000 | kSampleFlag1;
extern const S32 kSampleFlags30001 = kSampleFlag20000 | kSampleFlag10000 | kSampleFlag1;
extern const S32 kSoundUnused60 = 60;
extern const S32 kSoundUnused0 = 0;

// Sets the format of an ADPCM sample from the head of its data.
extern "C" void SoundDriver__InitSampleFormat(SampleFormat* format, DspAdpcmHeader* header)
{
    format->rate = header->sampleRate;
    format->SetFlag20000(0);
    format->SetFlag10000(1);
    format->SetFlag10000000(1);
}

SoundBank::SoundBank(SoundDriver* driver)
{
    this->driver = driver;
    unloaded = 0;
    data = 0;
}

SoundBank::~SoundBank()
{
    SoundBank__Release(this);
}

extern "C" SoundSample* SoundDef__GetSample(SoundDef* def) { return def->sample->sample; }

// Whether the sample is looped.
extern "C" int SoundDef__IsLooped(SoundDef* def) { return def->sample->flags & 1; }

extern "C" int SoundBank__GetSampleCount(SoundBank* self) { return self->data->sampleCount; }

extern "C" SoundSample* SoundBank__GetSample(SoundBank* self, int i) { return self->data->samples[i].sample; }

// A random volume in the range of the sound, 0 to 1.
extern "C" float SoundDef__RandomVolume(SoundDef* def)
{
    float r = Random__Float();
    int lo = def->minVolume;
    int hi = def->maxVolume;
    float base = (float)lo;
    float volume = (r * (float)(hi - lo) + base) * 0.01f;
    return ClampN(volume, 0.0f, 1.0f);
}

// A random pitch in the range of the sound, in semitones.
extern "C" float SoundDef__RandomPitch(SoundDef* def)
{
    float r = Random__Float();
    int lo = def->minPitch;
    int hi = def->maxPitch;
    float base = (float)lo;
    return (r * (float)(hi - lo) + base) * 0.25f;
}

// How much the pan is reduced, 0 to 1.
extern "C" float SoundDef__GetPanReduction(SoundDef* def)
{
    return ClampN((float)def->panReduction * 0.01f, 0.0f, 1.0f);
}

// The part of the range in which the sound has its full volume, 0 to 1.
extern "C" float SoundDef__GetInnerRadius(SoundDef* def)
{
    return ClampN((float)def->innerRadius * 0.01f, 0.0f, 1.0f);
}

// The range of the sound; 0 if it has none of its own.
extern "C" float SoundDef__GetRange(SoundDef* def) { return (float)def->range; }

// The file has offsets, less 1, from the pointer itself; 0 is null.
#define RELOCATE(T, p) if (p) p = (T*)((int)p + (int)&p + 1)

// Copies the tables of a bank file and turns their offsets into pointers.
int SoundBank::LoadTables(void* tables, int size)
{
    int i, j;
    if (data) delete[] (char*)data;
    data = (SoundBankData*)new char[size];
    if (!data) return 0;
    CopyBytes(data, tables, size);
    RELOCATE(SoundBankSample, data->samples);
    RELOCATE(SoundDef, data->sounds);
    RELOCATE(SoundVariation, data->variations);
    for (i = 0; i < data->soundCount; i++) {
        RELOCATE(char, data->sounds[i].name);
        RELOCATE(SoundBankSample, data->sounds[i].sample);
    }
    for (i = 0; i < data->variationCount; i++) {
        RELOCATE(char, data->variations[i].name);
        RELOCATE(GP(SoundDef), data->variations[i].entries);
        for (j = 0; j < data->variations[i].count; j++) {
            RELOCATE(SoundDef, data->variations[i].entries[j]);
        }
    }
    return 1;
}

// Loads the tables and gives each sample to the driver.
int SoundBank::LoadFromImage(SoundBankFile* file)
{
    if (file->magic != kSoundBankMagic || file->version != kSoundBankVersion) return 0;
    if (!LoadTables(file, file->tableSize)) return 0;
    for (int i = 0; i < data->sampleCount; i++) {
        LoadIdleCallback();
        SoundBankSample* samples = data->samples;
        SoundSample* sample = driver->CreateSample(this, (char*)file + data->sampleBase + samples[i].offset, samples[i].size);
        data->samples[i].sample = sample;
    }
    return 1;
}

// Index of the variation with this name, -1 if there is none.
extern "C" int SoundBank__FindVariationIndex(SoundBank* self, const char* name)
{
    int lo = 0;
    int hi = self->data->variationCount - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int order = strcasecmp(name, self->data->variations[mid].name);
        if (order < 0) hi = mid - 1;
        else if (order > 0) lo = mid + 1;
        else return mid;
    }
    return -1;
}

// Index of the single sound with this name, -1 if there is none.
extern "C" int SoundBank__FindSoundIndex(SoundBank* self, const char* name)
{
    int lo = 0;
    int hi = self->data->soundCount - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int order = strcasecmp(name, self->data->sounds[mid].name);
        if (order < 0) hi = mid - 1;
        else if (order > 0) lo = mid + 1;
        else return mid;
    }
    return -1;
}

// Picks the next sound of a variation.
extern "C" SoundDef* SoundBank__PickVariation(SoundBank* self, SoundVariation* variation)
{
    SoundDef* def = 0;
    int unused[32];
    int n, i, pick;
    switch (variation->mode) {
    case kVariationRandom:
        def = variation->entries[Random__IntBelow(variation->count)];
        break;
    case kVariationShuffle:
        n = 0;
        for (i = 0; i < variation->count; i++) {
            if (!(variation->last & (1 << i))) {
                unused[n] = i;
                n++;
            }
        }
        if (n == 0) {
            variation->last = n;
            pick = Random__IntBelow(variation->count);
        } else {
            pick = unused[Random__IntBelow(n)];
        }
        variation->last = variation->last | (1 << pick);
        def = variation->entries[pick];
        break;
    case kVariationSequential:
        if (Random__IntBelow(100) < 20) {
            pick = Random__IntBelow(variation->count);
        } else {
            pick = (variation->last + 1) % (unsigned)variation->count;
        }
        variation->last = pick;
        def = variation->entries[pick];
        break;
    }
    return def;
}

// Looks for a variation first, then for a single sound; 0 if the bank has neither.
extern "C" SoundDef* SoundBank__FindSound(SoundBank* self, const char* name)
{
    if (!self->data) return 0;
    int i = SoundBank__FindVariationIndex(self, name);
    if (i >= 0) return SoundBank__PickVariation(self, &self->data->variations[i]);
    i = SoundBank__FindSoundIndex(self, name);
    if (i >= 0) return &self->data->sounds[i];
    return 0;
}

// Joins directory (may be null) and name, and adds ".dba" if it is not there.
extern "C" void Dba__BuildPath(const char* name, const char* directory, char* out)
{
    if (!directory) {
        strcpy(out, name);
    } else {
        strcpy(out, directory);
        int n = strlen(out);
        if (n > 0 && out[n - 1] != '\\') strcat(out, "\\");
        strcat(out, name);
    }
    int stem = strlen(out) - 4;
    if (stem < 0 || strcasecmp(out + stem, ".dba") != 0) strcat(out, ".dba");
}

// Deletes the samples and the tables.
extern "C" void SoundBank__Release(SoundBank* self)
{
    if (self->data) {
        for (int i = 0; i < self->data->sampleCount; i++) {
            SoundSample* sample = self->data->samples[i].sample;
            if (sample) {
                delete sample;
                self->data->samples[i].sample = 0;
            }
        }
        if (self->data) delete[] (char*)self->data;
        self->data = 0;
    }
}
