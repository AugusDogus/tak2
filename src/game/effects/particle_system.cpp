// The particle system: its pools, and the libraries that define the particles, effects, emitters and swooshes.
#define OWNS_8028B854
#include "game/functions.h"
#include "game/files.h"
#include "game/particle.h"

// Sections of a particle library. The first five hold the definitions, the others their names.
enum {
    kChunkEmitters = 0x64,
    kChunkParticles = 0x65,
    kChunkEffects = 0x66,
    kChunkSwooshes = 0x6A,
    kChunkSwooshGenerators = 0x6C,
    kChunkEmitterNames = 0x84,
    kChunkEffectNames = 0x85,
    kChunkParticleNames = 0x88,
    kChunkSwooshNames = 0x8A,
    kChunkSwooshGeneratorNames = 0x8B
};

enum { kFirstParticleGroup = 0x9000 };

// Offsets of the links in the nodes of the lists.
enum { kParticlePrev = 0xC0, kParticleNext = 0xC4, kEmitterNext = 0xB4, kRequestNext = 0 };

// A ParticleName, with the assignment that the lists of names use.
struct NameEntry {
    struct Place { U16 library, index; };

    GP(char) name;
    Place place;

    void Set(char* n, Place p) { name = n; place = p; }
    NameEntry& operator=(const NameEntry& o) { Set(o.name, o.place); return *this; }
};
SIZE_CHECK(NameEntry, 0x8);

typedef Array<ParticleName> ParticleNames;

extern "C" {
extern GP(void) lbl_803D6F44[5];        // boxes that hide the particles of a single view

void ParticleMgr__UnloadLibrary(int library);
void ParticleMgr__AddLibraryNames(int library, int index, int chunk, ParticleNames* names);
void ParticleMgr__RemoveLibraryNames(int index, ParticleNames* names);
}

// The number of names decides how many steps the search takes.
template <int kind> static inline void UpdateSearchSize()
{
    if (gParticleSystem.names[kind]->count == 0) {
        gParticleSystem.searchSizes[kind] = 0;
    } else {
        gParticleSystem.searchSizes[kind] = 1;
        while (gParticleSystem.searchSizes[kind] <= gParticleSystem.names[kind]->count) gParticleSystem.searchSizes[kind] *= 2;
    }
}

