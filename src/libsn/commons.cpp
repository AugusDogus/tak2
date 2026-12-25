// The common variables of the whole game, which SN's linker put behind the .bss and .sbss of all files. GCC 2.95 makes a variable
// common if it is a static member of a class or template without an initial value, or a static variable of an inline function; in C
// (errno) every global without one. The files of the game declare them so; this file has the place and the order in retail.
// tools/sn_sda.py gives the members the names used here, which are those of symbols.txt.
#include "game/functions.h"
#include "game/files.h"
#include "game/text.h"

class NameTable;
class WheelSurfaceTable;
class WheelSurfaceRecord;
class WheelParticleRecord;
class AvatarSurfaceTable;
class AvatarSurfaceRecord;

// .bss

// effects/tire_tracks.cpp
U16 gTireTrackIndices[32];
F32 gTireTrackPairV[16];

// level/loading_screen.cpp
S32 gLoadingQuads[4];                   // LoadingQuads
S32 gLoadingThread[0x318 / 4];          // OSThread
S32 gLoadingStartQueue[8];              // OSMessageQueue, as the next two
S32 gLoadingStopQueue[8];
S32 gLoadingStoppedQueue[8];

DatabaseTable* gKeyCurveTables[10];     // level/cutscene_player.cpp

// sound/dvd_stream.cpp
DvdFileInfo gDvdStreamFile;
DvdCommandBlock gDvdStreamStatusBlock;

// .sbss

MenuItem* gDrawQueueFirst;              // menus/menu_item.cpp
MenuItem* gDrawQueueLast;

// effects/tire_tracks.cpp
F32 gTireTrackPieceLength;
F32 gTireTrackInvSegmentLength;
F32 gTireTrackSegmentLength;
F32 gTireTrackMinStepSq;
F32 gTireTrackHeight;

// level/loading_screen.cpp
U32 gLoadingScene;
S32 gBallLight;
S32 gCounterLight;
U32 gLastFrameTime;
F32 gLoadTime;
F32 gLoadingTime;
S32 gStepsDone;
S32 gLastAnimationFrame;
S32 gNextStepFrame;
S32 gLoadingNormalAnimation;
S32 gLoadingSlowMotion;
F32 gLoadingTakT;
F32 gLoadingTakSpeed;
S32 gLoadingTakFromRight;
F32 gLoadingTakNormalSpeed;
F32 gSparksT;
S32 gSparksOn;
S32 gUnusedSparks;
S32 gLoadingStartMessages[2];           // buffers of the queues
S32 gLoadingStopMessages[2];
S32 gLoadingStoppedMessages[2];         // no code uses it: the name is a guess
S32 gDiscMessageDelay;
void* gDiscMessage;                     // DiscMessage

// The projection of a frame, set by Projection__Set
F32 gProjectionAspect;
F32 gProjectionNear;
F32 gProjectionFar;
F32 gProjectionInvRange;

AvatarSurfaceTable* gAvatarSurfaceTable;            // avatar/avatar_tuning.cpp
AvatarSurfaceRecord* gAvatarSurfaceTableRecord;

// The mini games, "dinky"
F32 gDinkyScores[2];
void* gControllerTextures;
void* gDinkyMenuTextures;
void* gDinkyHudTextures;

// devices/wheel.cpp
NameTable* gWheelTreads;
WheelSurfaceTable* gWheelSurfaceTable;
WheelSurfaceRecord* gWheelSurfaceRecord;
WheelParticleRecord* gWheelParticleRecord;

void* gProgressMeterTextures;
void* gSplitScreenBorderTextures;

int errno;
