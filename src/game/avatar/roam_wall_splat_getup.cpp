// The end of AvatarRoamWallSplat, the state after hitting a wall: getting up, and its save record, which is empty.
#define OWNS_80129B1C
#include "game/functions.h"
#include "game/avatar_modes.h"

// Animation event: the avatar stands again, the roam mode goes on with its standard state.
extern "C" void EndProneGetup(AvatarRoamWallSplat* self) { self->mode->On_80130734(); }

int AvatarRoamWallSplat::GetSaveSize() { return 0; }
int AvatarRoamWallSplat::Save(void* data, int save) { return AvatarRoamWallSplat::GetSaveSize(); }