extern "C" {
// Sets the system up with room for so many particles, emitters and spawn requests.
int ParticleMgr__Initialize(int particleCount, int emitterCount, int requestCount)
{
    int i;
    memset(&gParticleSystem, 0, sizeof(ParticleMgr));
    for (i = 0; i < 5; i++) lbl_803D6F44[i] = 0;
    for (i = 0; i < kParticleLibraries; i++) {
        gParticleSystem.libraries[i] = 0;
        gParticleSystem.textureSets[i] = 0;
    }
    gParticleSystem.nextGroup = kFirstParticleGroup;
    gParticleSystem.groupsWrapped = 0;
    gParticleSystem.names[0] = new ParticleNames(0, 8);
    gParticleSystem.names[1] = new ParticleNames(0, 8);
    gParticleSystem.names[2] = new ParticleNames(0, 8);
    gParticleSystem.names[3] = new ParticleNames(0, 8);
    gParticleSystem.names[4] = new ParticleNames(0, 8);
    gParticleSystem.searchSizes[0] = 0;
    gParticleSystem.searchSizes[1] = 0;
    gParticleSystem.searchSizes[2] = 0;
    gParticleSystem.searchSizes[3] = 0;
    gParticleSystem.searchSizes[4] = 0;
    if (!particleCount) return 1;

    gParticleSystem.particleCount = particleCount;
    gParticleSystem.particles = (Particle*)MemAlloc(particleCount * sizeof(Particle), 8);
    IntrusiveList__Init(&gParticleSystem.freeParticles, kParticleNext, kParticlePrev);
    IntrusiveList__LinkArray(&gParticleSystem.freeParticles, gParticleSystem.particles, gParticleSystem.particleCount, sizeof(Particle));
    for (i = 0; i < kParticleLibraries; i++) {
        IntrusiveList__Init(&gParticleSystem.active[i], kParticleNext, kParticlePrev);
        IntrusiveList__Init(&gParticleSystem.delayed[i], kParticleNext, kParticlePrev);
    }
    gParticleSystem.emitterCount = emitterCount;
    gParticleSystem.emitters = (Emitter*)MemAlloc(emitterCount * sizeof(Emitter), 8);
    SList__Init(&gParticleSystem.freeEmitters, kEmitterNext);
    SList__LinkArray(&gParticleSystem.freeEmitters, gParticleSystem.emitters, gParticleSystem.emitterCount, sizeof(Emitter));
    SList__Init(&gParticleSystem.usedEmitters, kEmitterNext);
    gParticleSystem.requestCount = requestCount;
    gParticleSystem.requests = (ParticleSpawnRequest*)MemAlloc(requestCount * sizeof(ParticleSpawnRequest), 8);
    SList__Init(&gParticleSystem.freeRequests, kRequestNext);
    SList__LinkArray(&gParticleSystem.freeRequests, gParticleSystem.requests, gParticleSystem.requestCount, sizeof(ParticleSpawnRequest));
    SList__Init(&gParticleSystem.usedRequests, kRequestNext);
    gParticleSystem.order = (GP(Particle)*)MemAlloc(gParticleSystem.particleCount * sizeof(Particle*), 8);

    Particle* particle = gParticleSystem.particles;
    for (i = 0; i < gParticleSystem.particleCount; i++, particle++) {
        particle->flags = 0;
        particle->id = 0;
    }
    Emitter* emitter = gParticleSystem.emitters;
    for (i = 0; i < gParticleSystem.emitterCount; i++, emitter++) {
        emitter->flags = 0;
        emitter->id = 0;
    }
    gParticleSystem.enabled = 1;
    gParticleSystem.suspended = 0;
    gParticleSystem.paused = 0;
    return 1;
}

// Removes all particles and emitters and unloads the libraries. The pools stay.
void ParticleMgr__Reset()
{
    ParticleMgr__KillLibraryParticles(0);
    ParticleMgr__KillLibraryEmitters(0);
    ParticleMgr* system = &gParticleSystem;
    system->enabled = 1;
    system->collide = 0;
    system->suspended = 0;
    system->paused = 0;
    for (int i = 0; i < kParticleLibraries; i++) {
        if (system->libraries[i]) ParticleMgr__UnloadLibrary(system->libraries[i]);
    }
    ParticleMgr* mgr = &gParticleSystem;    // a second pointer, as the code needs it
    mgr->nextGroup = kFirstParticleGroup;
    mgr->groupsWrapped = 0;
    mgr->names[0]->Free();
    mgr->names[1]->Free();
    mgr->names[2]->Free();
    mgr->names[3]->Free();
    mgr->names[4]->Free();
    mgr->searchSizes[0] = 0;
    mgr->searchSizes[1] = 0;
    mgr->searchSizes[2] = 0;
    mgr->searchSizes[3] = 0;
    mgr->searchSizes[4] = 0;
    mgr->emitterExtra.mtx = 0;
    mgr->emitterExtra.target = 0;
    mgr->effectExtra.mtx = 0;
    mgr->effectExtra.target = 0;
    mgr->particleExtra.mtx = 0;
    mgr->particleExtra.target = 0;
}

// Unloads the libraries and frees all memory of the system.
void ParticleMgr__Shutdown()
{
    if (!gParticleSystem.particles) return;
    for (int i = 0; i < kParticleLibraries; i++)
        if (gParticleSystem.libraries[i]) ParticleMgr__UnloadLibrary(gParticleSystem.libraries[i]);
    MemFree(gParticleSystem.particles);
    MemFree(gParticleSystem.emitters);
    MemFree(gParticleSystem.requests);
    MemFree(gParticleSystem.order);
    gParticleSystem.names[0]->Free();
    gParticleSystem.names[1]->Free();
    gParticleSystem.names[2]->Free();
    gParticleSystem.names[3]->Free();
    gParticleSystem.names[4]->Free();
    gParticleSystem.searchSizes[0] = 0;
    gParticleSystem.searchSizes[1] = 0;
    gParticleSystem.searchSizes[2] = 0;
    gParticleSystem.searchSizes[3] = 0;
    gParticleSystem.searchSizes[4] = 0;
    delete gParticleSystem.names[0];
    delete gParticleSystem.names[1];
    delete gParticleSystem.names[2];
    delete gParticleSystem.names[3];
    delete gParticleSystem.names[4];
    memset(&gParticleSystem, 0, sizeof(ParticleMgr));
}

// While the system is suspended, no new effects start.
void ParticleMgr__SetSuspended(int suspended)
{
    gParticleSystem.suspended = suspended;
}

// Loads a particle library; returns its database handle, 0 if it is missing or all places are taken.
int ParticleMgr__LoadLibrary(const char* file)
{
    int index;
    for (index = 0; index < kParticleLibraries; index++)
        if (gParticleSystem.libraries[index] == 0) break;
    if (index == kParticleLibraries) return 0;
    int library = dblLoad(file, 0, 0);
    if (!library) return 0;
    for (int i = 0; i < kParticleLibraries; i++)
        if (gParticleSystem.libraries[i] == library) return library;
    gParticleSystem.libraries[index] = library;
    gParticleSystem.textureSets[index] = dblFindSection(kChunkTextures, "1000", (void*)library, 0);
    gParticleSystem.effectDefs[index] = dblFindSection(kChunkEffects, "1000", (void*)library, 0);
    gParticleSystem.emitterDefs[index] = dblFindSection(kChunkEmitters, "1000", (void*)library, 0);
    gParticleSystem.particleDefs[index] = dblFindSection(kChunkParticles, "1000", (void*)library, 0);
    gParticleSystem.swooshDefs[index] = dblFindSection(kChunkSwooshes, "1000", (void*)library, 0);
    gParticleSystem.swooshGeneratorDefs[index] = dblFindSection(kChunkSwooshGenerators, "1000", (void*)library, 0);
    ParticleMgr__AddLibraryNames(library, index, kChunkParticleNames, gParticleSystem.names[ParticleMgr::kParticleNames]);
    ParticleMgr__AddLibraryNames(library, index, kChunkEffectNames, gParticleSystem.names[ParticleMgr::kEffectNames]);
    ParticleMgr__AddLibraryNames(library, index, kChunkEmitterNames, gParticleSystem.names[ParticleMgr::kEmitterNames]);
    ParticleMgr__AddLibraryNames(library, index, kChunkSwooshNames, gParticleSystem.names[ParticleMgr::kSwooshNames]);
    ParticleMgr__AddLibraryNames(library, index, kChunkSwooshGeneratorNames, gParticleSystem.names[ParticleMgr::kSwooshGeneratorNames]);
    UpdateSearchSize<ParticleMgr::kParticleNames>();
    UpdateSearchSize<ParticleMgr::kEffectNames>();
    UpdateSearchSize<ParticleMgr::kEmitterNames>();
    UpdateSearchSize<ParticleMgr::kSwooshNames>();
    UpdateSearchSize<ParticleMgr::kSwooshGeneratorNames>();
    return library;
}

// Unloads a library and removes everything that was made from it.
void ParticleMgr__UnloadLibrary(int library)
{
    int index = ParticleMgr__FindLibrary(library);
    if (index == kParticleLibraries) return;
    ParticleMgr__KillLibraryParticles(library);
    ParticleMgr__KillLibraryEmitters(library);
    SwooshStreak__KillLibraryStreaks(library);
    SwooshStreak__FreeLibraryAssets(library);
    ParticleMgr__RemoveLibraryNames(index, gParticleSystem.names[ParticleMgr::kParticleNames]);
    ParticleMgr__RemoveLibraryNames(index, gParticleSystem.names[ParticleMgr::kEffectNames]);
    ParticleMgr__RemoveLibraryNames(index, gParticleSystem.names[ParticleMgr::kEmitterNames]);
    ParticleMgr__RemoveLibraryNames(index, gParticleSystem.names[ParticleMgr::kSwooshNames]);
    ParticleMgr__RemoveLibraryNames(index, gParticleSystem.names[ParticleMgr::kSwooshGeneratorNames]);
    UpdateSearchSize<ParticleMgr::kParticleNames>();
    UpdateSearchSize<ParticleMgr::kEffectNames>();
    UpdateSearchSize<ParticleMgr::kEmitterNames>();
    UpdateSearchSize<ParticleMgr::kSwooshNames>();
    UpdateSearchSize<ParticleMgr::kSwooshGeneratorNames>();
    Database__UnloadFile((void*)library, 0);
    gParticleSystem.libraries[index] = 0;
    gParticleSystem.textureSets[index] = 0;
}

// Adds the names in a section of a library to a list, which stays sorted.
void ParticleMgr__AddLibraryNames(int library, int index, int chunk, ParticleNames* names)
{
    DatabaseTable* table = (DatabaseTable*)dblFindSection((U16)chunk, "1000", (void*)library, 0);
    if (table) {
        for (int i = 0; i < table->count; i++) {
            NameEntry entry;
            entry.name = (char*)dblGetItem(table, i);
            entry.place.library = index;
            entry.place.index = i;
            int k;
            for (k = 0; k < names->count; k++)
                if (strcasecmp(entry.name, names->Get(k).name) <= 0) break;
            int at = k;
            if (at < 0 || at > names->count) at = names->count;
            ((Array<NameEntry>*)names)->Insert(at, entry);
        }
    }
}

// Removes the names of a library from a list.
void ParticleMgr__RemoveLibraryNames(int index, ParticleNames* names)
{
    for (int i = names->count - 1; i >= 0; i--) {
        if (names->Get(i).library == index) names->RemoveAt(i);
    }
}
}
