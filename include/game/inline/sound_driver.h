#ifndef GAME_INLINE_SOUND_DRIVER_H
#define GAME_INLINE_SOUND_DRIVER_H
// Names of files and directories of the sounds.
#include "game/sound.h"

inline const char* SoundDriverGcn::GetAxStreamExtension() { return ".dsp"; }
inline const char* SoundDriverGcn::GetDvdStreamExtension() { return ".adp"; }
inline const char* SoundDriverGcn::GetBankDirectory() { return "sound\\"; }
inline const char* SoundDriverGcn::GetStreamDirectory() { return "data_gcn\\stream\\"; }

// Where SoundDriverGcn::StreamExists looks. The name is ours.
inline const char* StreamFolder() { return "stream\\"; }

#endif
