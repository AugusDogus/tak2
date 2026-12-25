// The queue of full screen movies: adding movies, playing them one by one, and skipping them with a button.
#define OWNS_802383FC
#include "game/functions.h"
#include "game/gfx.h"
#include "game/engine.h"
#include "game/sound.h"

// Asked during a movie, with the context given to PlayMovie: nonzero stops the movie.
typedef int (*SkipTest)(void* context);
// Gives the text to show for a disc error.
typedef char* (*DiscErrorText)(unsigned int error);

extern "C" {
extern S32 lbl_80405760;                // movies lie in directories named by their first letter

void* OpenPlayer(void* player, DiscErrorText errorText, float volume) asm("fn_80238C88");
int PlayMovie(void* player, const char* path, S32* failed, SkipTest skip, void* context) asm("fn_80238D98");

int fn_8023897C(void* queue);
int fn_802389AC(FmvQueue* self);
int fn_80238A54(void* queue);
int fn_80238A84(FmvQueue* self);
}

inline void* operator new(unsigned, void* at) { return at; }

static inline int IsAnyButtonPressed()
{
    int pressed = 0;
    gInput->BeginFrame();
    for (int i = 0; i < 1; i++) {
        InputDevice* device = gInput->GetPlayerDevice(i);
        if (device && Controller__IsAnyButtonReleased(device)) pressed = 1;
    }
    gInput->EndFrame();
    return pressed;
}

extern "C" FmvQueue* FmvQueue__Construct(FmvQueue* self)
{
    new (&self->movies) List<FmvEntry>;
    self->player = 0;
    return self;
}

extern "C" void FmvQueue__Destroy(FmvQueue* self, int flags)
{
    fn_802B1CE8();
    RenderState__SetDefaults();
    self->movies.~List<FmvEntry>();
    if (flags & 1) ::operator delete(self);
}

// Opens the player and suspends the game's sound. Returns 0 if the player does not open.
extern "C" int fn_802384E8(FmvQueue* self, DiscErrorText errorText)
{
    Audio__SuspendForMovie((int)gSound);
    void* player = fn_80238BA0(::operator new(1));
    self->player = player;
    if (!player) return 0;
    if (!OpenPlayer(player, errorText, fn_8025BB94(gSound))) {
        if (self->player) fn_80238BA4(self->player, 3);
        self->player = 0;
        return 0;
    }
    return 1;
}

// Adds a movie to the end of the queue. Returns 0 if it is not on the disc.
extern "C" int FmvQueue__AddMovie(FmvQueue* self, const char* name, int skippable)
{
    char path[256];
    char directory[252];

    if (lbl_80405760) {
        strcpy(directory, name);
        char* file = strrchr(directory, '\\');
        if (!file) file = strrchr(directory, '/');
        if (!file) {
            sprintf(path, "%1.1s\\%s", directory, directory);
        } else {
            *file = 0;
            file++;
            sprintf(path, "%s\\%1.1s\\%s", directory, file, file);
        }
    } else {
        strcpy(path, name);
    }
    if (!fn_80238C4C(path)) return 0;
    FmvEntry* movie = new FmvEntry;
    if (!movie) return 0;
    strcpy(movie->path, path);
    movie->flags = skippable;
    self->movies.AddTail(movie);
    return 1;
}

// Plays the first movie and removes it. Returns whether another one is waiting.
// failed is set if there is no thread for the player or the disc has an error before the movie starts.
extern "C" int fn_802386CC(FmvQueue* self, S32* failed)
{
    if (!self->player) return 0;
    List<FmvEntry>& movies = self->movies;
    FmvEntry* movie = movies.head;
    if (!movie) return 0;
    movies.Remove(movie);
    if (movie->flags) PlayMovie(self->player, movie->path, failed, fn_8023897C, self);
    else PlayMovie(self->player, movie->path, failed, 0, 0);
    delete movie;
    return self->movies.head ? 1 : 0;
}

// The same as fn_802386CC with its own copy of the skip test. Used for the movies of the idle title screen.
extern "C" int fn_802387BC(FmvQueue* self, S32* failed)
{
    if (!self->player) return 0;
    List<FmvEntry>& movies = self->movies;
    FmvEntry* movie = movies.head;
    if (!movie) return 0;
    movies.Remove(movie);
    if (movie->flags) PlayMovie(self->player, movie->path, failed, fn_80238A54, self);
    else PlayMovie(self->player, movie->path, failed, 0, 0);
    delete movie;
    return self->movies.head ? 1 : 0;
}

// Drops the waiting movies, closes the player and resumes the game's sound.
extern "C" void fn_802388AC(FmvQueue* self)
{
    self->movies.DeleteAll();
    if (self->player) {
        fn_80238D28(self->player);
        if (self->player) fn_80238BA4(self->player, 3);
        self->player = 0;
    }
    Audio__ResumeAfterMovie((int)gSound);
}

extern "C" int fn_8023897C(void* queue)
{
    int pressed;
    if (queue) pressed = fn_802389AC((FmvQueue*)queue);
    else pressed = 0;
    return pressed;
}

// Whether a button of the first controller went down. Reads the controllers, since the game loop stands still.
extern "C" int fn_802389AC(FmvQueue* self)
{
    return IsAnyButtonPressed();
}

extern "C" int fn_80238A54(void* queue)
{
    int pressed;
    if (queue) pressed = fn_80238A84((FmvQueue*)queue);
    else pressed = 0;
    return pressed;
}

extern "C" int fn_80238A84(FmvQueue* self)
{
    return IsAnyButtonPressed();
}
